/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef SERVICE_04_H
#define SERVICE_04_H

#include <Arduino.h>
#include "greenhouse.h"
#include "greenhouse_instance.h"
#include "tools.h"
#include "defines_protocol.h"
#include "comm_esp.h"
#include "program.h" 


extern String retMsg5[5];


void on_service_0x04(String line_in);

/**
 * @brief Envia todos os atuadores via callback
 */
void service4_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback);

/**
 * @brief Envia apenas atuadores que mudaram de estado (delta)
 */
uint8_t service4_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback);

/**
 * @brief Inicializa Service 4 (opcional)
 */
void service4_init();

// ============================================================================
// MAPEAMENTO DE PIDs (Service 4)
// ============================================================================

namespace Service04 {
    // Ventiladores
    constexpr uint8_t PID_FAN1_INF = 0x00;  ///< Ventilador 1 Insuflamento
    constexpr uint8_t PID_FAN2_INF = 0x01;  ///< Ventilador 2 Insuflamento
    constexpr uint8_t PID_FAN3_INF = 0x02;  ///< Ventilador 3 Insuflamento
    
    // Iluminação
    constexpr uint8_t PID_LIGHT = 0x03;     ///< Luz principal
    
    // Bombas
    constexpr uint8_t PID_PUMP_DEHUM = 0x04;  ///< Bomba Dehumidificador
    constexpr uint8_t PID_PUMP_HUM = 0x05;    ///< Bomba Umidificador
    constexpr uint8_t PID_PUMP_IRR = 0x06;    ///< Bomba Irrigação
    
    // Climatização
    constexpr uint8_t PID_HUMIDIFIER = 0x07;   ///< Umidificador
    constexpr uint8_t PID_DEHUMIDIFIER = 0x08; ///< Desumidificador
    
    // Relés genéricos (0x09-0x0E)
    constexpr uint8_t PID_RELAY_1 = 0x09;
    constexpr uint8_t PID_RELAY_2 = 0x0A;
    constexpr uint8_t PID_RELAY_3 = 0x0B;
    constexpr uint8_t PID_RELAY_4 = 0x0C;
    constexpr uint8_t PID_RELAY_5 = 0x0D;
    constexpr uint8_t PID_RELAY_6 = 0x0E;
}

#endif