#include "wifi.h"
#include "legcontroller.h"

#if defined(ARDUINO_NANO_RP2040_CONNECT)

void Wifi::init() {
  WiFi.setHostname(HOSTNAME);

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("WiFi module not detected");
    while (true) {}
  }

  String fv = WiFi.firmwareVersion();
  if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
    Serial.println("Warning: WiFi firmware is not the latest version");
  }

  int status = WL_IDLE_STATUS;

  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);

  while (status != WL_CONNECTED) {
    status = WiFi.begin(WIFI_SSID, WIFI_PASS);
    delay(5000);
    Serial.print(".");
  }
  Serial.println();

  server.begin();

  Serial.println("WiFi connected");
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());
  Serial.print("Subnet: ");
  Serial.println(WiFi.subnetMask());
  Serial.print("RSSI: ");
  Serial.println(WiFi.RSSI());
  Serial.print("Port: ");
  Serial.println(WIFI_PORT);
  Serial.println("HTTP API ready");
}

bool Wifi::process(Trajectory& traj) {
  // SpiderDance : reconnexion automatique si le Wi-Fi a décroché.
  // Le firmware d'origine ne se connecte qu'au démarrage (Wifi::init) :
  // une coupure laissait le robot hors ligne jusqu'au redémarrage.
  static unsigned long lastCheck = 0;
  if (millis() - lastCheck > 2000) {
    lastCheck = millis();
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi perdu, reconnexion...");
      WiFi.disconnect();
      int status = WL_IDLE_STATUS;
      int tentatives = 0;
      while (status != WL_CONNECTED && tentatives < 6) {
        status = WiFi.begin(WIFI_SSID, WIFI_PASS);
        delay(5000);
        tentatives++;
      }
      if (status == WL_CONNECTED) {
        server.begin();
        Serial.print("WiFi reconnecte, IP: ");
        Serial.println(WiFi.localIP());
      } else {
        Serial.println("Reconnexion echouee, nouvel essai plus tard");
      }
      return !stopRequested;
    }
  }

  poll(traj);
  return !stopRequested;
}

void Wifi::enableBackgroundPolling(Trajectory& traj) {
  backgroundTraj = &traj;
  idleHook = backgroundPoll;
}

void Wifi::backgroundPoll() {
  if (backgroundTraj != nullptr) {
    poll(*backgroundTraj);
  }
}

void Wifi::poll(Trajectory& traj) {
  WiFiClient client = server.available();
  if (!client) {
    return;
  }

  String requestLine = "";
  unsigned long start = millis();

  while (client.connected() && millis() - start < 100) {
    while (client.available()) {
      char c = client.read();

      if (c == '\n') {
        if (requestLine.length() > 0) {
          if (!handleRequestLine(requestLine, client, traj)) {
            stopRequested = true;
          }

          while (client.available()) {
            client.read();
          }

          delay(2);
          client.stop();
          return;
        }
      } else if (c != '\r') {
        requestLine += c;
      }
    }
  }

  client.stop();
}

bool Wifi::handleRequestLine(const String& requestLine, WiFiClient& client, Trajectory& traj) {
  if (!requestLine.startsWith("GET ")) {
    sendJson(client, 405, "{\"ok\":false,\"error\":\"method_not_allowed\"}");
    return true;
  }

  int pathStart = 4;
  int pathEnd = requestLine.indexOf(' ', pathStart);
  if (pathEnd < 0) {
    sendJson(client, 400, "{\"ok\":false,\"error\":\"bad_request\"}");
    return true;
  }

  String fullPath = requestLine.substring(pathStart, pathEnd);

  if (fullPath == "/api/health") {
    sendJson(client, 200, "{\"ok\":true,\"status\":\"up\"}");
    return true;
  }

  if (fullPath == "/api/status") {
    sendJson(client, 200,
      "{\"ok\":true,\"busy\":" + String(robotBusy ? "true" : "false") +
      ",\"pending\":" + String(traj.pending()) +
      ",\"seq\":" + String(lastTiming.seq) + "}");
    return true;
  }

  // SpiderDance : durée de la dernière commande terminée
  if (fullPath == "/api/timing") {
    sendJson(client, 200,
      "{\"ok\":true,\"seq\":" + String(lastTiming.seq) +
      ",\"type\":" + String(lastTiming.type) +
      ",\"n\":" + String(lastTiming.n) +
      ",\"move_ms\":" + String(lastTiming.move_ms) +
      ",\"total_ms\":" + String(lastTiming.total_ms) + "}");
    return true;
  }

  if (fullPath.startsWith("/api/command")) {
    int qIndex = fullPath.indexOf('?');
    String query = (qIndex >= 0) ? fullPath.substring(qIndex + 1) : "";

    String cmd = parseStringParam(query, "cmd", "");
    int n = parseIntParam(query, "n", 1);

    if (cmd.length() == 0) {
      sendJson(client, 400, "{\"ok\":false,\"error\":\"missing_cmd\"}");
      return true;
    }

    if (traj.pending() == 0) {
      traj.clear();
    }

    if (traj.isFull()) {
      sendJson(client, 503, "{\"ok\":false,\"error\":\"queue_full\"}");
      return true;
    }

    bool keepRunning = executeCommand(cmd, n, traj);

    if (cmd == "DONE") {
      sendJson(client, 200, "{\"ok\":true,\"cmd\":\"DONE\",\"continue\":false}");
      return false;
    }

    sendJson(client, 200, "{\"ok\":true,\"cmd\":\"" + cmd + "\",\"n\":" + String(n) +
      ",\"pending\":" + String(traj.pending()) + "}");
    return keepRunning;
  }

  sendJson(client, 404, "{\"ok\":false,\"error\":\"not_found\"}");
  return true;
}

