/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/


#ifndef SERVICE_07_H
#define SERVICE_07_H

#include <Arduino.h>
#include "greenhouse.h"
#include "greenhouse_instance.h"
#include "tools.h"
#include "defines_protocol.h"
#include "comm_esp.h"
#include "send_to_esp.h"
#include "program.h"


extern String line1;
extern String retMsg5[5];

void on_service_0x07(String line_in);
void service7_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback);
void service7_init();

namespace Service07 {
    constexpr uint8_t PID_SSID_NAME      = 0x00;
    constexpr uint8_t PID_SSID_PWD       = 0x01;
    constexpr uint8_t PID_IPADDRESS      = 0x02;
    constexpr uint8_t PID_GATEWAY        = 0x03;
    constexpr uint8_t PID_SUBNET         = 0x04;
    constexpr uint8_t PID_HA_IP          = 0x05;
    constexpr uint8_t PID_HA_USER        = 0x06;
    constexpr uint8_t PID_HA_PWD         = 0x07;
    constexpr uint8_t PID_HA_DEVICE_NAME = 0x08;
    constexpr uint8_t PID_OWNER_NAME     = 0x09;
    constexpr uint8_t PID_USER_NAME      = 0x0A;
    constexpr uint8_t PID_USER_PWD       = 0x0B;
    constexpr uint8_t PID_BT_NAME        = 0x0C;
    constexpr uint8_t PID_SAVE_FLASH     = 0xFF; // Trigger bulk save
}
#endif