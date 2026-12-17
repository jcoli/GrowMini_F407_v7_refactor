/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#ifndef SERVICE_01_H
#define SERVICE_01_H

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
#include "greenhouse_instance.h" // Para SendDataCallback e classe Greenhouse

// ============================================================================
// VARIÁVEIS EXTERNAS NECESSÁRIAS (apenas as NÃO encapsuladas na classe)
// ============================================================================
extern byte minutes, hours, weekDay, day, month, year;
extern bool first_run;
extern int language;

// Service 02+ (sensores, atuadores) ainda usam globals durante migração

extern bool wifi_connected, ha_connected, bt_connected;
extern bool fan_dehum_on, fan1_inf_on, fan2_inf_on, fan3_inf_on;
extern bool fan_hum_on, light_on, pump_irr_on, hum_on;
extern bool relay_1_on, relay_2_on, hum_1_on;
extern int fan1_inf_pwm, fan2_inf_pwm, light_pwm, hum_1_pwm;

// Strings de protocolo (mantém para compatibilidade)
extern String line1;
extern String retMsg5[5];


// ============================================================================
// API PÚBLICA DO MÓDULO
// ============================================================================

/**
 * @brief Handler principal do Service 0x01
 * 
 * Processa mensagens recebidas no formato:
 *   "SERVICE:PID:VALUE" (ex: "01:00:28" → temp_max = 28°C)
 * 
 * @param line_in String completa recebida do protocolo
 * 
 * @note Esta função é chamada pelo dispatcher principal de mensagens.
 *       Não deve ser chamada diretamente por outros módulos.
 */
void on_service_0x01(String line_in);

/**
 * @brief Salva todas as configurações do Service 01 na SPI Flash
 * 
 * @note Função legacy para compatibilidade com código antigo.
 *       Internamente redireciona para gh.saveService1().
 * 
 * @deprecated Use gh.saveService1() diretamente em código novo.
 */
void save_on_flash_serv1();

// ============================================================================
// UTILITÁRIOS DE DEBUG (apenas em builds com DEBUG_SERVICE1 definido)
// ============================================================================

#ifdef DEBUG_SERVICE1
/**
 * @brief Imprime valores atuais do Service 1 no Serial (apenas debug)
 * 
 * @note Requer -D DEBUG_SERVICE1 nas flags de compilação.
 *       Não inclua em builds de produção.
 */
void debugPrintService1Values();
#endif

// ============================================================================
// CONSTANTES E MAPEAMENTO DE PIDs (para referência/documentação)
// ============================================================================

/**
 * @brief Mapeamento de PIDs do Service 0x01
 * 
 * @note Estes valores são usados internamente pelo switch em on_service_0x01().
 *       Incluídos aqui apenas para documentação e referência externa.
 */
namespace Service01 {
    // Limites de clima interno
    constexpr uint8_t PID_TEMP_INT_MAX = 0x00;  ///< Temperatura máxima interna (°C)
    constexpr uint8_t PID_TEMP_INT_MIN = 0x01;  ///< Temperatura mínima interna (°C)
    constexpr uint8_t PID_HUM_INT_MAX  = 0x02;  ///< Umidade máxima interna (%)
    constexpr uint8_t PID_HUM_INT_MIN  = 0x03;  ///< Umidade mínima interna (%)
    
    // Limites de solo
    constexpr uint8_t PID_SOIL_HUM_MAX = 0x04;  ///< Umidade máxima do solo (%)
    constexpr uint8_t PID_SOIL_HUM_MIN = 0x05;  ///< Umidade mínima do solo (%)
    
    // Iluminação: horários
    constexpr uint8_t PID_LIGHT_HR_ON   = 0x06;  ///< Hora de ligar luz
    constexpr uint8_t PID_LIGHT_MIN_ON  = 0x07;  ///< Minuto de ligar luz
    constexpr uint8_t PID_LIGHT_HR_OFF  = 0x08;  ///< Hora de desligar luz
    constexpr uint8_t PID_LIGHT_MIN_OFF = 0x09;  ///< Minuto de desligar luz
    
