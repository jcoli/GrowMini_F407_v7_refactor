/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#include <Arduino.h>

#ifndef __service_09_H__
#define __service_09_H__
#include <Arduino.h>
#include <STM32RTC.h>

#include "eprom.h"
#include "defines.h"
#include "io_defines.h"
//#include "display.h"
#include "structures.h" 
#include "defines_protocol.h"
#include "tools.h" 
#include "program.h"
#include "comm_esp.h" 



void on_service_0x09(String line_in);
void com_0x09_0x00(String line_in);
void com_0x09_0x01(String line_in);
void com_0x09_0x02(String line_in);
void com_0x09_0x03(String line_in);
void com_0x09_0x09(String line_in);
void sendAck(int ackValue);
void sendPong();
void setup_rtc(String msg);

extern unsigned long loopDelay_live;
extern unsigned long loopDelay_ack;

extern uint32_t subSec;
extern byte seconds;
extern byte minutes;
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;

extern bool first_run;

extern bool wifi_connected;
extern bool ha_connected;
extern bool bt_connected;
extern bool pauseSensorSends;

extern STM32RTC& rtc;

extern String retMsg5[5];
extern String retMsg10[10];

#endif