/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "service_06.h"


void on_service_0x06(String line_in){ 
    split_msg_5(line1);
    int i = toHexc(retMsg5[2]);

    switch (i) {
        case 0x00:
            // Serial.println("on/off 0x04 0x00 Fan Desum");
            com_0x06_0x00(retMsg5[3]);
            break;
        case 0x01:
            // Serial.println("on/off 0x04 0x00 Fan Desum");
            com_0x06_0x00(retMsg5[3]);
            break;    
    }
}

    void com_0x06_0x00(String command){     
        // Serial.println("wifi IniT");
        

    }    

