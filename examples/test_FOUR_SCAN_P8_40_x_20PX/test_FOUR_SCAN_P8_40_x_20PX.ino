#include <Arduino.h>
#include <ESP32-HUB75-VirtualMatrixPanel_T.hpp>
#include "Fonts/arialbd13pt7b.h"
#include "Fonts/Org_01.h"
#include "Fonts/TomThumb.h"
#include "Fonts/FreeSans9pt7b.h"
#include "Fonts/FreeSansBold9pt7b.h"
#include "Fonts/FreeMono9pt7b.h"
#include "Fonts/FreeMonoBold9pt7b.h"
#include "Fonts/FreeMonoOblique9pt7b.h"
#include "Fonts/FreeSansOblique9pt7b.h"
#include "Fonts/FreeSerif9pt7b.h"
#include "Fonts/FreeSerifBold9pt7b.h"
#include "Fonts/FreeSerifItalic9pt7b.h"
#include "Fonts/Picopixel.h"
#include "Fonts/Tiny3x3a2pt7b.h"

#define FONT3 &arialbd13pt7b
#define FONT_ORG01 &Org_01
#define FONT_TOMTHUMB &TomThumb
#define FONT_FREESANS9 &FreeSans9pt7b
#define FONT_FREESANSBOLD9 &FreeSansBold9pt7b
#define FONT_FREEMONO9 &FreeMono9pt7b
#define FONT_FREEMONOBOLD9 &FreeMonoBold9pt7b
#define FONT_FREEMONOOBLIQUE9 &FreeMonoOblique9pt7b
#define FONT_FREESANSOBLIQUE9 &FreeSansOblique9pt7b
#define FONT_FREESERIF9 &FreeSerif9pt7b
#define FONT_FREESERIFBOLD9 &FreeSerifBold9pt7b
#define FONT_FREESERIFITALIC9 &FreeSerifItalic9pt7b
#define FONT_PICOPIXEL &Picopixel
#define FONT_TINY3X3 &Tiny3x3a2pt7b
#define PANEL_RES_X 40
#define PANEL_RES_Y 20

#define VDISP_NUM_ROWS 1
#define VDISP_NUM_COLS 2

#define PANEL_CHAIN_LEN (VDISP_NUM_ROWS * VDISP_NUM_COLS)
#define PANEL_CHAIN_TYPE CHAIN_TOP_RIGHT_DOWN //CHAIN_NONE
#define PANEL_SCAN_TYPE FOUR_SCAN_P8_40_x_20PX_HIGH

// HUB75 pins
#define R1 2   //2
#define G1 15  //15
#define BL1 4
#define R2 16
#define G2 27
#define BL2 17
#define CH_A 5
#define CH_B 18
#define CH_C 19
#define CH_D -1  //21
#define CH_E -1  //12
#define CLK 22
#define LAT 26
#define OE 25

// Bitmap-uri 8x8 monocrome (1 bit/pixel, 1 octet per rand, MSB = pixel din stanga).
// bit=1 -> pixel aprins cu culoarea data la drawBitmap().
const uint8_t PROGMEM iconSmiley[] = {
  0x7E, 0x81, 0xA5, 0x81, 0x81, 0x99, 0x66, 0x3C
};
const uint8_t PROGMEM iconSad[] = {
  0x7E, 0x81, 0xA5, 0x81, 0x81, 0x3C, 0x66, 0x99
};
const uint8_t PROGMEM iconHeart[] = {
  0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00
};
const uint8_t PROGMEM iconStar[] = {
  0x18, 0x18, 0xFF, 0x7E, 0x3C, 0x7E, 0xC3, 0x81
};

MatrixPanel_I2S_DMA *dma_display = nullptr;

using MyScanTypeMapping = ScanTypeMapping<PANEL_SCAN_TYPE>;
VirtualMatrixPanel_T<PANEL_CHAIN_TYPE, MyScanTypeMapping> *virtualDisp = nullptr;

HUB75_I2S_CFG::i2s_pins _pins = { R1, G1, BL1, R2, G2, BL2,
                                  CH_A, CH_B, CH_C, CH_D, CH_E, LAT, OE, CLK };

