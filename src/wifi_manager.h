#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <TFT_eSPI.h>

// WiFi Config
extern const char* WIFI_SSID;
extern const char* WIFI_PASS;

// Variables
extern bool wifiEnabled;
extern bool wifiConnected;

// Functions
void wifiInit();
void wifiStartConnect();
void wifiTick();
void drawWifiStatusBar(TFT_eSPI &tft);

#endif
