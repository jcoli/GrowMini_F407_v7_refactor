/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __SCHEDULE_H__
#define __SCHEDULE_H__

#include <Arduino.h>

#include "schedule.h"

#include "defines.h"
#include "tools.h"
#include "eprom.h"
#include "io_defines.h"
#include "program.h"
#include "fuzzyControl.h"
#include "greenhouse.h"
#include "greenhouse_instance.h"
#include "sounds.h"

void schedule_run();
void schedule_check(); 
void schedule_run_light_off();
void schedule_run_light_on();

extern byte minutes;
extern byte hours;
extern byte weekDay ;
extern byte day;
extern byte month;
extern byte year;

extern byte lastMinutes;
extern byte lastHours;
extern byte lastWeekDay ;
extern byte lastDay;
extern byte lastMonth;
extern byte lastYear;

extern int irr_interval_last_hour;

extern bool soil_hum_dig;

extern bool door;
extern bool wifi_connected;
extern bool ha_connected;
extern bool bt_connected;

extern float VRef;
extern float intTemp;

extern bool first_run;
extern bool scheduleRun;

extern float avg_vpd_int;
extern float sum_vpd_int;

extern float avg_temp_int;
extern float sum_temp_int;

extern float avg_hum_int;
extern float sum_hum_int;

extern String timeStampSchedule;
extern String flag_set;
extern String flag_schedule;

extern HardwareTimer *tim1;

extern unsigned long loopDelay_pump;
extern unsigned long loopDelay_hum_pump;
extern unsigned long loopDelay_pump;
extern unsigned long loopDelay_irrig;
extern unsigned long loopDelay_hum_pump; 

#endif