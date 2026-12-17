/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "receive_data_can.h"

#include <Arduino.h>

void receive_can(int rxId, int service,  byte rec_data[8]);
// void service_0x01_can(byte rec_data[8]);
// void service_0x02_can(byte rec_data[8]);
// void service_0x03_can(byte rec_data[8]);
// void service_0x04_can(byte rec_data[8]);
// void service_0x05_can(byte rec_data[8]); 
// void service_0x06_can(byte rec_data[8]); 


// long unsigned int rxId;
// unsigned char len = 0;
// unsigned char rxBuf[8];
// char msgString[128];   
// byte data[8] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};  



void receive_can(int rxId, int service,  byte rec_data[8]){
    Serial.println("receive can");

    // switch (service)
    // {
    //     case 0x01:
    //         on_service_1(rxId, rec_data);;
    //         break;
    //     case 0x02:
    //         // Serial.println("service 2 CAN");
    //         on_service_0x02_can(rxId, rec_data);;
    //         break;
    //     case 0x03:
    //         // Serial.println("service 3");
    //         on_service_0x03_can(rxId,rec_data);
    //         break;    
    //     case 0x04:
    //         // Serial.println("service 4 can");
    //         on_service_0x04_can(rxId,rec_data);
    //         break;   
    //     case 0x05:
    //         on_service_0x05_can(rxId,rec_data);
    //         break;    
    //     case 0x06:
    //         // Serial.println("service 6");
    //         on_service_0x06_can(rxId, rec_data);
    //         break;       
    //     case 0x07:
    //         // Serial.println("service 7");
    //         on_service_0x07_can(rxId, rec_data);
    //         break;    
    //     case 0x0A:
    //         Serial.print("LifeBit: ");
    //         Serial.print(rxId, HEX);
    //         Serial.print(", ");
    //         Serial.print(service, HEX);
    //         Serial.print(", ");
    //         Serial.print(rec_data[0], HEX);
    //         Serial.print(", ");
    //         Serial.print(rec_data[1], HEX);
    //         Serial.print(", ");
    //         Serial.print(rec_data[2], HEX);
    //         Serial.print(", ");
    //         Serial.print(rec_data[3], HEX);
    //         Serial.print(", ");
    //         Serial.print(rec_data[4], HEX);
    //         Serial.print(", ");
    //         Serial.print(rec_data[5], HEX);
    //         Serial.print(", ");
    //         Serial.print(rec_data[6], HEX);
    //         Serial.print(", ");
    //         Serial.println(rec_data[7], HEX);
    //         // on_service_0x07_can(rxId, rec_data);
    //         break;              
    //     default:
    //         break;
    // }


}

