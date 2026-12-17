// /**
// Version: 1a
// Tecnocoli - 04/2026
// jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
// STM32F407VET6 - Grown
// **/

// //#include "display.h"


// Adafruit_SH1106 display( OLED_RESET);

// void display_begin(){
//     Serial.println("start display");
//     Wire.setSDA(SDA1_DISPLAY);
//     Wire.setSCL(SCL1_DISPLAY);
//     Wire.begin();

//     display.begin(SH1106_SWITCHCAPVCC, 0x3c);
//     display.setRotation(4);
//     // display.invertDisplay(false);
//     display.clearDisplay();
//     display.display();
//     display.setTextSize(2); 
//     display.setTextColor(WHITE);
//     display.setCursor(0, 10);
//     // Display static text
    
//     display.setCursor(30, 10);
//     display.print("Green");
//     display.setCursor(20, 40);
//     display.print("Tomato!");
//     display.display();
//     delay(3000);
//     // display.invertDisplay(false);

//     // delay(2000);
//     drawLogo();
    
//     Serial.println("finish display");
        

// }

// // void show_display_rtc(){
// //     Serial.println("show_display_rtc");
// //     // rtc.getDate(&weekDay, &day, &month, &year);
// //     // rtc.getTime(&hours, &minutes, &seconds, &subSec);
// //     display.clearDisplay();
// //     // display.setTextColor(WHITE);
// //     // display.setCursor(15, 10);
// //     // display.setTextSize(2);
// //     display.setTextColor(WHITE);
// //         display.setCursor(25, 0);
// //         display.setTextSize(2);
// //         display.print("Temp");
// //     Serial.println("show_display_rtc 1");
// //     // // display.printf("%02d/%02d/%02d ", day, month, year);
// //     // Serial.println("show_display_rtc 1a");
// //     // display.setCursor(30, 40);
// //     // Serial.println("show_display_rtc 1b");
// //     // // display.printf("%02d:%02d", hours, minutes);
// //     Serial.println("show_display_rtc 1c");
// //     display.display(); 
// //     Serial.println("show_display_rtc 2");
// // }



// void show_display_1(){
//         display.clearDisplay();
//         display.setTextColor(WHITE);
//         display.setCursor(25, 0);
//         display.setTextSize(2);
//         display.print("Temp");
//         display.setCursor(85, 0);
//         display.print("Hum");
//         display.setCursor(0, 20);
//         display.print("I");
//         display.setCursor(0, 40);
//         display.print("E");

//         display.setCursor(22, 20);
//         display.print(gh.getSensorValueByName("temp_int"),1);
//         display.setCursor(22, 40);
//         display.print(gh.getSensorValueByName("temp_ext"),1);

//         display.setCursor(80, 20);
//         display.print(gh.getSensorValueByName("hum_int"),1);
//         display.setCursor(80, 40);
//         display.print(gh.getSensorValueByName("hum_ext"),1);

//         display.display(); 
// }

// void show_display_2(){
//         int y = 0;
//         int d_y=9;
//         display.clearDisplay();
//         display.setTextColor(WHITE);
//         display.setCursor(0, y);
//         display.setTextSize(1);
//         display.print("Temp In:");
//         display.setCursor(53, y);
//         display.print(gh.getSensorValueByName("temp_int"),0);
//         display.setCursor(82, y);
//         display.print("Ex:");
//         display.setCursor(108, y);
//         display.print(gh.getSensorValueByName("temp_ext"),0);

//         y=y+d_y;

//         display.setCursor(0, y);
//         display.print("Hum In:");
//         display.setCursor(53, y);
//         display.print(gh.getSensorValueByName("hum_int"),0);
//         display.setCursor(82, y);
//         display.print("Ex:");
//         display.setCursor(108, y);
//         display.print(gh.getSensorValueByName("hum_ext"),0);

//         y=y+d_y;

//         display.setCursor(0, y);
//         display.print("Soil Hum:");
//         display.setCursor(53, y);
//         display.print(gh.getSensorValueByName("soil_1_hum"),0);
//         display.setCursor(82, y);
//         display.print("VPD:");
//         display.setCursor(108, y);
//         display.print(gh.getSensorValueByName("vpd_int"),1);
        
//         y=y+d_y;

//         display.setCursor(0, y);
//         display.print("Fan 1:");
//         display.setCursor(53, y);
//         display.print(gh.getActuatorValueByName("fan1_on") ? "ON" : "OFF");
        
//         display.setCursor(82, y);
//         display.print("PWM:");
//         display.setCursor(108, y);
//         display.print(gh.getValueS5ByName("fan1_pwm"));

//         y=y+d_y;

//         display.setCursor(0, y);
//         display.print("Light:");
//         display.setCursor(53, y);
//         display.print(gh.getActuatorValueByName("light_on") ? "ON" : "OFF");
        
//         display.setCursor(82, y);
//         display.print("PWM:");
//         display.setCursor(108, y);
//         display.print(gh.getValueS5ByName("light_pwm"));
        

//         y=y+d_y;        

       
//         display.setCursor(0, y);
//         display.print("Relay 1:");
//         display.setCursor(53, y);
//         display.print(gh.getActuatorValueByName("relay_1_on") ? "ON" : "OFF");
        
