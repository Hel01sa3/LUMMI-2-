#include "LummiWiFiManager.h"
#include <WiFi.h>
#include "ProjectConfig.h"

bool LummiWiFiManager::begin() {
  active_ = false;
  Serial.println("[WiFi] Iniciando modo Access Point...");

  if (!WiFi.mode(WIFI_AP)) {
    abortAp("[WiFi] ERRO: nao foi possivel definir o modo WIFI_AP.");
    return false;
  }

  // Ordem igual ao exemplo oficial do core ESP32: primeiro cria o AP, depois ajusta o IP.
  if (!WiFi.softAP(ProjectConfig::WIFI_AP_SSID, ProjectConfig::WIFI_AP_PASSWORD)) {
    abortAp("[WiFi] ERRO: falha ao criar a rede do Access Point.");
    return false;
  }

  const IPAddress localIp(ProjectConfig::WIFI_AP_IP[0], ProjectConfig::WIFI_AP_IP[1],
                          ProjectConfig::WIFI_AP_IP[2], ProjectConfig::WIFI_AP_IP[3]);
  const IPAddress gateway(ProjectConfig::WIFI_AP_GATEWAY[0], ProjectConfig::WIFI_AP_GATEWAY[1],
                          ProjectConfig::WIFI_AP_GATEWAY[2], ProjectConfig::WIFI_AP_GATEWAY[3]);
  const IPAddress subnet(ProjectConfig::WIFI_AP_SUBNET[0], ProjectConfig::WIFI_AP_SUBNET[1],
                         ProjectConfig::WIFI_AP_SUBNET[2], ProjectConfig::WIFI_AP_SUBNET[3]);

  if (!WiFi.softAPConfig(localIp, gateway, subnet)) {
    abortAp("[WiFi] ERRO: falha ao configurar IP, gateway e mascara do AP.");
    return false;
  }

  const IPAddress ip = WiFi.softAPIP();
  Serial.print("[WiFi] SSID: ");
  Serial.println(ProjectConfig::WIFI_AP_SSID);
  Serial.print("[WiFi] IP do dispositivo: ");
  Serial.println(ip);

  if (ip != localIp) {
    abortAp("[WiFi] ERRO: IP do AP diferente do esperado (192.168.4.1).");
    return false;
  }

  active_ = true;
  Serial.println("[WiFi] Access Point ATIVO. Rede disponivel para conexao.");
  return true;
}

void LummiWiFiManager::abortAp(const char* message) {
  Serial.println(message);
  // Desliga o AP mesmo que a falha tenha ocorrido depois de ele ser criado,
  // para nao deixar o Wi-Fi em estado parcial. Chamada segura se nao houver AP.
  WiFi.softAPdisconnect(true);
  Serial.println("[WiFi] Access Point desligado apos falha.");
  active_ = false;
}