#include "ESPBasicsWeb.h"

#if ESP_BASICS_HAS_WIFI

#include "ESPBasicsSystem.h"

namespace ESPBasicsWeb {

String escapeJson(const String& input) {
  String out;
  out.reserve(input.length() + 4);
  for (size_t i = 0; i < input.length(); ++i) {
    char c = input[i];
    switch (c) {
      case '"':  out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if (static_cast<uint8_t>(c) < 0x20) {
          char hex[7];
          snprintf(hex, sizeof(hex), "\\u%04x", static_cast<unsigned int>(static_cast<uint8_t>(c)));
          out += hex;
        } else {
          out += c;
        }
        break;
    }
  }
  return out;
}

String escapeHtml(const String& input) {
  String out;
  out.reserve(input.length() + 4);
  for (size_t i = 0; i < input.length(); ++i) {
    char c = input[i];
    switch (c) {
      case '&':  out += "&amp;"; break;
      case '<':  out += "&lt;"; break;
      case '>':  out += "&gt;"; break;
      case '"':  out += "&quot;"; break;
      case '\'': out += "&#39;"; break;
      default:   out += c; break;
    }
  }
  return out;
}

void enableCORS(ESPBasicsWebServer& server, const char* origin) {
  server.sendHeader("Access-Control-Allow-Origin", origin ? origin : "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET,POST,PUT,DELETE,OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type,Authorization");
}

void sendJson(ESPBasicsWebServer& server, int code, const String& json) {
  server.send(code, "application/json", json);
}

String getArg(ESPBasicsWebServer& server, const char* name, const String& defaultVal) {
  if (!name || !server.hasArg(name)) return defaultVal;
  return server.arg(name);
}

void addHealthRoute(ESPBasicsWebServer& server, const char* path) {
  const char* route = (path && *path) ? path : "/health";
  server.on(route, HTTP_GET, [&server]() {
    String json = "{\"status\":\"ok\",\"model\":\"";
    json += escapeJson(ESPBasicsSystem::chipModel());
    json += "\",\"uptime\":";
    json += String(ESPBasicsSystem::uptimeSeconds());
    json += ",\"heap\":";
    json += String(ESPBasicsSystem::freeHeap());
    json += ",\"rssi\":";
    json += String(ESPBasicsSystem::rssi());
    json += "}";
    sendJson(server, 200, json);
  });
}

}

#endif
