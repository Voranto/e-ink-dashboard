#include <Arduino.h>
#include <SPI.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold18pt7b.h>

// Verified pins: SCK=13, MOSI=14, CS=15, RST=12, DC=11, BUSY=10
GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> display(
  GxEPD2_750_T7(15, 11, 12, 10)
);

void setup() {
  SPI.begin(13, -1, 14, 15);
  display.init(115200, true, 20, false);
  display.setRotation(0);

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);

    // Draw a framed banner and circle badge
    display.drawRoundRect(40, 40, 720, 400, 20, GxEPD_BLACK);
    display.fillCircle(400, 210, 70, GxEPD_BLACK);
    display.fillCircle(400, 210, 45, GxEPD_WHITE);

    // Draw centered-ish label below
    display.setFont(&FreeMonoBold18pt7b);
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(255, 340);
    display.print("HELLO E-INK!");
  } while (display.nextPage());

  
  display.hibernate();

}

void loop() {}
