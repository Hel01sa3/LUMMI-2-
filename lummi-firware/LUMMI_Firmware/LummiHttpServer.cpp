#include "LummiHttpServer.h"
#include <ArduinoJson.h>
#include <WiFi.h>
#include "LummiWiFiManager.h"
#include "ProjectConfig.h"

namespace {
  constexpr size_t JSON_OUT_BYTES = 320;

  struct ValidationError {
    const char* code;
    const char* message;
  };

  const char* stateName(TimerState s) {
    switch (s) {
      case TimerState::Idle:  return "idle";
      case TimerState::Focus: return "focus";
      case TimerState::Break: return "break";
      case TimerState::Paused: return "paused";
    }
    return "idle";
  }

  // Valida o corpo de POST /api/config. Nao depende do WebServer, para ser testavel no computador.
  // Regras: JSON objeto; campos focusMinutes e breakMinutes obrigatorios; inteiros; dentro dos limites.
  // Campos extras sao ignorados.
  bool parseConfigBody(const char* body, size_t len, int& focus, int& brk, ValidationError& err) {
    if (len == 0) {
      err = {"invalid_json", "Corpo da requisicao vazio."};
      return false;
    }

    JsonDocument doc;
    if (deserializeJson(doc, body, len)) {
      err = {"invalid_json", "JSON invalido."};
      return false;
    }
    if (!doc.is<JsonObject>()) {
      err = {"invalid_json", "O corpo deve ser um objeto JSON."};
      return false;
    }

    JsonVariantConst f = doc["focusMinutes"];
    JsonVariantConst b = doc["breakMinutes"];
    if (f.isNull()) {
      err = {"missing_field", "Campo focusMinutes ausente."};
      return false;
    }
    if (b.isNull()) {
      err = {"missing_field", "Campo breakMinutes ausente."};
      return false;
    }
    if (!f.is<int>()) {
      err = {"invalid_type", "focusMinutes deve ser um numero inteiro."};
      return false;
    }
    if (!b.is<int>()) {
      err = {"invalid_type", "breakMinutes deve ser um numero inteiro."};
      return false;
    }

    const int fv = f.as<int>();
    const int bv = b.as<int>();
    if (fv < ProjectConfig::FOCUS_MIN_MINUTES || fv > ProjectConfig::FOCUS_MAX_MINUTES) {
      err = {"out_of_range", "focusMinutes deve estar entre 5 e 120."};
      return false;
    }
    if (bv < ProjectConfig::BREAK_MIN_MINUTES || bv > ProjectConfig::BREAK_MAX_MINUTES) {
      err = {"out_of_range", "breakMinutes deve estar entre 1 e 30."};
      return false;
    }

    focus = fv;
    brk = bv;
    return true;
  }
}  // namespace

void LummiHttpServer::begin(TimerManager& timer, SimonSaysManager& simon, const LummiWiFiManager& wifi) {
  timer_ = &timer;
  simon_ = &simon;
  wifi_ = &wifi;

  server_.on("/api/status", HTTP_GET, [this]() { handleStatus(); });
  server_.on("/api/config", HTTP_GET, [this]() { handleGetConfig(); });
  server_.on("/api/config", HTTP_POST, [this]() { handlePostConfig(); });
  server_.on("/api/simon/status", HTTP_GET, [this]() { handleSimonStatus(); });
  server_.on("/api/simon/config", HTTP_POST, [this]() { handleSimonConfig(); });
  server_.on("/api/simon/start", HTTP_POST, [this]() { handleSimonStart(); });
  server_.onNotFound([this]() { handleNotFound(); });

  server_.begin();
  running_ = true;
  Serial.print("[HTTP] Servidor iniciado na porta ");
  Serial.print(ProjectConfig::HTTP_PORT);
  Serial.println(" (http://192.168.4.1).");
}

void LummiHttpServer::handleClient() {
  if (!running_) return;
  server_.handleClient();
}

void LummiHttpServer::handleStatus() {
  JsonDocument doc;
  doc["state"] = stateName(timer_->state());
  doc["remainingSeconds"] = timer_->remainingSeconds(millis());
  doc["focusMinutes"] = timer_->focusMinutes();
  doc["breakMinutes"] = timer_->breakMinutes();
  doc["interruptions"] = timer_->interruptions();

  JsonObject wifi = doc["wifi"].to<JsonObject>();
  wifi["ssid"] = ProjectConfig::WIFI_AP_SSID;
  String ip = WiFi.softAPIP().toString();
  wifi["ip"] = ip.c_str();
  wifi["active"] = wifi_->isActive();

  char out[JSON_OUT_BYTES];
  serializeJson(doc, out, sizeof(out));
  sendJson(200, out);
}

void LummiHttpServer::handleGetConfig() {
  JsonDocument doc;
  doc["focusMinutes"] = timer_->focusMinutes();
  doc["breakMinutes"] = timer_->breakMinutes();

  char out[JSON_OUT_BYTES];
  serializeJson(doc, out, sizeof(out));
  sendJson(200, out);
}