//         display.setCursor(82, y);
//         display.print("2:");
//         display.setCursor(108, y);
//         display.print(gh.getActuatorValueByName("relay_2_on") ? "ON" : "OFF");
    
//         y=y+d_y;        

//         display.display(); 
// }

// void drawLogo() {
//     display.clearDisplay();

//     display.drawBitmap(
//     (display.width()  - LOGO_WIDTH ) / 2,
//     (display.height() - LOGO_HEIGHT) / 2,
//     GrowTomato_white_pcb, LOGO_WIDTH, LOGO_HEIGHT, 1);
//     display.display();
  
// }

// void show_display_3(){
//         int y = 0;
//         int d_y=9;
//         display.clearDisplay();
//         display.setTextColor(WHITE);
//         display.setCursor(0, y);
//         display.setTextSize(1);


//         // display.print("Temp In:");
//         // display.setCursor(53, y);
//         // display.print(gh.getSensorValueByName("temp_int"),0);
//         // display.setCursor(82, y);
//         // display.print("Ex:");
//         // display.setCursor(108, y);
//         // display.print(gh.getSensorValueByName("temp_ext"),0);

//         // y=y+d_y;

//         // display.setCursor(0, y);
//         // display.print("Hum In:");
//         // display.setCursor(53, y);
//         // display.print(gh.getSensorValueByName("hum_int"),0);
//         // display.setCursor(82, y);
//         // display.print("Ex:");
//         // display.setCursor(108, y);
//         // display.print(gh.getSensorValueByName("hum_ext"),0);

//         // y=y+d_y;

//         // display.setCursor(0, y);
//         // display.print("Soil Hum:");
//         // display.setCursor(53, y);
//         // display.print(gh.getSensorValueByName("soil_1_hum"),0);
//         // display.setCursor(82, y);
//         // display.print("Pump:");
//         // display.setCursor(108, y);
//         // display.print(gh.getActuatorValueByName("pump_irr_on") ? "ON" : "OFF");
        
//         // y=y+d_y;

//         display.setCursor(0, y);
//         display.print("Fan 1:");
//         display.setCursor(53, y);
//         display.print(gh.getActuatorValueByName("fan1_on") ? "ON" : "OFF");
        
//         display.setCursor(82, y);
//         display.print("PWM:");
//         display.setCursor(108, y);
//         display.print(gh.getValueS5ByName("fan1_pwm"));

//         y=y+d_y;

//         // display.setCursor(0, y);
//         // display.print("Fan 2:");
//         // display.setCursor(53, y);
//         // display.print(gh.getActuatorValueByName("fan2_on") ? "ON" : "OFF");
        
//         // display.setCursor(82, y);
//         // display.print("PWM:");
//         // display.setCursor(108, y);
//         // display.print(gh.getValueS5ByName("fan2_pwm"));
        

//         // y-y+d_y;        

//         // display.setCursor(0, y);
//         // display.print("Fan 3:");
//         // display.setCursor(53, y);
//         // if (fan2_inf_on){
//         //     display.print("ON");                
//         // }else{
//         //     display.print("OFF");
//         // }
//         // display.setCursor(82, y);
//         // display.print("PWM:");
//         // display.setCursor(104, y);
//         // display.print(fan3_inf_pwm);

//         // y=y+d_y;

//         display.setCursor(0, y);
//         display.print("Light:");
//         display.setCursor(53, y);
//         display.print(gh.getActuatorValueByName("light_on") ? "ON" : "OFF");
        
//         display.setCursor(82, y);
//         display.print("PWM:");
//         display.setCursor(108, y);
//         display.print(gh.getValueS5ByName("light_pwm"));

//         y=y+d_y;

//         display.setCursor(0, y);
//         display.print("Lv Ir L:");
//         display.setCursor(53, y);
//         display.print(gh.getStatusValueByName("level_irrig_l") ? "ON" : "OFF");
        
//         display.setCursor(82, y);
//         display.print("LL:");
//         display.setCursor(108, y);
//         display.print(gh.getStatusValueByName("level_irrig_ll") ? "ON" : "OFF");
    
//         y=y+d_y;

//         display.setCursor(0, y);
//         display.print("Lv Hum L:");
//         display.setCursor(53, y);
//         display.print(gh.getStatusValueByName("level_hum_l") ? "ON" : "OFF");
        
        

//         display.display(); 
// }



// void scan_i2c(){
//     byte error, address;  
//     int nDevices;

//     Serial.println("Scanning...");

//     nDevices = 0;
//     for(address = 1; address < 127; address++) {
//         // The i2c_scanner uses the return value of
//         // the Write.endTransmisstion to see if
//         // a device did acknowledge to the address.

//         Wire.beginTransmission(address);
//         error = Wire.endTransmission();

//         if (error == 0) {
//         Serial.print("I2C device found at address 0x");
//         if (address < 16)
//             Serial.print("0");
//         Serial.println(address, HEX);

//         nDevices++;
//         }
//         else if (error == 4) {
//         Serial.print("Unknown error at address 0x");
//         if (address < 16)
//             Serial.print("0");
//         Serial.println(address, HEX);
//         }
//     }
//     if (nDevices == 0){
//         Serial.println("No I2C devices found");
//     }else{
//         Serial.println("done");
//     }
//     // delay(5000);           // wait 5 seconds for next scan
//     //     digitalWrite(PB2, !digitalRead(PB2));
    
// }


