#pragma once
#include <Arduino.h>
#include "ButtonManager.h"
#include "TimerManager.h"

class DisplayManager;
class SignalManager;

class MenuManager {
public:
  void begin();
  void update(ButtonManager& buttons, DisplayManager& display,
              TimerManager& timer, SignalManager& signals, uint32_t now);

private:
  static constexpr uint8_t ITEM_COUNT = 4;
  static const char* const items_[ITEM_COUNT];
  uint8_t selected_ = 0;
  bool focusScreenOpen_ = false;
  int8_t openedItem_ = -1;
  uint32_t lastRender_ = 0;
  uint32_t lastRenderedSecond_ = 0xFFFFFFFFUL;
  uint32_t feedbackUntil_ = 0;
  const char* feedbackMessage_ = nullptr;
  bool showBreakFollowup_ = false;

  void renderMenu(DisplayManager& display);
  void renderFocus(DisplayManager& display, TimerManager& timer, uint32_t now);
  void showFeedback(const char* message, uint32_t now);
  // Sinais e mensagens de uma mudanca de estado do temporizador.
  // endedByTimer: true somente quando o proprio temporizador terminou a fase.
  void applyTransition(TimerState from, TimerState to, bool endedByTimer,
                       SignalManager& signals, uint32_t now);
};