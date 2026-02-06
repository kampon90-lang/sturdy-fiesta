#ifndef WALLET_MANAGER_H
#define WALLET_MANAGER_H

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <vector>

// uBitcoin Includes
#include <BaseClasses.h>
#include <Bitcoin.h>
#include <BitcoinCurve.h>
#include <Conversion.h>
#include <Electrum.h>
#include <Hash.h>
#include <Networks.h>
#include <OpCodes.h>
#include <PSBT.h>
#include <uBitcoin_conf.h>

// ESP System for Random
#if defined(ESP_PLATFORM)
  #include <esp_system.h>
  #include <esp_random.h>
#endif

// Settings
extern const int totalAddrs;
extern const int addrsPerPage;
extern int currentPage;
extern String mockAddresses[];

void generateWallets(TFT_eSPI &tft);
void displayCurrentPage(TFT_eSPI &tft, bool &isAutoRun, void (*smartDelayCallback)(unsigned long));
String deriveBitcoinAddress();
String genHDAddr(HDPublicKey xpub, int i);

#endif
