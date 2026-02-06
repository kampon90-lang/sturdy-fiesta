#include "wallet_manager.h"
#include "api_manager.h"

// --- Configuration ---
const int totalAddrs = 25;
const int addrsPerPage = 1;
int currentPage = 0;
String mockAddresses[totalAddrs];
String pubAddr[totalAddrs];
bool founded = false;

// --- Internal Helpers ---
void fillEntropy128(uint8_t out[16]){
  for (int i =0; i< 16; i += 4) {
    uint32_t r = esp_random();
    out[i + 0] = (uint8_t)(r >> 0);
    out[i + 1] = (uint8_t)(r >> 8);
    out[i + 2] = (uint8_t)(r >> 16);
    out[i + 3] = (uint8_t)(r >> 24);
  }
}

String bytestoHex(const uint8_t* data, size_t len) {
  const char* hex = "0123456789abcdef";
  String s;
  s.reserve(len * 2);
  for (size_t i = 0; i < len; i++) {
    s += hex[(data[i] >> 4) & 0x0F ];
    s += hex[(data[i] & 0x0F)];
  }
  return s;
}

String deriveBitcoinAddress() {
  uint8_t ent[16];
  fillEntropy128(ent); // 1st pass
  fillEntropy128(ent); // 2nd pass (overwrite)
  String entropyHex = bytestoHex(ent, sizeof(ent));
  return generateMnemonic(12, entropyHex);
}

void drawProgressBar(TFT_eSPI &tft, int progress, int total){
  int barWidth = 240;
  int barHeight = 20;
  int x = (320- barWidth)/2;
  int y = 100;

  long fillWidth = (long)(barWidth - 4) * progress / total;

  tft.drawRect(x, y, barWidth, barHeight, TFT_WHITE); // Outline
  tft.fillRect(x + 2, y + 2, (int)fillWidth, barHeight - 4, TFT_GREEN);
  tft.fillRect(x + 2 + (int)fillWidth, y + 2, (barWidth - 4) - (int)fillWidth, barHeight - 4, TFT_BLACK);

  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  int pct = (progress * 100) / total;
  String txt = "Progress: " + String(pct) + "% ";
  tft.drawCentreString(txt, 160, y + 30, 2);
}

// --- Main Wallet Functions ---

void generateWallets(TFT_eSPI &tft) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_ORANGE, TFT_BLACK);
  tft.drawCentreString("GENERATING ADDRESSES", 160, 40, 2);

  for (int i = 0; i < totalAddrs; i++) {
    mockAddresses[i] = deriveBitcoinAddress();
    drawProgressBar(tft, i+1, totalAddrs);
    yield();
  }
  currentPage = 0;
}

// Helper: Convert Mnemonic -> Root Key
HDPrivateKey privHDRoot(String phrase) {
  HDPrivateKey root(phrase, "");
  return root;
}

// Helper: Root -> Account
HDPublicKey genSubAcc(HDPrivateKey root){
  HDPrivateKey account;
  account = root.derive("m/84'/0'/0'"); // Path Native Segwit (Zpub)
  account.type = UNKNOWN_TYPE;
  return(account.xpub());
}

// Helper: Account -> Address
String genHDAddr(HDPublicKey xpub, int i) {
  HDPublicKey pub = xpub.child(0).child(i);
  return String(pub.address());
}

// Display Logic
void displayPatch(TFT_eSPI &tft, int i, String txt, void (*smartDelayCallback)(unsigned long)){
  int startY = 90;
  int lineHeight = 40;
  int currentY = startY + (i % addrsPerPage) * lineHeight;

  tft.fillRect(0, currentY, 320, lineHeight, TFT_BLACK);

  tft.setCursor(0, currentY);
  tft.setTextSize(1);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.printf("#%02d: ", i);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println(txt);
  if(smartDelayCallback != nullptr) smartDelayCallback(300);
  String bal = getBalance(txt);
  if(smartDelayCallback != nullptr) smartDelayCallback(300);

  if (bal != "0 sats" && bal != "Json Err" && bal != "HTTP Err" && bal != "Conn Err" && bal != "Err" ){
      founded = true;
  }

  // Draw balance
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(150, currentY+25);
  tft.print(bal);
  smartDelayCallback(1500);

  // smartDelay Callback
  if(smartDelayCallback != nullptr) {
      smartDelayCallback(200);
  } else {
      delay(200);
  }
}

void displayCurrentPage(TFT_eSPI &tft, bool &isAutoRun, void (*smartDelayCallback)(unsigned long)) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setCursor(0, 10);
  tft.setTextSize(1);
  tft.setTextFont(2);
  tft.printf("Page %d/%d (Total %d)\n", currentPage+1, totalAddrs / addrsPerPage, totalAddrs);
  tft.println("-----------------------");

  int startIdx = currentPage * addrsPerPage;
  for (int i = startIdx; i < startIdx + addrsPerPage; i++){
    if (!isAutoRun) return;

    // Show Mnemonic
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.printf("#%02d: ", i+1);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.println(mockAddresses[i]);

    // Derive & Show Addresses
    HDPrivateKey AccPub = privHDRoot(mockAddresses[i]);
    HDPublicKey subAccPub = genSubAcc(AccPub);

    for(int j = 0; j < totalAddrs; j ++) {
       String addr = genHDAddr(subAccPub, j);
       displayPatch(tft, j, addr, smartDelayCallback);
       if(founded == true) {
           isAutoRun = false;
           founded = false;
           return;
       }
    }
    currentPage++;
  }

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setCursor(0, 125);
}
