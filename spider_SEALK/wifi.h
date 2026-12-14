#pragma once

#if defined(ARDUINO_NANO_RP2040_CONNECT)

#include <Arduino.h>
#include <WiFiNINA.h>
#include "trajectory.h"

#if __has_include("secrets.h")
#include "secrets.h"
#else
#include "secrets.h"
#endif

#define WIFI_PORT 2021

class Wifi {
public:
  static void init();
  static bool process(Trajectory &traj);
  static void enableBackgroundPolling(Trajectory &traj);

private:
  inline static WiFiServer server = WiFiServer(WIFI_PORT);
  inline static Trajectory* backgroundTraj = nullptr;
  inline static bool stopRequested = false;

  static void poll(Trajectory& traj);
  static void backgroundPoll();

  static bool handleRequestLine(const String& requestLine, WiFiClient& client, Trajectory& traj);
  static bool executeCommand(const String& cmd, int n, Trajectory& traj);

  static void sendJson(WiFiClient& client, int statusCode, const String& body);
  static int parseIntParam(const String& query, const String& key, int defaultValue);
  static String parseStringParam(const String& query, const String& key, const String& defaultValue);
};

#endif