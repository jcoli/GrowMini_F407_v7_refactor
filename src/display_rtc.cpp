// /**
// Version: 1a
// Tecnocoli - 04/2026
// jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
// STM32F407VET6 - Grown
// **/

// #include "display_rtc.h"

// #include <Wire.h>
// #include <Adafruit_GFX.h>
// // #include <Adafruit_SSD1306.h>
// // #include <Adafruit_SH1106.h>


// extern STM32RTC& rtc;

// extern Adafruit_SH1106 display;


// void show_display_rtc(){
//     // Serial.println("show_display_rtc");
//     rtc.getDate(&weekDay, &day, &month, &year);
//     rtc.getTime(&hours, &minutes, &seconds, &subSec);
//     display.clearDisplay();
//     display.setTextColor(WHITE);
//     display.setCursor(15, 10);
//     display.setTextSize(2);
//     display.setTextColor(WHITE);
//     // Serial.println("show_display_rtc 1");
//     display.printf("%02d/%02d/%02d ", day,+","+ month, year);
//     // Serial.println("show_display_rtc 1a");
//     display.setCursor(30, 40);
//     // Serial.println("show_display_rtc 1b");
//     display.printf("%02d:%02d", hours, minutes);
//     // Serial.println("show_display_rtc 1c");//#include "display_rtc.h"send_esp_bt
//     display.display(); 
//     // Serial.println("show_display_rtc 2");
//     String msg = String(year) +","+
//                  String(month) +","+
//                  String(day) +","+ 
//                  String(hours)+","+
//                  String(minutes)+","+
//                  String(seconds);
//     send_esp_bt("9", "9","9",msg);
// }
