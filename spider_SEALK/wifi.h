#pragma once

#if defined(ARDUINO_NANO_RP2040_CONNECT)

#include <Arduino.h>
#include <WiFiNINA.h>
#include "trajectory.h"

#define WIFI_SSID "spider-net"
#define WIFI_PASS "12345678"

#define HOSTNAME "SEALK-cyan"

#define WIFI_PORT 2021

class Wifi {
public:
  static void init();
  static bool process(Trajectory &traj);

private:
  inline static WiFiServer server = WiFiServer(WIFI_PORT);

  static bool handleRequestLine(const String& requestLine, WiFiClient& client, Trajectory& traj);
  static bool executeCommand(const String& cmd, int n, Trajectory& traj);

  static void sendJson(WiFiClient& client, int statusCode, const String& body);
  static int parseIntParam(const String& query, const String& key, int defaultValue);
  static String parseStringParam(const String& query, const String& key, const String& defaultValue);
};

#endif