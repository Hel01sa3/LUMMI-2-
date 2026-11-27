#pragma once
#include <Arduino.h>
#include "ButtonManager.h"
#include "TimerManager.h"

class DisplayManager;
class SignalManager;
class SimonSaysManager;

class MenuManager {
public:
  void begin();
  void update(ButtonManager& buttons, DisplayManager& display,
              TimerManager& timer, SignalManager& signals,
              SimonSaysManager& simon, uint32_t now);

private:
  static constexpr uint8_t ITEM_COUNT = 2;
  static const char* const items_[ITEM_COUNT];
  static const char* const difficulties_[3];

  uint8_t selected_ = 0;
  bool focusScreenOpen_ = false;
  bool simonDifficultyOpen_ = false;
  bool simonGameScreenOpen_ = false;
  bool simonGameOverOpen_ = false;
  uint8_t selectedDifficulty_ = 1; // Normal

  uint32_t lastRender_ = 0;
  uint32_t lastRenderedSecond_ = 0xFFFFFFFFUL;
  uint32_t feedbackUntil_ = 0;
  const char* feedbackMessage_ = nullptr;
  bool showBreakFollowup_ = false;

  uint8_t lastSimonState_ = 255;
  uint16_t lastSimonScore_ = 0;
  uint16_t lastSimonSequenceLength_ = 0;

  void renderMenu(DisplayManager& display);
  void renderFocus(DisplayManager& display, TimerManager& timer, uint32_t now);
  void showFeedback(const char* message, uint32_t now);
  void applyTransition(TimerState from, TimerState to, bool endedByTimer,
                       SignalManager& signals, uint32_t now);
};
