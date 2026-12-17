/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __COMM_ESP_H__
#define __COMM_ESP_H__

#include <Arduino.h>
#include <STM32RTC.h>

//#include "display.h"
#include "defines.h"
#include "io_defines.h"
#include "defines_protocol.h"
#include "tools.h"
#include "eprom.h"
#include "pitches.h"
#include "sounds.h"
#include "program.h"
#include "receive_data_can.h"
#include "program.h"

#include "service_00.h"
#include "service_01.h"
#include "service_02.h"
#include "service_03.h"
#include "service_04.h"
#include "service_05.h"
#include "service_06.h"
#include "service_07.h"
#include "service_09.h"


void init_wifi();
void init_ble();
void init_mqtt();
void on_ser_comm(String line_in);
void addlistNetworks();
void listNetworks();
void call_list_net();
void send_esp_bt(String dest, String svc, String pid, String value);
void send_esp_bt_msg(String message);
void send_esp_mqtt(String dest, String svc, String pid, String value);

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

extern String Ssid[2][10];
extern String ssid_name;
extern String ssid_pwd;
extern String ha_ip;
extern String ha_user;
extern String ha_pwd;

extern int list_size;
extern int ind_list_size;

extern STM32RTC& rtc;

extern uint32_t subSec;
extern byte seconds;
extern byte minutes;
extern byte hours; 
extern byte weekDay;
extern byte day;
extern byte month;
extern byte year;


extern STM32RTC& rtc;

extern uint32_t subSec;
extern byte seconds;
extern byte minutes;
extern byte hours; 
extern byte weekDay; 
extern byte day;
extern byte month;
extern byte year;

#endif
