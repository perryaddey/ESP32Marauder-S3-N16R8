#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>

constexpr int TFT_CS = 10;
constexpr int TFT_DC = 14;
constexpr int TFT_RESET = 21;
constexpr int TFT_SCK = 12;
constexpr int TFT_MISO = 13;
constexpr int TFT_MOSI = 11;
constexpr int TOUCH_CS = 9;
constexpr int BACKLIGHT_PIN = 4;

Adafruit_ILI9341 display(
  TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RESET, TFT_MISO);
XPT2046_Touchscreen touch(TOUCH_CS);

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ILI9341 display test starting");

  pinMode(TFT_CS, OUTPUT);
  pinMode(TFT_DC, OUTPUT);
  pinMode(TFT_RESET, OUTPUT);
  pinMode(TOUCH_CS, OUTPUT);
  pinMode(BACKLIGHT_PIN, OUTPUT);
  digitalWrite(TFT_CS, HIGH);
  digitalWrite(TFT_DC, HIGH);
  digitalWrite(TOUCH_CS, HIGH);
  digitalWrite(BACKLIGHT_PIN, HIGH);

  display.begin();
  display.setRotation(1);

  display.fillScreen(ILI9341_BLUE);
  display.setTextColor(ILI9341_WHITE);
  display.setTextSize(2);
  display.setCursor(20, 30);
  display.println("TOUCH TEST");
  display.setTextSize(1);
  display.setCursor(20, 70);
  display.println("Tap anywhere");

  SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TOUCH_CS);
  touch.begin();
  SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TOUCH_CS);
  touch.setRotation(1);

  Serial.println("Touch test ready");
}

void loop() {
  if (touch.touched()) {
    TS_Point point = touch.getPoint();
    Serial.printf("Touch: X=%d Y=%d Pressure=%d\n", point.x, point.y, point.z);

    display.fillRect(20, 110, 280, 30, ILI9341_BLUE);
    display.setCursor(20, 110);
    display.printf("X:%d Y:%d Z:%d", point.x, point.y, point.z);
    delay(150);
  }

  delay(10);
}
