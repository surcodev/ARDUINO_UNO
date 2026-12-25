// Adafruit GFX Library (Adafruit) V 1.11.11
// MCUFRIEND_kbv (David Prentice)

#include <MCUFRIEND_kbv.h>
MCUFRIEND_kbv tft;

void setup() {
  uint16_t ID = tft.readID();
  if (ID == 0x0000 || ID == 0xFFFF) ID = 0x9486;
  tft.begin(ID);
  tft.setRotation(1);
  tft.fillScreen(0x0000);
  tft.fillRect(0,   0, 160, 100, 0xF800);
  tft.fillRect(160, 0, 160, 100, 0x07E0);
  tft.fillRect(320, 0, 160, 100, 0x001F);
  tft.setTextColor(0xFFFF);
  tft.setTextSize(3);
  tft.setCursor(20, 150);
  tft.print("ID: 0x");
  tft.print(ID, HEX);
}

void loop() {}
