#ifndef SERVICE_05_H
#define SERVICE_05_H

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

void on_service_0x05(String line_in);
void service5_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback);
uint8_t service5_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback);
void service5_init();

namespace Service05 {
    constexpr uint8_t PID_FAN1_PWM  = 0x00;
    constexpr uint8_t PID_FAN2_PWM  = 0x01;
    constexpr uint8_t PID_FAN3_PWM  = 0x02;
    constexpr uint8_t PID_LIGHT_PWM = 0x03;
    constexpr uint8_t PID_HUM_PWM   = 0x04;
    constexpr uint8_t PID_SAVE_FLASH = 0xFF;
}
#endif