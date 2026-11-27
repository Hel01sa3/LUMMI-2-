#pragma once
#include <Arduino.h>

// Responsavel pelo modo Access Point (AP) do ESP32.
// Cria a rede propria do LUMMI, sem depender de roteador ou internet.
// Nao bloqueia o firmware: a inicializacao ocorre uma unica vez no setup().
class LummiWiFiManager {
public:
  // Retorna true somente se o AP foi criado com o IP esperado.
  // Em qualquer falha, desliga o AP (sem estado parcial) e retorna false.
  bool begin();

  bool isActive() const { return active_; }

private:
  bool active_ = false;

  // Registra a falha no Monitor Serial e desliga o AP, se ele foi iniciado.
  void abortAp(const char* message);
};