/*
  LUMMI - Firmware modular v0.8
  OLED SDA=21/SCL=22; botoes B1=32, B2=33, B3=26.
  LEDs: vermelho=18, verde=19, amarelo=23; buzzer passivo=4.
*/
#include "ProjectConfig.h"
#include "ButtonManager.h"
#include "DisplayManager.h"
#include "MenuManager.h"
#include "TimerManager.h"
#include "SignalManager.h"
#include "LummiWiFiManager.h"
#include "LummiHttpServer.h"
#include "SimonSaysManager.h"

ButtonManager buttons;
DisplayManager display;
MenuManager menu;
TimerManager timer;
SignalManager signals;
LummiWiFiManager wifi;
LummiHttpServer httpServer;
SimonSaysManager simon;

void setup() {
  Serial.begin(ProjectConfig::SERIAL_BAUD);
  wifi.begin();  // AP LUMMI; falha nao interrompe o restante do firmware
  buttons.begin();
  display.begin();
  timer.begin();
  signals.begin();
  simon.begin();
  menu.begin();
  // Servidor HTTP so e iniciado com o Access Point ativo.
  if (wifi.isActive()) {
    httpServer.begin(timer, simon, wifi);
  } else {
    Serial.println("[HTTP] Servidor nao iniciado: Access Point inativo.");
  }
}

void loop() {
  const uint32_t now = millis();
  buttons.update(now);
  menu.update(buttons, display, timer, signals, simon, now);
  httpServer.handleClient();
}
