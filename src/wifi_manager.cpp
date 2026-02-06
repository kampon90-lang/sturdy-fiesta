#include "wifi_manager.h"

static int lastWifiStatus = -1;

// --- Config ---
const char* WIFI_SSID;
const char* WIFI_PASS;

// --- State ---
bool wifiEnabled = true;
bool wifiConnected = false;
unsigned long wifiLastAttempt = 0;
const unsigned long WIFI_RETRY_MS = 8000;

void wifiInit() {
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);

    WiFi.setAutoReconnect(true);
    WiFi.persistent(false);
    WiFi.disconnect(true, true);
}

void wifiStartConnect() {
    if (!wifiEnabled) return;
    wifiLastAttempt = millis();
    wifiConnected = false;
    WiFi.begin(WIFI_SSID, WIFI_PASS);
}

void wifiTick() {
    if (!wifiEnabled) return;

    wl_status_t st = WiFi.status();
    wifiConnected = (st == WL_CONNECTED);

    if (!wifiConnected) {
        if (millis() - wifiLastAttempt >= WIFI_RETRY_MS) {
            wifiStartConnect();
        }
    }
}

void drawWifiStatusBar(TFT_eSPI &tft) {
        int currentStatus = 0;
        if (!wifiEnabled) {
            currentStatus = 1; // OFF
        } else if (wifiConnected) {
            currentStatus = 3; // Connected
        } else {
            currentStatus = 2; // Connecting
        }

        if (currentStatus == lastWifiStatus) {
            return;
        }

        lastWifiStatus = currentStatus;


        tft.fillRect(0, 0, 320, 18, TFT_BLACK);

        tft.setTextFont(2);
        tft.setTextSize(1);

        if (currentStatus == 1) { // OFF
            tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
            tft.drawString("WiFi: OFF", 0, 0);
        }
        else if (currentStatus == 3) {
            tft.setTextColor(TFT_GREEN, TFT_BLACK);
            tft.drawString("WiFi: ON", 0, 0);

            tft.setTextColor(TFT_WHITE, TFT_BLACK);
            tft.setCursor(80, 0);
            tft.print(WiFi.localIP());
        }
        else {
            tft.setTextColor(TFT_ORANGE, TFT_BLACK);
            tft.drawString("Connecting...", 0, 0);
        }
}
