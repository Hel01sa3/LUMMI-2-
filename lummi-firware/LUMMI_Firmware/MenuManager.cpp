#include "MenuManager.h"
#include "DisplayManager.h"
#include "SignalManager.h"
#include "ProjectConfig.h"

const char* const MenuManager::items_[MenuManager::ITEM_COUNT] = {
  "Foco",
  "Simon Say",
};

void MenuManager::begin() {
  selected_ = 0;
  focusScreenOpen_ = false;
  openedItem_ = -1;
  lastRender_ = 0;
  lastRenderedSecond_ = 0xFFFFFFFFUL;
  feedbackUntil_ = 0;
  feedbackMessage_ = nullptr;
  showBreakFollowup_ = false;
}

void MenuManager::showFeedback(const char* message, uint32_t now) {
  feedbackMessage_ = message;
  feedbackUntil_ = now + ProjectConfig::FEEDBACK_MESSAGE_MS;
  showBreakFollowup_ = false;
  lastRender_ = 0;
}

void MenuManager::applyTransition(TimerState from, TimerState to, bool endedByTimer,
                                  SignalManager& signals, uint32_t now) {
  if (from == TimerState::Idle && to == TimerState::Focus) {
    // Inicio de foco. Cancela qualquer beep de conclusao pendente, para o sinal de inicio sair limpo.
    feedbackMessage_ = nullptr;
    showBreakFollowup_ = false;
    signals.reset();
    signals.focusStarted();
  } else if (from == TimerState::Focus && to == TimerState::Paused) {
    signals.paused();
  } else if (from == TimerState::Break && to == TimerState::Paused) {
    signals.paused();
  } else if (from == TimerState::Paused && to == TimerState::Focus) {
    signals.resumed(TimerPhase::Focus);
    showFeedback("Vamos continuar!", now);
  } else if (from == TimerState::Paused && to == TimerState::Break) {
    signals.resumed(TimerPhase::Break);
    showFeedback("Vamos continuar!", now);
  } else if (from == TimerState::Focus && to == TimerState::Break) {
    signals.breakStarted();
    showFeedback("Hora de descansar", now);
    // A mensagem de parabens e exibida primeiro; a de descanso vem em seguida
    // em uma transicao visual curta, sem bloquear o loop.
    feedbackMessage_ = "Parabens!";
    feedbackUntil_ = now + 900UL;
    showBreakFollowup_ = true;
  } else if (from == TimerState::Break && to == TimerState::Idle) {
    if (endedByTimer) {
      signals.cycleCompleted();
      showFeedback("Bom trabalho!", now);
    } else {
      // Cancelado durante o descanso.
      feedbackMessage_ = nullptr;
      showBreakFollowup_ = false;
      signals.reset();
    }
  } else if (to == TimerState::Idle) {
    signals.reset();
  }
}

void MenuManager::update(ButtonManager& buttons, DisplayManager& display,
                         TimerManager& timer, SignalManager& signals, uint32_t now) {
  bool changed = false;

  // 1) Fim de fase pelo temporizador. Tratado antes dos botoes, um clique no mesmo ciclo nao perde o sinal da transicao.
  const TimerState stateBeforeTimer = timer.state();
  timer.update(now);
  const TimerState stateAfterTimer = timer.state();
  if (stateBeforeTimer != stateAfterTimer) {
    applyTransition(stateBeforeTimer, stateAfterTimer, true, signals, now);
    changed = true;
  }

  ButtonEvent event;

  while (buttons.nextEvent(event)) {
    if (openedItem_ >= 0) {
      if (event.button == ButtonId::B3 && event.type == ButtonEventType::Click) {
        openedItem_ = -1;
        changed = true;
      }
      continue;
    }

    if (focusScreenOpen_) {
      if (event.button == ButtonId::B1 && event.type == ButtonEventType::Click) {
        timer.startOrPause(now);
        changed = true;
      } else if (event.button == ButtonId::B2 && event.type == ButtonEventType::LongPress &&
                 timer.state() != TimerState::Idle) {
        timer.reset();
        signals.reset();
        feedbackMessage_ = nullptr;
        changed = true;
      } else if (event.button == ButtonId::B3 && event.type == ButtonEventType::Click &&
                 timer.isRunningFocus()) {
        timer.registerInterruption();
        changed = true;
      } else if (event.button == ButtonId::B3 && event.type == ButtonEventType::Click &&
                 timer.state() == TimerState::Idle) {
        focusScreenOpen_ = false;
        changed = true;
      }
      continue;
    }

    if (event.type != ButtonEventType::Click) continue;
    if (event.button == ButtonId::B2) {
      selected_ = (uint8_t)((selected_ + 1) % ITEM_COUNT);
      changed = true;
    } else if (event.button == ButtonId::B3) {
      selected_ = (uint8_t)((selected_ + ITEM_COUNT - 1) % ITEM_COUNT);
      changed = true;
    } else if (event.button == ButtonId::B1) {
      if (selected_ == 0) {
        focusScreenOpen_ = true;
        timer.reset();
      } else {
        openedItem_ = selected_;
      }
      changed = true;
    }
  }

  // 2) Mudanca causada pelos botoes (pausa, retomada, cancelamento, inicio).
  const TimerState currentState = timer.state();
  if (stateAfterTimer != currentState) {
    applyTransition(stateAfterTimer, currentState, false, signals, now);
    changed = true;
  }

  signals.update(now);

  if (feedbackMessage_ != nullptr && (int32_t)(now - feedbackUntil_) < 0) {
    // Sequencia aprovada: primeiro Parabens, depois Hora de descansar.
    if (lastRender_ == 0 || (uint32_t)(now - lastRender_) >= 150UL) {
      display.showFeedback(feedbackMessage_);
      lastRender_ = now;
    }
    return;
  }

  if (feedbackMessage_ != nullptr && (int32_t)(now - feedbackUntil_) >= 0) {
    if (showBreakFollowup_) {
      showBreakFollowup_ = false;
      showFeedback("Hora de descansar", now);
      display.showFeedback(feedbackMessage_);
      lastRender_ = now;
      return;
    }
    feedbackMessage_ = nullptr;
  }

  if (openedItem_ >= 0) {
    if (changed || (uint32_t)(now - lastRender_) >= 1000UL) {
      display.showMessage(items_[openedItem_], "Funcao em etapa futura");
      lastRender_ = now;
    }
  } else if (focusScreenOpen_) {
    const uint32_t second = timer.remainingSeconds(now);
    if (changed || second != lastRenderedSecond_ ||
        (uint32_t)(now - lastRender_) >= 1000UL) {
      renderFocus(display, timer, now);
      lastRenderedSecond_ = second;
      lastRender_ = now;
    }
  } else if (changed || (uint32_t)(now - lastRender_) >= 1000UL) {
    renderMenu(display);
    lastRender_ = now;
  }
}

void MenuManager::renderMenu(DisplayManager& display) {
  display.showMenu(items_, ITEM_COUNT, selected_);
}

void MenuManager::renderFocus(DisplayManager& display, TimerManager& timer, uint32_t now) {
  display.showTimer(timer.state(), timer.remainingSeconds(now), timer.interruptions());
}