/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __SEND_TO_ESP_H__
#define __SEND_TO_ESP_H__

#include <Arduino.h>

#include "defines.h"
#include "comm_esp.h"
#include "structures.h"
#include "comm_esp.h"
#include "uart_protocol.h"

#include "greenhouse.h"
#include "greenhouse_instance.h"

void on_connect_bt();
void send_ana_values(); 

extern bool bt_connected;
extern bool wifi_connected;
extern bool ha_connected;
extern bool pauseSensorSends;


extern bool door;
extern bool wifi_connected;
extern bool ha_connected;
extern bool bt_connected;

extern float VRef;
extern float intTemp;

extern String line;
extern String line1;
extern String line2;
extern String retMsg2[2];
extern String retMsg3[3];
extern String retMsg4[4];
extern String retMsg5[5];
extern String retMsg6[6];
extern String retMsg7[7];
extern String retMsg8[8];
extern String retMsg9[9];
extern String retMsg10[10];


#endif