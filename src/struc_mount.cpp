/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include <Arduino.h>
#include <SPI.h>

#include "defines.h"
#include "io_defines.h"
//#include "display.h"
#include "structures.h"
#include "program.h"
#include "eprom.h"

void struc_mount_begin();



extern byte minutes;
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;

extern bool first_run;

extern int language;


//Service 01



extern int relay_red[40];

extern String flag_set;
extern String flag_schedule;
extern bool irrig_status;


extern bool light_on;
extern bool pump_irr_on;
extern bool pump_hum_on;
extern bool pump_dehum_on;
extern bool relay_1_on;
extern bool relay_2_on;
extern bool relay_3_on;
extern bool relay_4_on;
extern bool relay_4_on;
extern bool relay_5_on;
extern bool relay_6_on;
extern bool fan1_inf_on;
extern bool fan2_inf_on;
extern bool fan3_inf_on;
extern bool hum_1_on;
extern bool dehum_1_on;

extern bool light_on_set;
extern bool pump_irr_on_set;
extern bool pump_hum_on_set;
extern bool relay_1_on_set;
extern bool relay_2_on_set;
extern bool relay_3_on_set;
extern bool relay_4_on_set;
extern bool fan1_inf_on_set;
extern bool fan2_inf_on_set;
extern bool hum_1_on_set;

extern bool fan1_inf_pwm_set;
extern bool fan2_inf_pwm_set;
extern bool light_pwm_set;
extern bool hum_pwm_set;

extern String timeStampSchedule;
extern String flag_set;
extern String flag_schedule;

extern bool soil_hum_dig;

extern bool bt_connected;
extern bool wifi_connected;
extern bool ha_connected;


extern int fan1_inf_pwm;
extern int fan2_inf_pwm;
extern int fan3_inf_pwm;
extern int light_pwm;
extern int hum_pwm;

extern float VRef;
extern float intTemp;

extern bool ch_page;
extern bool ch_page_ana;
extern int tft_page;
extern int tft_page_ant;
extern int tft_sub_page;
extern int tft_sub_page_ant;
extern int draw_tab;
extern int draw_page;

extern String timeStampSchedule;

extern String ipaddress;
extern String gateway;
extern String subnet;
extern String ssid_name;
extern String ssid_pwd;
extern String ha_ip;
extern String ha_user;
extern String ha_pwd;
extern String ha_device_name;
extern String owner_name;
extern String user_name;
extern String user_pwd;
extern String bt_name;

// extern var_grow var_grow_1[60];
// extern var_grow var_grow_2[20];
// extern var_grow var_grow_3[20];
// extern var_grow var_grow_4[20];
// extern var_grow var_grow_5[20];
// extern var_grow var_grow_6[20];
// extern var_grow var_grow_7[20];
extern var_grow var_grow_8[20]; 
extern var_grow var_grow_9[20];
extern var_grow var_grow_A[20];

