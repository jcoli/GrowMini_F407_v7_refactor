/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "buttons.h"


// RotaryEncoder encoder1(ENC1_CLK, ENC1_DT, RotaryEncoder::LatchMode::TWO03);
// RotaryEncoder encoder2(ENC2_CLK, ENC2_DT, RotaryEncoder::LatchMode::TWO03);

const uint8_t BUTTON_PINS[NUM_BUTTONS] = {BD_0};
Bounce * buttons = new Bounce[NUM_BUTTONS];

void buttons_begin(){
    for (int i = 0; i < NUM_BUTTONS; i++) {
      buttons[i].attach( BUTTON_PINS[i] , INPUT_PULLDOWN  );       //setup the bounce instance for the current button
      buttons[i].interval(55);              // interval in ms
    }
    // attachInterrupt(digitalPinToInterrupt(ENC1_DT), checkPosition, CHANGE);
    // attachInterrupt(digitalPinToInterrupt(ENC1_CLK), checkPosition, CHANGE);
    // // attachInterrupt(digitalPinToInterrupt(ENC2_DT), checkPosition, CHANGE);
    // // attachInterrupt(digitalPinToInterrupt(ENC2_CLK), checkPosition, CHANGE);
}

void checkPosition(){
  // // Serial.println("checkPosition");
  // encoder1.tick();
  // // encoder2.tick(); 
  // check_button();
}  

void check_button(){ 


  //   for (int i = 0; i < NUM_BUTTONS; i++)  {
  //   buttons[i].update();
  //   if ( buttons[i].rose() ) {
  //     switch (i) {
  //       case 0:
  //         tft_page++;
  //         if (tft_page>4) tft_page=1;
  //         change_display();
  //         Serial.println("button0");
  //         break;
  //     }
      
  //   } 
  // }        

}

void change_display(){
  //  switch (tft_page) {
  //       case 1:
  //           // Serial.println("display case 1");
  //           show_display_1();
  //           break;
  //       case 2:
  //           // Serial.println("display case 2");
  //           show_display_2();
  //           break;    
  //       case 3:
  //           // Serial.println("display case 3");
  //           show_display_3();
  //           break;   
  //       case 4:
  //           // Serial.println("display case 3");
  //           show_display_rtc();
  //           break;         
  //   }
}
