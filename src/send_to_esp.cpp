/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "send_to_esp.h"


void on_connect_bt(){
    delay(1000);
    String dest = "1";
    String svc1 = "1";
    String svc7 = "7";
    // Serial.println("++++++++++++++++++++++++++++++++++++++");
    // Serial.println("on_connect_bt");
    // Serial.println("++++++++++++++++++++++++++++++++++++++");

    if (bt_connected){
        Serial.println("++++++++++++++++++++++++++++++++++++++");
        Serial.println("++++++++++++++++++++++++++++++++++++++");
        Serial.println("on_connect_bt 1");
        Serial.println("++++++++++++++++++++++++++++++++++++++");
        Serial.println("++++++++++++++++++++++++++++++++++++++");
        uint16_t addr;
        int data = 0;
        int service;
        int pid;
        String dataStr, svcStr, pidStr = "";

         
        gh.broadcastService1("0", uart_send_cb);
        delay(100);
        gh.broadcastService2("0", uart_send_cb);
        delay(100);
        gh.broadcastService3("0", uart_send_cb, false);
        delay(100);
        gh.broadcastService4("0", uart_send_cb, false);
        delay(100);
        gh.broadcastService5("0", uart_send_cb);
        delay(100);
        gh.broadcastService7("0", uart_send_cb);
        delay(100);
    
    }
}

void send_ana_values(){
    // Serial.println ("send ana values");
    Serial.println (bt_connected);
    Serial.println (wifi_connected);
    Serial.println (ha_connected);
    if (!pauseSensorSends){
        // if ((bt_connected) || (wifi_connected) || ha_connected){
            uint16_t addr;
            int data = 0; 
            int service;
            int pid;
            String dataStr, svcStr, pidStr = "";
            String dest = "1";
            // gh.broadcastService1("0", send_esp_bt);
            // delay(10);
            // Serial.println ("=========================================");
            // Serial.println ("Broadcast");
            // Serial.println ("=========================================");
            // // Serial.println ("=========================================");
            // // Serial.println (gh.getValueS1ByName("light_pwm_stp"));
            // // Serial.println (gh.getValueS5ByName("light_pwm"));
            // Serial.println ("Broadcast");
            // Serial.println ("=========================================");
            // Serial.println ("=========================================");
            // Serial.println (gh.getValueS1ByName("light_pwm_stp"));
            // Serial.println (gh.getValueS5ByName("light_pwm"));
            // Serial.println ("=========================================");
            // Serial.println ("=========================================");
            // Serial.println ("=========================================");



            gh.broadcastService2("0", uart_send_cb);
            delay(100);
            gh.broadcastService3("0", uart_send_cb, false);
            delay(100);
            gh.broadcastService4("0", uart_send_cb, false);
            delay(100); 
            gh.broadcastService5("0", uart_send_cb);
            delay(100);  
            gh.broadcastService1("0", uart_send_cb);
            delay(100);
            gh.broadcastService7("0", uart_send_cb);
            delay(100);       
        // }    
    }


}