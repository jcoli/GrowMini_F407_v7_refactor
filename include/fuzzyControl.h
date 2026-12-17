/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __FUZZYCONTROL_H__
#define __FUZZYCONTROL_H__

#include <Arduino.h>
#include <Fuzzy.h>

#include "defines.h"
#include "tools.h"
#include "structures.h"
#include "io_defines.h" 
#include "output_control.h"

#include "greenhouse.h"
#include "greenhouse_instance.h"

void beginFuzzy();
void beginFuzzyAir();
void beginFuzzySoil();
void soilHumidityControl();
void airHumidityControl();

extern byte minutes;
extern byte hours;
extern byte weekDay ;
extern byte day;
extern byte month;
extern byte year;

extern unsigned long loopDelay_pump;

extern byte lastMinutes;
extern byte lastHours;
extern byte lastWeekDay ;
extern byte lastDay;
extern byte lastMonth;
extern byte lastYear;


extern bool wifi_connected;
extern bool ha_connected;
extern bool bt_connected;

extern float VRef;
extern float intTemp;

extern bool first_run;
extern bool scheduleRun;
extern bool alarm_on;


extern float vpd_int;
extern float avg_vpd_int;
extern float sum_vpd_int;

extern float avg_temp_int;
extern float sum_temp_int;

extern float avg_hum_int;
extern float sum_hum_int;

extern HardwareTimer *tim1;


#endif