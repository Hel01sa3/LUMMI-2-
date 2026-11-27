
#pragma once
#include <Arduino.h>
#include <WiFi.h>

// Gerencia simultaneamente a rede propria do LUMMI (AP)
// e a conexao com um roteador externo (STA).
class LummiWiFiManager {
public:
  // Inicia o AP e tenta conectar ao Wi-Fi externo.
  // O AP permanece ativo mesmo se a conexao externa falhar.
  bool begin();

  // Indica se a rede propria LUMMI esta ativa.
  bool isActive() const { return active_; }

  // Indica se o ESP32 esta conectado ao roteador externo.
  bool isStaConnected() const {
    return WiFi.status() == WL_CONNECTED;
  }

  String staIP() const {
    return WiFi.localIP().toString();
  }

  String apIP() const {
    return WiFi.softAPIP().toString();
  }

  String staSSID() const {
    return isStaConnected() ? WiFi.SSID() : "";
  }

private:
  bool active_ = false;

  void abortAp(const char* message);
};
