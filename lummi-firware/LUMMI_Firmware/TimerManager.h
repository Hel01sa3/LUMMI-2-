#pragma once
#include <Arduino.h>
#include "ProjectConfig.h"

enum class TimerState : uint8_t {
  Idle,
  Focus,
  Break,
  Paused
};

enum class TimerPhase : uint8_t {
  Focus,
  Break
};

// Resultado de uma tentativa de alterar as configuracoes.
enum class ConfigResult : uint8_t {
  Accepted,
  FocusOutOfRange,
  BreakOutOfRange,
  SessionActive
};

class TimerManager {
public:
  void begin();
  void update(uint32_t now);

  void startOrPause(uint32_t now);
  void reset();
  void registerInterruption();

  // Altera foco e descanso. Aceito somente quando o estado for Idle.
  ConfigResult setDurations(uint16_t focusMinutes, uint16_t breakMinutes);

  TimerState state() const { return state_; }
  TimerPhase pausedPhase() const { return pausedPhase_; }
  uint32_t remainingSeconds(uint32_t now) const;
  uint8_t focusMinutes() const { return focusMinutes_; }
  uint8_t breakMinutes() const { return breakMinutes_; }
  uint16_t interruptions() const { return interruptions_; }
  bool isRunningFocus() const { return state_ == TimerState::Focus; }

private:
  TimerState state_ = TimerState::Idle;
  TimerPhase pausedPhase_ = TimerPhase::Focus;
  uint8_t focusMinutes_ = ProjectConfig::DEFAULT_FOCUS_MINUTES;
  uint8_t breakMinutes_ = ProjectConfig::DEFAULT_BREAK_MINUTES;
  uint32_t remainingMs_ = 25UL * 60UL * 1000UL;
  uint32_t phaseStartedAt_ = 0;
  uint16_t interruptions_ = 0;

  uint32_t configuredFocusMs() const;
  uint32_t configuredBreakMs() const;
  void beginPhase(TimerPhase phase, uint32_t now);
};