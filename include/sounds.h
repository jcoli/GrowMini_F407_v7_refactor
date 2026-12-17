/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __SOUNDS_H__
#define __SOUNDS_H__
 
#include <Arduino.h>

#include "io_defines.h"
#include "defines.h"
#include "pitches.h"
#include "greenhouse.h"
#include "greenhouse_instance.h"


void play_sleep_sound();
void play_start_sound();
void play_door_sound();
void play_finish_sound();
void play_star_wars_sound(); 


#endif