#include <Arduino.h>
#include <TFT_eSPI.h>
#include "wifi_manager.h"
#include "wallet_manager.h"

// --- Hardware Objects ---
TFT_eSPI tft = TFT_eSPI();

// --- State Variables ---
bool screenOn = true;
bool isAutoRun = false;

// --- Function Prototypes ---
void smartDelay(unsigned long ms);

// --- Setup ---
void setup() {
  // 1. Setup Screen Hardware
  pinMode(38, OUTPUT);
  digitalWrite(38, HIGH);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  // 2. Setup Buttons
  pinMode(0, INPUT_PULLUP);  // Screen Toggle
  pinMode(14, INPUT_PULLUP); // Start/Stop

  // 3. Setup WiFi
  wifiInit();
  wifiStartConnect();

  // 4. Initial Screen
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.drawCentreString("Bitcoin Wallet Gen", 160, 50, 4);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawCentreString("Press IO14 to START", 160, 100, 2);

  drawWifiStatusBar(tft);
}

// --- Smart Delay & Input Handling ---
void smartDelay(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {

    if(digitalRead(0) == LOW) {
      delay(200);
      screenOn = !screenOn;
      digitalWrite(38, screenOn ? HIGH : LOW);
    }

    if (digitalRead(14) == LOW) {
      delay(200);
      isAutoRun = !isAutoRun;

      if(!isAutoRun) {

         while(!isAutoRun) {
            if (digitalRead(14) == LOW) { delay(200); isAutoRun = true; return; }
            if (digitalRead(0) == LOW) {
                delay(200);
                screenOn = !screenOn;
                digitalWrite(38, screenOn ? HIGH : LOW);
            }
            wifiTick();
            yield();
         }
      }
    }

    wifiTick();
    yield();
  }
}

// --- Main Loop ---
void loop() {
  // Update WiFi & UI Status
  wifiTick();
  drawWifiStatusBar(tft);

  if(digitalRead(14) == LOW) {
    delay(300);
    isAutoRun = !isAutoRun;
    if(isAutoRun) currentPage = 0;
  }

  if(digitalRead(0) == LOW) {
    delay(300);
    screenOn = !screenOn;
    digitalWrite(38, screenOn ? HIGH : LOW);
  }

  // --- Wallet Logic ---
  if(isAutoRun) {
    if(currentPage == 0) {
      generateWallets(tft);
    }

    displayCurrentPage(tft, isAutoRun, smartDelay);

    if(currentPage >= totalAddrs) {
      currentPage = 0;
    }

    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.drawCentreString("Next Round....", 160, 150, 2);
    smartDelay(1000);
  }
}
