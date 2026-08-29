#include <Arduino.h>
#include <ESP32-HUB75-VirtualMatrixPanel_T.hpp>

#define PANEL_RES_X 64
#define PANEL_RES_Y 32

#define VDISP_NUM_ROWS 1
#define VDISP_NUM_COLS 1

#define PANEL_CHAIN_LEN (VDISP_NUM_ROWS * VDISP_NUM_COLS)
#define PANEL_CHAIN_TYPE CHAIN_NONE
// Mapping for this panel now lives in the library as FOUR_SCAN_5PX_64X32HIGH
// (ESP32-HUB75-VirtualMatrixPanel_T.hpp), derived by probing this module.
#define PANEL_SCAN_TYPE FOUR_SCAN_5PX_64X32HIGH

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


#define PROBE_MODE 0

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
const uint16_t myORANGE = 0xFC00;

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
  dma_display->setBrightness8(50);
  dma_display->clearScreen();

  virtualDisp = new VirtualMatrixPanel_T<PANEL_CHAIN_TYPE, MyScanTypeMapping>(
    VDISP_NUM_ROWS, VDISP_NUM_COLS, PANEL_RES_X, PANEL_RES_Y);
  virtualDisp->setDisplay(*dma_display);
}

void loop() {

  // 1) Corner + center markers on the full 64x32 virtual canvas.
  //    With the mapping correct these 4x4 squares sit cleanly in the four
  //    corners and the middle, no torn or displaced pixels.
  virtualDisp->clearScreen();
  virtualDisp->fillRect(0, 0, 4, 4, myMAGENTA);   // top-left
  virtualDisp->fillRect(60, 0, 4, 4, myBLUE);     // top-right
  virtualDisp->fillRect(0, 28, 4, 4, myCYAN);     // bottom-left
  virtualDisp->fillRect(60, 28, 4, 4, myGREEN);   // bottom-right
  virtualDisp->fillRect(30, 14, 4, 4, myYELLOW);  // center
  delay(3000);

  // 2) A 1px border plus both diagonals - the strictest single-pixel test.
  virtualDisp->clearScreen();
  virtualDisp->drawRect(0, 0, 64, 32, myWHITE);
  for (int i = 0; i < 32; i++) {
    virtualDisp->drawPixel(i * 2, i, myRED);
    virtualDisp->drawPixel(63 - i * 2, i, myCYAN);
  }
  delay(3000);

  // 3) Text - only readable if every pixel lands exactly right.
  virtualDisp->clearScreen();
  virtualDisp->setTextSize(1);
  virtualDisp->setFont(nullptr);
  virtualDisp->setTextWrap(true);
  virtualDisp->setCursor(2, 4);
  virtualDisp->setTextColor(myMAGENTA);
  virtualDisp->print("FRAS");
  virtualDisp->setTextColor(myWHITE);
  virtualDisp->print(" - ");
  virtualDisp->setTextColor(myGREEN);
  virtualDisp->print("andrei");
  virtualDisp->setCursor(2, 18);
  virtualDisp->setTextColor(myCYAN);
  virtualDisp->print("P5 64x32 OK");
  delay(3000);

  // 4) Horizontal bands - a scan-band error shows up instantly here.
  virtualDisp->clearScreen();
  virtualDisp->fillRect(0, 0, 64, 8, myRED);
  virtualDisp->fillRect(0, 8, 64, 8, myYELLOW);
  virtualDisp->fillRect(0, 16, 64, 8, myGREEN);
  virtualDisp->fillRect(0, 24, 64, 8, myBLUE);
  delay(3000);

  // 5) Three 10x10 squares, each with both diagonals drawn inside. The
  //    diagonals must meet exactly in the middle and touch all four corners.
  virtualDisp->clearScreen();
  const int sqY = 11;
  const int sqX[3] = { 4, 27, 50 };
  const uint16_t sqCol[3] = { myRED, myGREEN, myCYAN };
  for (int s = 0; s < 3; s++) {
    int x0 = sqX[s], y0 = sqY;
    virtualDisp->drawRect(x0, y0, 10, 10, sqCol[s]);
    for (int i = 0; i < 10; i++) {
      virtualDisp->drawPixel(x0 + i, y0 + i, myWHITE);      // '\' diagonal
      virtualDisp->drawPixel(x0 + 9 - i, y0 + i, myYELLOW); // '/' diagonal
    }
  }
  delay(3000);

  // 6) Circles - the harshest geometry test: any mapping error turns a
  //    circle into a broken or doubled arc.
  virtualDisp->clearScreen();
  virtualDisp->drawCircle(15, 15, 14, myCYAN);
  virtualDisp->drawCircle(15, 15, 8, myMAGENTA);
  virtualDisp->fillCircle(48, 15, 6, myBLUE);
  virtualDisp->drawCircle(48, 15, 12, myYELLOW);
  virtualDisp->drawCircle(48, 15, 14, myGREEN);
  delay(3000);
}


