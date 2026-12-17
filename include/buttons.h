/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#ifndef __BUTTONS_H__
#define __BUTTONS_H__

#include <Arduino.h>
#include <Bounce2.h>

//#include "display.h"
//#include "display_rtc.h"
#include "defines.h"
#include "io_defines.h"
#include "tools.h"
#include "program.h" 
 
void buttons_begin();
void checkPosition();
void check_button();
// void change_display();

extern bool ch_page;
extern bool ch_page_ana;
extern int tft_page;
extern int tft_page_ant;
extern int tft_sub_page;
extern int tft_sub_page_ant;


#endif