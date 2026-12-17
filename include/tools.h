/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef __TOOLS_H__
#define __TOOLS_H__

#include <Arduino.h>
#include "defines.h"
#include "io_defines.h"

void uintToIpString(uint32_t ipInt, char* output, size_t len);
uint32_t ipStringToUint(const char* ipStr);
byte StrToHex(char str[]);
byte toHexc(String s);
void split_msg_2(String msg);
void split_msg_3(String msg); 
void split_msg_4(String msg);
void split_msg_5(String msg);
void split_msg_6(String msg);
void split_msg_7(String msg);
void split_msg_8(String msg);
void split_msg_9(String msg); 
void split_msg_10(String msg);

extern String retMsg2[2];
extern String retMsg3[3];
extern String retMsg4[4];
extern String retMsg5[5];
extern String retMsg6[6];
extern String retMsg7[7];
extern String retMsg8[8];
extern String retMsg9[9];
extern String retMsg10[10];


#endif