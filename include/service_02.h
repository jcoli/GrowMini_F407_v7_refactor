/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef SERVICE_02_H
#define SERVICE_02_H

#include <Arduino.h>
#include "greenhouse.h"

#include "eprom.h"
#include "defines.h"
#include "io_defines.h"
//#include "display.h"
#include "structures.h"
#include "defines_protocol.h"
#include "tools.h"  
#include "schedule.h"
#include "fuzzyControl.h"
#include "greenhouse_instance.h" 

extern String retMsg5[5];

// Armazenamento interno para broadcast delta (últimos valores enviados)
static float _s2_lastSent[S2_PIDS_COUNT] = {0};
static bool _s2_initialized = false;


uint8_t service2_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback, float threshold = 0.5f);

void service2_init();
void on_service_0x02(String line_in);
void service2_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback);
uint8_t service2_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback, float threshold);


// ============================================================================
// MAPEAMENTO DE PIDs (Service 2)
// ============================================================================

namespace Service02 {
    // Temperatura (°C, float direto)
    constexpr uint8_t PID_TEMP_INT  = 0x00;
    constexpr uint8_t PID_TEMP_EXT  = 0x01;
    
    // Umidade (% , float direto)
    constexpr uint8_t PID_HUM_INT   = 0x02;
    constexpr uint8_t PID_HUM_EXT   = 0x03;
    
    // CO2 (ppm, float)
    constexpr uint8_t PID_CO2_INT   = 0x04;
    constexpr uint8_t PID_CO2_EXT   = 0x05;
    
    // VPD (kPa, float)
    constexpr uint8_t PID_VPD_INT   = 0x06;
    
    // Luz (lux ou %, float)
    constexpr uint8_t PID_LIGHT_INT = 0x07;
    
    // Solo (% , float)
    constexpr uint8_t PID_SOIL_1    = 0x08;
    constexpr uint8_t PID_SOIL_2    = 0x09;
    constexpr uint8_t PID_SOIL_3    = 0x0A;  // Reservado
    constexpr uint8_t PID_SOIL_4    = 0x0B;  // Reservado
}

#endif