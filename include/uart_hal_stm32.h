#include "Arduino.h"
#include "uart_hal.h"
#include "uart_protocol.h"

#ifndef STM32_UART_SERIAL
#define STM32_UART_SERIAL Serial1
#endif

#ifndef STM32_UART_BAUD
#define STM32_UART_BAUD 115200
#endif

static HardwareSerial* _uart = nullptr;
static bool            _uart_ready = false;
