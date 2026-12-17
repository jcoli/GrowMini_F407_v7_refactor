/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#ifndef __INPUT_CONTROL_H__
#define __INPUT_CONTROL_H__

#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include "DHT.h"
// #include <DHT_U.h>
#include <Wire.h>

#include "defines.h"
#include "io_defines.h"
#include "program.h"
#include "output_control.h"
#include "greenhouse.h"
#include "greenhouse_instance.h"

void input_begin(); 
void input_read(); 
void printValues();

#define DHTTYPE DHT22
#define DHTTYPE1 DHT22

extern byte minutes;
extern byte hours;
extern byte weekDay ;
extern byte day;
extern byte month;
extern byte year;

extern float avg_vpd_int;
extern float sum_vpd_int;

#endif