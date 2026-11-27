#include "TimerManager.h"

void TimerManager::begin() {
  reset();
}

uint32_t TimerManager::configuredFocusMs() const {
  return (uint32_t)focusMinutes_ * 60UL * 1000UL;
}

uint32_t TimerManager::configuredBreakMs() const {
  return (uint32_t)breakMinutes_ * 60UL * 1000UL;
}

void TimerManager::beginPhase(TimerPhase phase, uint32_t now) {
  pausedPhase_ = phase;
  state_ = (phase == TimerPhase::Focus) ? TimerState::Focus : TimerState::Break;
  remainingMs_ = (phase == TimerPhase::Focus) ? configuredFocusMs() : configuredBreakMs();
  phaseStartedAt_ = now;
}

void TimerManager::startOrPause(uint32_t now) {
  if (state_ == TimerState::Idle) {
    interruptions_ = 0;
    beginPhase(TimerPhase::Focus, now);
    return;
  }

  if (state_ == TimerState::Focus || state_ == TimerState::Break) {
    const uint32_t elapsed = (uint32_t)(now - phaseStartedAt_);
    remainingMs_ = (elapsed >= remainingMs_) ? 0 : remainingMs_ - elapsed;
    pausedPhase_ = (state_ == TimerState::Focus) ? TimerPhase::Focus : TimerPhase::Break;
    state_ = TimerState::Paused;
    return;
  }

  // Retoma a fase que estava pausada, sem perder o tempo restante.
  state_ = (pausedPhase_ == TimerPhase::Focus) ? TimerState::Focus : TimerState::Break;
  phaseStartedAt_ = now;
}

void TimerManager::update(uint32_t now) {
  if (state_ != TimerState::Focus && state_ != TimerState::Break) return;

  const uint32_t elapsed = (uint32_t)(now - phaseStartedAt_);
  if (elapsed < remainingMs_) return;

  if (state_ == TimerState::Focus) {
    // Ao terminar foco, inicia automaticamente o descanso.
    beginPhase(TimerPhase::Break, now);
  } else {
    // Ao terminar descanso, volta ao estado ocioso; nao inicia novo foco sozinho.
    state_ = TimerState::Idle;
    remainingMs_ = configuredFocusMs();
    interruptions_ = 0;
  }
}

void TimerManager::reset() {
  state_ = TimerState::Idle;
  pausedPhase_ = TimerPhase::Focus;
  remainingMs_ = configuredFocusMs();
  phaseStartedAt_ = 0;
  interruptions_ = 0;
}

ConfigResult TimerManager::setDurations(uint16_t focusMinutes, uint16_t breakMinutes) {
  if (focusMinutes < ProjectConfig::FOCUS_MIN_MINUTES ||
      focusMinutes > ProjectConfig::FOCUS_MAX_MINUTES) {
    return ConfigResult::FocusOutOfRange;
  }
  if (breakMinutes < ProjectConfig::BREAK_MIN_MINUTES ||
      breakMinutes > ProjectConfig::BREAK_MAX_MINUTES) {
    return ConfigResult::BreakOutOfRange;
  }
  // Nunca altera uma sessao em andamento (Focus, Break ou Paused).
  if (state_ != TimerState::Idle) {
    return ConfigResult::SessionActive;
  }

  focusMinutes_ = (uint8_t)focusMinutes;
  breakMinutes_ = (uint8_t)breakMinutes;
  // Em Idle, o tempo restante precisa refletir o novo foco imediatamente.
  remainingMs_ = configuredFocusMs();
  return ConfigResult::Accepted;
}

void TimerManager::registerInterruption() {
  if (state_ == TimerState::Focus && interruptions_ < 65535) {
    ++interruptions_;
  }
}

uint32_t TimerManager::remainingSeconds(uint32_t now) const {
  uint32_t ms = remainingMs_;
  if (state_ == TimerState::Focus || state_ == TimerState::Break) {
    const uint32_t elapsed = (uint32_t)(now - phaseStartedAt_);
    ms = (elapsed >= remainingMs_) ? 0 : remainingMs_ - elapsed;
  }
  return (ms + 999UL) / 1000UL;
}