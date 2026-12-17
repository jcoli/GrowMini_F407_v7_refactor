/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#include <Arduino.h>

#ifndef __RECEIVE_DATA_CAN_H__
#define __RECEIVE_DATA_CAN_H__

void receive_can(int rxId, int service,  byte rec_data[8]);


#include <SPI.h>
#include "STM32_CAN.h"

#include "defines.h"
#include "io_defines.h"
#include "can_control.h"
// //#include "display.h"
 
#include "structures.h"
#include "service_01.h"
#include "service_02.h"
#include "service_03.h"
#include "service_04.h"
#include "service_05.h"
#include "service_06.h"
#include "service_07.h"

extern byte minutes;
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;

extern bool first_run;

extern int language;

extern bool soil_hum_dig;

extern bool door;
extern bool wifi_connected;
extern bool ha_connected;
extern bool bt_connected;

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


#endif 