// Standard colors (only 1-bit depth used)
const uint16_t myRED = 0xF800;
const uint16_t myGREEN = 0x07E0;
const uint16_t myBLUE = 0x001F;
const uint16_t myWHITE = 0xFFFF;
const uint16_t myYELLOW = 0xFFE0;
const uint16_t myCYAN = 0x07FF;
const uint16_t myMAGENTA = 0xF81F;
const uint16_t myBLACK = 0x0000;



void setup() {
  //Serial.begin(115200);
  delay(2000);

  HUB75_I2S_CFG mxconfig(
    PANEL_RES_X * 2,  // DO NOT CHANGE - electrical width (four-scan)
    PANEL_RES_Y / 2,  // DO NOT CHANGE - electrical height (four-scan)
    PANEL_CHAIN_LEN,
    _pins);
  mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_5M;  // 10 MHz real - sub pragul de artefacte
  mxconfig.clkphase = false;
  mxconfig.driver = HUB75_I2S_CFG::ICN2038S;  //ICN2038S; ///SM16269S
  mxconfig.setPixelColorDepthBits(8);         // ~610 Hz refresh
  mxconfig.latch_blanking = 4;                // default 1; ajută la fantome
                                              //mxconfig.line_decoder = HUB75_I2S_CFG::TYPE595;
                                              //mxconfig.min_refresh_rate = 100;

  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();
  dma_display->setBrightness8(255);
  dma_display->clearScreen();

  virtualDisp = new VirtualMatrixPanel_T<PANEL_CHAIN_TYPE, MyScanTypeMapping>(
    VDISP_NUM_ROWS, VDISP_NUM_COLS, PANEL_RES_X, PANEL_RES_Y);
  virtualDisp->setDisplay(*dma_display);
}

