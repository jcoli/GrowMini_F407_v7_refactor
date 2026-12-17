/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __MAIN_H__
#define __MAIN_H__

#include <Arduino.h>
#include "stm32yyxx_ll_adc.h"
#include <SPI.h>
#include <STM32RTC.h>
#include <HardwareTimer.h>
#include <IWatchdog.h>

#include "io_defines.h"
#include "variables.h"  
#include "defines.h"
#include "eprom.h" 
#include "struc_mount.h" 
#include "structures.h"
#include "tools.h"
#include "sounds.h"
#include "pitches.h"
#include "defines_protocol.h"
#include "fuzzyControl.h"
#include "icons.h"
#include "program.h"
#include "can_control.h" 
#include "output_control.h"
#include "input_control.h"
#include "schedule.h"
#include "comm_esp.h"
#include "display.h"
#include "display_rtc.h"
#include "send_to_esp.h"
#include "buttons.h"

#include "greenhouse.h"
#include "gh_setup.h"
#include "greenhouse_instance.h"

#include "gh_setup.h"
#include "uart_protocol.h"
#include "stm32_command_dispatcher.h"
#include "service_02.h"
#include "service_03.h"
#include "service_04.h"
#include "service_05.h"

void serialEvent2();
void serialEventRun(void); 
void configureRTC();
void checkRTCConfig();
void Timer_Handler_LedAl();
void Timer_Handler_Led();

#endif