void LummiHttpServer::handlePostConfig() {
  const String body = server_.arg("plain");
  if (body.length() > ProjectConfig::HTTP_MAX_BODY_BYTES) {
    // A biblioteca ja leu o corpo antes deste ponto; esta checagem limita o processamento, nao a leitura.
    sendError(413, "payload_too_large", "Corpo da requisicao excede o limite permitido.");
    return;
  }

  int focus = 0;
  int brk = 0;
  ValidationError err{};
  if (!parseConfigBody(body.c_str(), body.length(), focus, brk, err)) {
    sendError(400, err.code, err.message);
    return;
  }

  // Validacao de limites e de sessao ativa ocorre dentro de setDurations().
  const ConfigResult result = timer_->setDurations((uint16_t)focus, (uint16_t)brk);
  switch (result) {
    case ConfigResult::Accepted: {
      JsonDocument doc;
      doc["focusMinutes"] = timer_->focusMinutes();
      doc["breakMinutes"] = timer_->breakMinutes();
      char out[JSON_OUT_BYTES];
      serializeJson(doc, out, sizeof(out));
      sendJson(200, out);
      return;
    }
    case ConfigResult::SessionActive: {
      JsonDocument doc;
      doc["error"] = "session_active";
      doc["message"] = "Nao e possivel alterar configuracoes durante uma sessao ativa.";
      doc["state"] = stateName(timer_->state());
      char out[JSON_OUT_BYTES];
      serializeJson(doc, out, sizeof(out));
      sendJson(409, out);
      return;
    }
    case ConfigResult::FocusOutOfRange:
      sendError(400, "out_of_range", "focusMinutes deve estar entre 5 e 120.");
      return;
    case ConfigResult::BreakOutOfRange:
      sendError(400, "out_of_range", "breakMinutes deve estar entre 1 e 30.");
      return;
  }
}

void LummiHttpServer::handleSimonStatus() {
  JsonDocument doc;
  doc["state"] = simon_->stateName();
  doc["difficulty"] = simon_->difficultyName();
  doc["score"] = simon_->score();
  doc["highScore"] = simon_->highScore();
  doc["sequenceLength"] = simon_->sequenceLength();  char out[JSON_OUT_BYTES];
  serializeJson(doc, out, sizeof(out));
  sendJson(200, out);
}

void LummiHttpServer::handleSimonConfig() {
  const String body = server_.arg("plain");
  JsonDocument doc;
  if (body.length() == 0 || deserializeJson(doc, body) || !doc.is<JsonObject>()) {
    sendError(400, "invalid_json", "Envie um objeto JSON com o campo difficulty.");
    return;
  }
  const char* difficulty = doc["difficulty"] | "";
  if (timer_->state() != TimerState::Idle) {
    sendError(409, "focus_session_active", "Finalize o modo Foco antes de iniciar o Simon Says.");
    return;
  }
  if (!simon_->setDifficulty(difficulty)) {
    sendError(400, "invalid_difficulty", "Dificuldade deve ser easy, normal ou hard; o jogo nao pode estar em andamento.");
    return;
  }
  JsonDocument response;
  response["accepted"] = true;
  response["difficulty"] = simon_->difficultyName();
  char out[JSON_OUT_BYTES];
  serializeJson(response, out, sizeof(out));
  sendJson(200, out);
}

void LummiHttpServer::handleSimonStart() {
  if (timer_->state() != TimerState::Idle) {
    sendError(409, "focus_session_active", "Finalize o modo Foco antes de iniciar o Simon Says.");
    return;
  }
  if (!simon_->start(millis())) {
    sendError(409, "game_active", "Ja existe uma partida em andamento.");
    return;
  }
  JsonDocument response;
  response["started"] = true;
  response["difficulty"] = simon_->difficultyName();
  response["state"] = simon_->stateName();
  char out[JSON_OUT_BYTES];
  serializeJson(response, out, sizeof(out));
  sendJson(200, out);
}

void LummiHttpServer::handleNotFound() {
  const String path = server_.uri();
  if (path == "/api/status") {
    server_.sendHeader("Allow", "GET");
    sendError(405, "method_not_allowed", "Metodo nao permitido para esta rota.");
  } else if (path == "/api/config") {
    server_.sendHeader("Allow", "GET, POST");
    sendError(405, "method_not_allowed", "Metodo nao permitido para esta rota.");
  } else if (path.startsWith("/api/simon/")) {
    server_.sendHeader("Allow", "GET, POST");
    sendError(405, "method_not_allowed", "Metodo nao permitido para esta rota.");
  } else {
    sendError(404, "not_found", "Rota nao encontrada.");
  }
}

void LummiHttpServer::sendJson(int code, const char* json) {
  server_.send(code, "application/json", String(json));
}

void LummiHttpServer::sendError(int code, const char* errorCode, const char* message) {
  JsonDocument doc;
  doc["error"] = errorCode;
  doc["message"] = message;
  char out[JSON_OUT_BYTES];
  serializeJson(doc, out, sizeof(out));
  sendJson(code, out);
}
