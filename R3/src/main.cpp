#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>

#define TFT_CS   10
#define TFT_DC   8
#define TFT_RST  9
#define TOUCH_CS 6

// Raw touch calibration — adjust after first test run
#define TOUCH_MIN_X 200
#define TOUCH_MAX_X 3800
#define TOUCH_MIN_Y 200
#define TOUCH_MAX_Y 3800

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen touch(TOUCH_CS);

int count = 0;
int btnX = 60, btnY = 100, btnW = 200, btnH = 80;

void updateCounterDisplay() {
  tft.fillRect(0, 220, 320, 40, ILI9341_BLACK);
  tft.setCursor(90, 230);
  tft.setTextSize(3);
  tft.setTextColor(ILI9341_GREEN);
  tft.print("Count: ");
  tft.print(count);
}

void drawButton() {
  tft.fillScreen(ILI9341_BLACK);
  tft.fillRoundRect(btnX, btnY, btnW, btnH, 10, ILI9341_BLUE);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(btnX + 30, btnY + 30);
  tft.print("TAP ME");
  updateCounterDisplay();
}

bool insideButton(int x, int y) {
  return x > btnX && x < btnX + btnW && y > btnY && y < btnY + btnH;
}

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(1);
  touch.begin();
  drawButton();
}

void loop() {
  if (touch.touched()) {
    TS_Point p = touch.getPoint();

    // Uncomment these two lines to find your screen's real raw min/max values:
    // Serial.print("Raw X: "); Serial.print(p.x);
    // Serial.print(" Raw Y: "); Serial.println(p.y);

    int x = map(p.x, TOUCH_MIN_X, TOUCH_MAX_X, 0, tft.width());
    int y = map(p.y, TOUCH_MIN_Y, TOUCH_MAX_Y, 0, tft.height());

    if (insideButton(x, y)) {
      count++;
      updateCounterDisplay();
      delay(250); // debounce
    }
  }
}