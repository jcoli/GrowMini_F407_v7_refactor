/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __CAN_CONTROL_H__
#define __CAN_CONTROL_H__

#include <Arduino.h>
#include <SPI.h>
#include "STM32_CAN.h"

#include "defines.h"
#include "io_defines.h"
#include "structures.h"

void can_begin();
void can_read();
void can_write(uint16_t  canTXId, int frame_type, int data_lenght, byte send_data[8]);
void sendValuesFloat(int  destId,  int service,int pid, float sensorValue);
void sendValuesBoolean(int  destId,  int service,int pid, uint8_t sensorValue);


#endif