    // Irrigação: horários da bomba principal
    constexpr uint8_t PID_PUMP_HR_ON    = 0x0A;
    constexpr uint8_t PID_PUMP_MIN_ON   = 0x0B;
    constexpr uint8_t PID_PUMP_HR_OFF   = 0x0C;
    constexpr uint8_t PID_PUMP_MIN_OFF  = 0x0D;
    
    // Irrigação: intervalos e tempo
    constexpr uint8_t PID_IRR_INTERVAL  = 0x0E;  ///< Intervalo entre regas (horas)
    constexpr uint8_t PID_IRR_TIME      = 0x0F;  ///< Tempo de rega (ms = valor * 1000)
    
    // Irrigação: horários específicos (1 e 2)
    constexpr uint8_t PID_IRR_1_HR  = 0x10;
    constexpr uint8_t PID_IRR_1_MIN = 0x11;  ///< Valor * 1000 para ms
    constexpr uint8_t PID_IRR_2_HR  = 0x12;
    constexpr uint8_t PID_IRR_2_MIN = 0x13;
    
    // PWM: intensidade de atuadores
    constexpr uint8_t PID_LIGHT_PWM        = 0x14;  ///< Intensidade da luz (0-255)
    constexpr uint8_t PID_FAN1_INF_PWM     = 0x15;  ///< Ventilador 1 insuflamento
    constexpr uint8_t PID_FAN2_INF_PWM     = 0x16;  ///< Ventilador 2 insuflamento
    constexpr uint8_t PID_FAN3_INF_PWM     = 0x17;  ///< Ventilador 3 insuflamento
    constexpr uint8_t PID_FAN1_INF_PWM_LGT = 0x18;  ///< Fan 1 quando luz ligada
    constexpr uint8_t PID_FAN2_INF_PWM_LGT = 0x19;
    constexpr uint8_t PID_FAN3_INF_PWM_LGT = 0x1A;
    
    // Flags ON/OFF
    constexpr uint8_t PID_IRR_ON   = 0x1B;  ///< Irrigação habilitada
    constexpr uint8_t PID_HUM_ON   = 0x1C;  ///< Umidificação habilitada
    
    // Relays 1-4: horários ON/OFF (PIDs 0x1D a 0x2C)
    constexpr uint8_t PID_RELAY1_ON_HR  = 0x1D;
    constexpr uint8_t PID_RELAY1_ON_MIN = 0x1E;
    constexpr uint8_t PID_RELAY1_OFF_HR = 0x1F;
    constexpr uint8_t PID_RELAY1_OFF_MIN= 0x20;
    // ... (relay 2: 0x21-0x24, relay 3: 0x25-0x28, relay 4: 0x29-0x2C)
    
    // Redirecionamento de relays
    constexpr uint8_t PID_RELAY1_RED = 0x2D;
    constexpr uint8_t PID_RELAY2_RED = 0x2E;
    constexpr uint8_t PID_RELAY3_RED = 0x2F;
    constexpr uint8_t PID_RELAY4_RED = 0x30;
    
    // VPD (valores em centésimos: 1.25 → 125)
    constexpr uint8_t PID_VPD_MAX = 0x31;  ///< VPD máximo (valor * 100)
    constexpr uint8_t PID_VPD_MIN = 0x32;  ///< VPD mínimo (valor * 100)
    
    // CO2 (ppm)
    constexpr uint8_t PID_CO2_MAX = 0x33;  ///< CO2 máximo
    constexpr uint8_t PID_CO2_MIN = 0x34;  ///< CO2 mínimo
    
    // Comando especial
    constexpr uint8_t PID_SAVE_FLASH = 0xFF;  ///< Salvar configurações na Flash
}

#endif // SERVICE_01_H