void loop() {

  virtualDisp->clearScreen();
  virtualDisp->fillRect(0, 0, 4, 4, myMAGENTA);  // (x, y, w, h, color)
  virtualDisp->fillRect(76, 0, 4, 4, myBLUE);
  virtualDisp->fillRect(0, 16, 4, 4, myCYAN);
  virtualDisp->fillRect(76, 16, 4, 4, myGREEN);

  virtualDisp->fillRect(36, 0, 4, 4, myRED);  // (x, y, w, h, color)
  virtualDisp->fillRect(40, 0, 4, 4, myYELLOW);
  virtualDisp->fillRect(36, 16, 4, 4, myBLUE);
  virtualDisp->fillRect(40, 16, 4, 4, myGREEN);

  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(nullptr);
  virtualDisp->setTextWrap(false);

  virtualDisp->setCursor(2, 6);
  virtualDisp->setTextColor(myMAGENTA);
  virtualDisp->print("FRAS");
  //virtualDisp->print("FRAS");
  virtualDisp->setTextColor(myWHITE);
  virtualDisp->print(" - ");
  virtualDisp->setTextColor(myGREEN);
  virtualDisp->print("andrei");

  delay(3000);

  virtualDisp->clearScreen();
  virtualDisp->fillRect(0, 0, 40, 20, myRED);
  virtualDisp->fillRect(40, 0, 40, 20, myBLUE);
 
  delay(3000);

  virtualDisp->clearScreen();
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(FONT3);
  virtualDisp->setCursor(0, 18);
  virtualDisp->print("Hello World!");
  delay(3000);

   virtualDisp->clearScreen();
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(FONT_ORG01);
  virtualDisp->setCursor(0, 10);
  virtualDisp->print("FONT_ORG01");
  delay(3000);
  //  virtualDisp->clearScreen();
  // virtualDisp->setTextColor(myCYAN);
  // virtualDisp->setTextSize(1);
  // virtualDisp->setFont(FONT_TOMTHUMB);
  // virtualDisp->setCursor(0, 10);
  // virtualDisp->print("TOMTHUMB");
  // delay(3000);
   virtualDisp->clearScreen();
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(FONT_FREESANS9);
  virtualDisp->setCursor(0, 18);
  virtualDisp->print("FREESANS9");
  delay(3000);

  virtualDisp->clearScreen();
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(FONT_FREESANSBOLD9);
  virtualDisp->setCursor(0, 18);
  virtualDisp->print("SANSBOLD9");
  delay(3000);

  virtualDisp->clearScreen();
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(FONT_FREEMONO9);
  virtualDisp->setCursor(0, 18);
  virtualDisp->print("MONO9");
  delay(3000);

  virtualDisp->clearScreen();
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(FONT_FREEMONOBOLD9);
  virtualDisp->setCursor(0, 18);
  virtualDisp->print("MONOBOLD9");
  delay(3000);

  // virtualDisp->clearScreen();
  // virtualDisp->setTextColor(myCYAN);
  // virtualDisp->setTextSize(1);
  // virtualDisp->setFont(FONT_FREEMONOOBLIQUE9);
  // virtualDisp->setCursor(0, 18);
  // virtualDisp->print("MONOOBL9");
  // delay(3000);

  // virtualDisp->clearScreen();
  // virtualDisp->setTextColor(myCYAN);
  // virtualDisp->setTextSize(1);
  // virtualDisp->setFont(FONT_FREESANSOBLIQUE9);
  // virtualDisp->setCursor(0, 18);
  // virtualDisp->print("SANSOBL9");
  // delay(3000);

  virtualDisp->clearScreen();
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(FONT_FREESERIF9);
  virtualDisp->setCursor(0, 18);
  virtualDisp->print("SERIF9");
  delay(3000);

  virtualDisp->clearScreen();
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(FONT_FREESERIFBOLD9);
  virtualDisp->setCursor(0, 18);
  virtualDisp->print("SERIFBOLD9");
  delay(3000);

  //virtualDisp->clearScreen();
  //virtualDisp->setTextColor(myCYAN);
  //virtualDisp->setTextSize(1);
  //virtualDisp->setFont(FONT_FREESERIFITALIC9);
  //virtualDisp->setCursor(0, 18);
  //virtualDisp->print("SERIFITAL9");
  //delay(3000);

  // Picopixel: font foarte mic, aproape fara baseline offset
  // virtualDisp->clearScreen();
  // virtualDisp->setTextColor(myCYAN);
  // virtualDisp->setTextSize(1);
  // virtualDisp->setFont(FONT_PICOPIXEL);
  // virtualDisp->setCursor(0, 6);
  // virtualDisp->print("PICOPIXEL TEST");
  // delay(3000);

  // Tiny3x3: extrem de mic, util doar pentru cifre/text scurt
  // virtualDisp->clearScreen();
  // virtualDisp->setTextColor(myCYAN);
  // virtualDisp->setTextSize(1);
  // virtualDisp->setFont(FONT_TINY3X3);
  // virtualDisp->setCursor(0, 5);
  // virtualDisp->print("TINY3X3 12345");
  // delay(3000);

  // Emoticoane: bitmap 8x8, desenat de 3 ori marit (scale) prin desenare pixel-cu-pixel,
  // ca sa se vada mai bine pe panou (16x16 fizic).
  virtualDisp->clearScreen();
  drawBitmapScaled(iconSmiley, 4, 2, 2, myYELLOW);
  drawBitmapScaled(iconHeart, 44, 2, 2, myRED);
  delay(3000);

  virtualDisp->clearScreen();
  drawBitmapScaled(iconSad, 4, 2, 2, myCYAN);
  drawBitmapScaled(iconStar, 44, 2, 2, myWHITE);
  delay(3000);
}

// Deseneaza un bitmap 8x8 (1 bit/pixel) marit de "scale" ori, pixel cu pixel,
// pentru ca drawBitmap() din Adafruit_GFX nu suporta scalare direct.
void drawBitmapScaled(const uint8_t *bitmap, int16_t x, int16_t y, int16_t scale, uint16_t color) {
  for (int8_t row = 0; row < 8; row++) {
    uint8_t line = pgm_read_byte(&bitmap[row]);
    for (int8_t col = 0; col < 8; col++) {
      if (line & (0x80 >> col)) {
        virtualDisp->fillRect(x + col * scale, y + row * scale, scale, scale, color);
      }
    }
  }
}
