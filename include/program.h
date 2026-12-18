/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __PROGRAM_H__
#define __PROGRAM_H__

#include <Arduino.h>

#include "defines.h"
#include "tools.h"
#include "io_defines.h"
#include "output_control.h"
#include "program.h"
#include "comm_esp.h"
#include "uart_protocol.h"

#include "greenhouse.h"
#include "greenhouse_instance.h"

void program_begin();
void vpd_calculate();
void avg_calculate();
void send_bool_command();
void send_float_command();
void hum_control();
void relay_1_control();
void relay_2_control();
void relay_3_control();
void relay_4_control();
void irrig_control();
void alarm_control();
void level_hum_control();
void light_control();
void fan_3_control();
void fan_2_control();
void fan_1_control();


extern byte minutes;
extern byte hours;
extern byte weekDay ;
extern byte day;
extern byte month;
extern byte year;

extern unsigned long loopDelay_pump;
extern unsigned long loopDelay_hum_pump;

extern byte lastMinutes; 
extern byte lastHours;
extern byte lastWeekDay ;
extern byte lastDay;
extern byte lastMonth;
extern byte lastYear;

extern bool door;
extern bool wifi_connected;
extern bool ha_connected;
extern bool bt_connected;

extern float VRef;
extern float intTemp;

extern bool first_run;
extern bool scheduleRun;
extern bool alarm_on;

extern float avg_vpd_int;
extern float sum_vpd_int;

extern float avg_temp_int;
extern float sum_temp_int;

extern float avg_hum_int;
extern float sum_hum_int;

extern HardwareTimer *tim1;



#endif