void struc_mount_begin(){

    Serial.println("struc_mount_begin");
    delay(1000);
    // return;

    //===================================
    //===================================
    //===================================
    //      SERVICE 1
    //===================================
    //===================================

    
    
    
    //===================================
    //===================================
    //===================================
    //      SERVICE 2
    //===================================
    //===================================


    
       
    //===================================
    //===================================
    //===================================
    //      SERVICE 3
    //===================================
    //===================================

  

    
    //===================================
    //===================================
    //===================================
    //      SERVICE 4
    //===================================
    //===================================

    //initial address service 4 12304
    //last address service 4

    
    

    //===================================
    //===================================
    //===================================
    //      SERVICE 5
    //===================================
    //===================================

    

    //===================================
    //===================================
    //===================================
    //      SERVICE 6
    //===================================
    //===================================

    

    // var_grow_6[0].pid = 0x00;
    // var_grow_6[0].service = 0x06;
    // var_grow_6[0].device = 0x0F;
    // var_grow_6[0].descr = "Wifi Begin";

    // var_grow_6[1].pid = 0x01;
    // var_grow_6[1].service = 0x06;
    // var_grow_6[1].device = 0x0F;
    // var_grow_6[1].descr = "list networks";

    // var_grow_6[2].pid = 0x02;
    // var_grow_6[2].service = 0x06;
    // var_grow_6[2].device = 0x0F;
    // var_grow_6[2].descr = "chosen network";

    // var_grow_6[3].pid = 0x03;
    // var_grow_6[3].service = 0x06;
    // var_grow_6[3].device = 0x0F;
    // var_grow_6[3].descr = "update Variables";

    // var_grow_6[4].pid = 0x04;
    // var_grow_6[4].service = 0x06;
    // var_grow_6[4].device = 0x0F;
    // var_grow_6[4].descr = "wifi/bt - master";


    // var_grow_6[5].pid = 0x05;
    // var_grow_6[5].service = 0x06;
    // var_grow_6[5].device = 0x0F;
    // var_grow_6[5].descr = "life_bit";

    // var_grow_6[6].pid = 0x06;
    // var_grow_6[6].service = 0x06;
    // var_grow_6[6].device = 0x0F;
    // var_grow_6[6].descr = "Reset";

    // var_grow_6[7].pid = 0x07;
    // var_grow_6[7].service = 0x06;
    // var_grow_6[7].device = 0x0F;
    // var_grow_6[7].descr = "send time (ntp) wifi-master";

    // var_grow_6[8].pid = 0x08;
    // var_grow_6[8].service = 0x06;
    // var_grow_6[8].device = 0x0F;
    // var_grow_6[8].descr = "request wifi-init(esp)";

    // var_grow_6[9].pid = 0x09;
    // var_grow_6[9].service = 0x06;
    // var_grow_6[9].device = 0x0F;
    // var_grow_6[9].descr = "request init";

    //===================================
    //===================================
    //===================================
    //      SERVICE 7
    //===================================
    //===================================

    //initial address service 7 1024
    //last address service 7 7680
 

    

    
    

    //next address 2878
    
    //===================================
    //===================================
    //===================================
    //      SERVICE 8
    //===================================
    //===================================

    //initial address service 8 36864
    

    var_grow_8[0].pid = 0x00;
    var_grow_8[0].service = 0x07;
    var_grow_8[0].descr = "time_stamp_schedule";
    var_grow_8[0].eprom_address = 36864;
    var_grow_8[0].eprom_size = 255;
    var_grow_8[0].var_name = "timeStampSchedule";
    var_grow_8[0].var_string = &timeStampSchedule;

    var_grow_8[1].pid = 0x01;
    var_grow_8[1].service = 0x07;
    var_grow_8[1].descr = "Flag Schedule";
    var_grow_8[1].eprom_address = 36880;
    var_grow_8[1].eprom_size = 255;
    var_grow_8[1].var_name = "flag_schedule";
    var_grow_8[1].var_string = &flag_schedule;

    var_grow_8[2].pid = 0x02;
    var_grow_8[2].service = 0x07;
    var_grow_8[2].descr = "Flag Schedule";
    var_grow_8[2].eprom_address = 36880;
    var_grow_8[2].eprom_size = 255;
    var_grow_8[2].var_name = "flag_schedule";
    var_grow_8[2].var_string = &flag_set;


    //===================================
    //===================================
    //===================================
    //      SERVICE 9
    //===================================
    //===================================

    //initial address service 9 12304
    //last address service 4

    var_grow_9[0].pid = 0x01;
    var_grow_9[0].service = 0x09;
    var_grow_9[0].device = 0x0F;
    var_grow_9[0].descr = "Ventilador 1 Insuflamento";
    var_grow_9[0].oldValue = false;
    var_grow_9[0].unity = "B";
    var_grow_9[0].eprom_address = 24576;
    var_grow_9[0].eprom_size = 8;
    var_grow_9[0].var_name = "fan1_inf_on_set";
    var_grow_9[0].var_bool = &fan1_inf_on_set;
    
    
    var_grow_9[1].pid = 0x02;
    var_grow_9[1].service = 0x09;
    var_grow_9[1].device = 0x0F;
    var_grow_9[1].descr = "Ventilador 2 Insuflamento";
    var_grow_9[1].oldValue = false;
    var_grow_9[1].unity = "B";
    var_grow_9[1].eprom_address = 24592;
    var_grow_9[1].eprom_size = 8;
    var_grow_9[1].var_name = "fan2_inf_on_set";
    var_grow_9[1].var_bool = &fan2_inf_on_set;
    
    
    var_grow_9[2].pid = 0x06;
    var_grow_9[2].service = 0x09;
    var_grow_9[2].device = 0x0F;
    var_grow_9[2].descr = "Iluminação";
    var_grow_9[2].oldValue = false;
    var_grow_9[2].unity = "B";
    var_grow_9[2].eprom_address = 24608;
    var_grow_9[2].eprom_size = 8;
    var_grow_9[2].var_name = "light_on_set";
    var_grow_9[2].var_bool = &light_on_set;
    

    var_grow_9[3].pid = 0x09;
    var_grow_9[3].service = 0x09;
    var_grow_9[3].device = 0x0F;
    var_grow_9[3].descr = "Bomba Hum";
    var_grow_9[3].oldValue = false;
    var_grow_9[3].unity = "B";
    var_grow_9[3].eprom_address = 24624;
    var_grow_9[3].eprom_size = 8;
    var_grow_9[3].var_name = "pump_hum_on_set";
    var_grow_9[3].var_bool = &pump_hum_on_set;
    
    
    var_grow_9[3].pid = 0x0B;
    var_grow_9[3].service = 0x09;
    var_grow_9[3].device = 0x0F;
    var_grow_9[3].descr = "Bomba Rega";
    var_grow_9[3].oldValue = false;
    var_grow_9[3].unity = "B";
    var_grow_9[3].eprom_address = 24640;
    var_grow_9[3].eprom_size = 8;
    var_grow_9[3].var_name = "pump_irr_on_set";
    var_grow_9[3].var_bool = &pump_irr_on_set;
    
    
    var_grow_9[4].pid = 0x0C;
    var_grow_9[4].service = 0x09;
    var_grow_9[4].device = 0x0F;
    var_grow_9[4].descr = "Umidificador";
    var_grow_9[4].oldValue = false;
    var_grow_9[4].unity = "B";
    var_grow_9[4].eprom_address = 24656;
    var_grow_9[4].eprom_size = 8;
    var_grow_9[4].var_name = "hum_1_on_set";
    var_grow_9[4].var_bool = &hum_1_on_set;
    
        
    var_grow_9[5].pid = 0x0E;
    var_grow_9[5].service = 0x09;
    var_grow_9[5].device = 0x0F;
    var_grow_9[5].descr = "Relay 1";
    var_grow_9[5].oldValue = false;
    var_grow_9[5].unity = "B";
    var_grow_9[5].eprom_address = 24672;
    var_grow_9[5].eprom_size = 8;
    var_grow_9[5].var_name = "relay_1_on_set"; 
    var_grow_9[5].var_bool = &relay_1_on_set;
        
    var_grow_9[6].pid = 0x0F;
    var_grow_9[6].service = 0x09;
    var_grow_9[6].device = 0x0F;
    var_grow_9[6].descr = "Relay 2";
    var_grow_9[6].oldValue = false;
    var_grow_9[6].unity = "B";
    var_grow_9[6].eprom_address = 24688;
    var_grow_9[6].eprom_size = 8;
    var_grow_9[6].var_name = "relay_2_on_set";
    var_grow_9[6].var_bool = &relay_2_on_set;
    
    var_grow_9[7].pid = 0x10;
    var_grow_9[7].service = 0x09;
    var_grow_9[7].device = 0x0F;
    var_grow_9[7].descr = "Relay 3";
    var_grow_9[7].oldValue = false;
    var_grow_9[7].unity = "B";
    var_grow_9[7].eprom_address = 24704;
    var_grow_9[7].eprom_size = 8;
    var_grow_9[7].var_name = "relay_3_on_set";
    var_grow_9[7].var_bool = &relay_3_on_set;
    
    
    var_grow_9[8].pid = 0x11;
    var_grow_9[8].service = 0x09;
    var_grow_9[8].device = 0x0F;
    var_grow_9[8].descr = "Relay 4";
    var_grow_9[8].oldValue = false;
    var_grow_9[8].unity = "B";
    var_grow_9[8].eprom_address = 24736;
    var_grow_9[8].eprom_size = 8;
    var_grow_9[8].var_name = "relay_4_on_set";
    var_grow_9[8].var_bool = &relay_4_on_set;

    var_grow_9[9].pid = 0x12;
    var_grow_9[9].service = 0x09;
    var_grow_9[9].device = 0x0F;
    var_grow_9[9].descr = "Irrigacao";
    var_grow_9[9].oldValue = false;
    var_grow_9[9].unity = "B";
    var_grow_9[9].eprom_address = 24736;
    var_grow_9[9].eprom_size = 8;
    var_grow_9[9].var_name = "irrig_status";
    var_grow_9[9].var_bool = &irrig_status;
    
    

    //===================================
    //===================================
    //===================================
    //      SERVICE A
    //===================================
    //===================================

    var_grow_A[0].pid = 0x01;
    var_grow_A[0].service = 0x0A;                                   
    var_grow_A[0].device = 0x0F; 
    var_grow_A[0].descr = "Ventilador 1 Insuflamento";
    var_grow_A[0].oldValue = 0.00F;
    var_grow_A[0].unity = "%";
    var_grow_A[0].eprom_address = 28672;
    var_grow_A[0].eprom_size = 16;
    var_grow_A[0].var_name = "fan1_inf_pwm_set";
    var_grow_A[0].var_bool = &fan1_inf_pwm_set;

    var_grow_A[1].pid = 0x02;
    var_grow_A[1].service = 0x0A;
    var_grow_A[1].device = 0x0F;
    var_grow_A[1].descr = "Ventilador 2 Insuflamento";
    var_grow_A[1].oldValue = 0.00F;
    var_grow_A[1].unity = "%";
    var_grow_A[1].eprom_address = 28688;
    var_grow_A[1].eprom_size = 16;
    var_grow_A[1].var_name = "fan2_inf_pwm_set";
    var_grow_A[1].var_bool = &fan2_inf_pwm_set;

    var_grow_A[2].pid = 0x06;
    var_grow_A[2].service = 0x0A;
    var_grow_A[2].device = 0x0F;
    var_grow_A[2].descr = "Iluminação";
    var_grow_A[2].oldValue = 0.00F;
    var_grow_A[2].unity = "%";
    var_grow_A[2].eprom_address = 28704;
    var_grow_A[2].eprom_size = 16;
    var_grow_A[2].var_name = "light_pwm_set";
    var_grow_A[2].var_bool = &light_pwm_set;




}
