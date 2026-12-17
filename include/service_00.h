/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#include <Arduino.h>

#ifndef __service_00_H__
#define __service_00_H__

#include "eprom.h"
#include "defines.h"
#include "io_defines.h"
//#include "display.h"
#include "structures.h"
#include "defines_protocol.h"
#include "tools.h" 

void on_service_0x00(String line_in);

void com_0x00_0x00(String command);
void com_0x00_0x01(String command);
void com_0x00_0x02(String command); 
void com_0x00_0x03(String command);
void com_0x00_0x04(String command);
void com_0x00_0x05(String command);
void com_0x00_0x06(String command);
void com_0x00_0x07(String command);
void com_0x00_0x08(String command);
void com_0x00_0x09(String command);
void com_0x00_0x0A(String command);
void com_0x00_0x0B(String command);
void com_0x00_0x0C(String command);
void com_0x00_0x0D(String command);
void com_0x00_0x0E(String command);
void com_0x00_0x0F(String command);
void com_0x00_0x10(String command);
void com_0x00_0x11(String command);
void com_0x00_0x12(String command);
void com_0x00_0x13(String command);
void com_0x00_0x14(String command);
void com_0x00_0x15(String command);
void com_0x00_0x16(String command);
void com_0x00_0x17(String command);
void com_0x00_0x18(String command);
void com_0x00_0x19(String command);
void com_0x00_0x1A(String command);
void com_0x00_0x1B(String command);
void com_0x00_0x1C(String command);
void com_0x00_0x1D(String command);
void com_0x00_0x1E(String command);
void com_0x00_0x1F(String command);
void com_0x00_0x20(String command);
void com_0x00_0x21(String command);
void com_0x00_0x22(String command);
void com_0x00_0x23(String command);
void com_0x00_0x24(String command);


extern bool first_run;

extern int language;

extern byte minutes;
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;

extern bool first_run;

extern int language;





//Service 03

extern bool wifi_connected;
extern bool ha_connected;
extern bool bt_connected;

//Service 04
extern bool fan_dehum_on;
extern bool fan1_inf_on;
extern bool fan2_inf_on;
extern bool fan3_inf_on;

extern bool fan_hum_on;
extern bool light_on;
extern bool pump_irr_on;
extern bool hum_on;

extern bool relay_1_on;
extern bool relay_2_on;
extern bool hum_1_on;

//Service 05
extern int fan1_inf_pwm;
extern int fan2_inf_pwm;
extern int light_pwm;
extern int hum_1_pwm;

extern String line1;
extern String retMsg5[5];

#endif