bool Wifi::executeCommand(const String& cmd, int n, Trajectory& traj) {
  if (cmd == "LUMOS") {
    digitalWrite(LEDR, HIGH);
  } 
  else if (cmd == "NOX") {
    digitalWrite(LEDR, LOW);
  } 
  else if (cmd == "SIT") {
    traj.sit(0);
  } 
  else if (cmd == "STAND") {
    traj.stand(0);
  } 
  else if (cmd == "FORWARD") {
    traj.step_forward((uint8_t)n);
  } 
  else if (cmd == "BACKWARD") {
    traj.step_backward((uint8_t)n);
  } 
  else if (cmd == "TURN_LEFT") {
    traj.turn_left((uint8_t)n);
  } 
  else if (cmd == "TURN_RIGHT") {
    traj.turn_right((uint8_t)n);
  } 
  else if (cmd == "SAY_HELLO") {
    traj.say_hello((uint8_t)n, 0, 0, 0);
  } 
  else if (cmd == "CRAB_LEFT") {
    traj.crab_step_left((uint8_t)n);
  } 
  else if (cmd == "CRAB_RIGHT") {
    traj.crab_step_right((uint8_t)n);
  } 
  else if (cmd == "RAVE") {
    traj.rave((uint8_t)n, 0, 0);
  } 
  else if (cmd == "FLEX") {
    traj.flex((uint8_t)n, 0, 0);
  } 
  else if (cmd == "APPLAUD_WAVE") {
    traj.applaud_wave((uint8_t)n, 0, 0);
  } 
  else if (cmd == "APPLAUD_SYM") {
    traj.applaud_sym((uint8_t)n, 0, 0);
  } 
  else if (cmd == "TAP_LEG") {
    traj.tap_leg((uint8_t)n, 0, 0, 0);
  } 
  else if (cmd == "SPUTNIK") {
    traj.sputnik((uint16_t)n);
  } 
  else if (cmd == "SCRATCH") {
    traj.scratch((uint16_t)n);
  } 
  else if (cmd == "PLS") {
    traj.pls((uint16_t)n);  
  } 
  else if (cmd == "WINGS") {
    traj.wings((uint8_t)n, 0, 0);
  } 
  else if (cmd == "BOLTING") {
    traj.bolting((uint16_t)n, 0);
  } 
  else if (cmd == "SHURIKEN") {
    traj.shuriken((uint8_t)n, 0, 0);
  } 
  else if (cmd == "SKATER") {
    traj.skater((uint8_t)n, 0, 0);
  } 
  else if (cmd == "ZOUK") {
    traj.zouk((uint8_t)n, 0, 0, 313);
  } 
  else if (cmd == "WALK_DOMINANCE") {
    traj.walk_dominance((uint8_t)n, 500);
  } 
  else if (cmd == "DSLEEP") {
    traj.deep_sleep((uint16_t)n);
  } 
  else if (cmd == "DONE") {
    return false;
  }

  return true;
}

void Wifi::sendJson(WiFiClient& client, int statusCode, const String& body) {
  client.print("HTTP/1.1 ");
  client.print(statusCode);
  client.println(statusCode == 200 ? " OK" : " ERROR");
  client.println("Content-Type: application/json");
  client.println("Connection: close");
  client.println();
  client.println(body);
}

String Wifi::parseStringParam(const String& query, const String& key, const String& defaultValue) {
  String prefix = key + "=";
  int start = query.indexOf(prefix);
  if (start < 0) return defaultValue;

  start += prefix.length();
  int end = query.indexOf('&', start);
  if (end < 0) end = query.length();

  return query.substring(start, end);
}

int Wifi::parseIntParam(const String& query, const String& key, int defaultValue) {
  String value = parseStringParam(query, key, "");
  if (value.length() == 0) return defaultValue;
  return value.toInt();
}

#endif