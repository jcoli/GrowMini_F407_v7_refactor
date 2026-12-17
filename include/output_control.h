/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#ifndef __OUTPUT_CONTROL_H__
#define __OUTPUT_CONTROL_H__

#include <Arduino.h>
#include <HardwareTimer.h>
#include "defines.h"
#include "io_defines.h"
#include "greenhouse.h"
#include "greenhouse_instance.h"

void output_begin();
void pump_hum_off();
void pump_irr_off(); 

extern bool zeroChangeDetect;
extern bool lastZeroState;
extern bool run_on;

#define TIMER_INTERVAL_0_3S         300L
#define TIMER_INTERVAL_1S           1000L
#define TIMER_INTERVAL_1_5S         1500L
#define TIMER_INTERRUPT_DEBUG       0
#define TIMERINTERRUPT_LOGLEVEL_    0
#define TIMER_INTERVAL_MS           100
#define HW_TIMER_INTERVAL_MS        50

#endif