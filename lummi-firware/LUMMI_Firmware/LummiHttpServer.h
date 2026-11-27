#pragma once
#include <Arduino.h>
#include <WebServer.h>
#include "TimerManager.h"

class LummiWiFiManager;

// Servidor HTTP do LUMMI (V0.8). Porta 80, acessivel em http://192.168.4.1.
// Rotas: GET /api/status, GET /api/config, POST /api/config.
// As rotas executam dentro do loop(), portanto nao ha acesso concorrente ao TimerManager.
class LummiHttpServer {
public:
  // Registra as rotas e inicia o servidor. So deve ser chamado com o AP ativo.
  void begin(TimerManager& timer, const LummiWiFiManager& wifi);

  // Processa uma requisicao pendente, se houver. Chamar a cada volta do loop().
  void handleClient();

  bool isRunning() const { return running_; }

private:
  WebServer server_{80};
  TimerManager* timer_ = nullptr;
  const LummiWiFiManager* wifi_ = nullptr;
  bool running_ = false;

  void handleStatus();
  void handleGetConfig();
  void handlePostConfig();
  void handleNotFound();

  void sendJson(int code, const char* json);
  void sendError(int code, const char* errorCode, const char* message);
};
