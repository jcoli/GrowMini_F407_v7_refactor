/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#include <Arduino.h>

#ifndef __service_06_H__
#define __service_06_H__

void on_service_0x06(String line_in);
void com_serv6_0x00(String command);

#include <Arduino.h>

#include "eprom.h"
#include "defines.h"
#include "io_defines.h"
//#include "display.h"
#include "structures.h"
#include "defines_protocol.h"
#include "tools.h" 

void on_service_0x06(String line_in);
void com_0x06_0x00(String command);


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



extern String line1;

extern String retMsg5[5];


#endif