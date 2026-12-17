#ifndef SERVICE_03_H
#define SERVICE_03_H

#include <Arduino.h>
#include "greenhouse.h"
#include "greenhouse_instance.h"
#include "tools.h"
#include "defines_protocol.h"
#include "comm_esp.h"
#include "send_to_esp.h"


void on_service_0x03(String line_in);
void service3_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback);
uint8_t service3_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback);
void service3_init();

extern String retMsg5[5];
extern bool wifi_connected;
extern bool ha_connected;
extern bool bt_connected;

namespace Service03 {
    constexpr uint8_t PID_LEVEL_IRR_L = 0x00; constexpr uint8_t PID_LEVEL_IRR_LL = 0x01;
    constexpr uint8_t PID_LEVEL_HUM_L = 0x02; constexpr uint8_t PID_LEVEL_HUM_H = 0x03;
    constexpr uint8_t PID_WIFI_CONN = 0x04; constexpr uint8_t PID_BT_CONN = 0x05;
    constexpr uint8_t PID_HA_CONN = 0x06; constexpr uint8_t PID_RESERVED_07 = 0x07;
}
#endif