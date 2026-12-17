/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "service_01.h"

// ============================================================================
// PROTOTYPES (mantém compatibilidade com outros arquivos do projeto)
// ============================================================================


// Handlers internos por PID (agora usam a classe)
static void _setPidValue(uint8_t pid, int value, bool scale = false, float factor = 1.0);
static void _setPidValueFloat(uint8_t pid, String floatStr);


// ============================================================================
// HANDLER PRINCIPAL DO SERVICE 01 (protocolo inalterado)
// ============================================================================

void on_service_0x01(String line_in) {
    split_msg_5(line1); 
    uint8_t pid = toHexc(retMsg5[2]);
    
    // Serial.print("Receive Service 1: PID=0x");
    // Serial.print(pid, HEX);
    // Serial.print(" (");
    // Serial.print(retMsg5[2]);
    // Serial.println(")");

    // ========================================================================
    // MAPA DE PIDs: Roteia cada comando para a classe Greenhouse
    // ========================================================================
    switch (pid) {
        // === LIMITES DE TEMPERATURA E UMIDADE ===
        case 0x00: _setPidValue(0x00, retMsg5[3].toInt()); 
            // Serial.print("Receive Service 1: PID=0x00");
            break;  // temp_int_max_stp
        case 0x01: _setPidValue(0x01, retMsg5[3].toInt()); break;  // temp_int_min_stp
        case 0x02: _setPidValue(0x02, retMsg5[3].toInt()); break;  // hum_int_max_stp
        case 0x03: _setPidValue(0x03, retMsg5[3].toInt()); break;  // hum_int_min_stp
        
        // === LIMITES DE SOLO ===
        case 0x04: _setPidValue(0x04, retMsg5[3].toInt()); break;  // soil_hum_max_stp
        case 0x05: _setPidValue(0x05, retMsg5[3].toInt()); break;  // soil_hum_min_stp
        
        // === ILUMINAÇÃO: HORÁRIOS ===
        case 0x06: _setPidValue(0x06, retMsg5[3].toInt()); break;  // light_hr_on_stp
        case 0x07: _setPidValue(0x07, retMsg5[3].toInt()); break;  // light_min_on_stp
        case 0x08: _setPidValue(0x08, retMsg5[3].toInt()); break;  // light_hr_off_stp
        case 0x09: _setPidValue(0x09, retMsg5[3].toInt()); break;  // light_min_off_stp
        
        // === IRRIGAÇÃO: HORÁRIOS DA BOMBA ===
        case 0x0A: _setPidValue(0x0A, retMsg5[3].toInt()); break;  // pump_hr_irr_on_stp
        case 0x0B: _setPidValue(0x0B, retMsg5[3].toInt()); break;  // pump_min_irr_on_stp
        case 0x0C: _setPidValue(0x0C, retMsg5[3].toInt()); break;  // pump_hr_irr_off_stp
        case 0x0D: _setPidValue(0x0D, retMsg5[3].toInt()); break;  // pump_min_irr_off_stp
        
        // === IRRIGAÇÃO: INTERVALOS E TEMPO ===
        case 0x0E: _setPidValue(0x0E, retMsg5[3].toInt()); break;  // irr_interval_stp
        case 0x0F: _setPidValue(0x0F, retMsg5[3].toInt()); break;  // irr_1_time_stp (*1000)
        
        // === IRRIGAÇÃO: HORÁRIOS ESPECÍFICOS ===
        case 0x10: _setPidValue(0x10, retMsg5[3].toInt()); break;  // irr_1_hr_stp
        case 0x11: _setPidValue(0x11, retMsg5[3].toInt()); break;  // irr_1_min_stp 
        case 0x12: _setPidValue(0x12, retMsg5[3].toInt()); break;  // irr_2_hr_stp
        case 0x13: _setPidValue(0x13, retMsg5[3].toInt()); break;  // irr_2_min_stp 
        
        // === PWM: ILUMINAÇÃO E VENTILAÇÃO ===
        case 0x14: _setPidValue(0x14, retMsg5[3].toInt()); break;  // light_pwm_stp
        case 0x15: _setPidValue(0x15, retMsg5[3].toInt()); break;  // fan1_inf_pwm_stp
        case 0x16: _setPidValue(0x16, retMsg5[3].toInt()); break;  // fan2_inf_pwm_stp
        case 0x17: _setPidValue(0x17, retMsg5[3].toInt()); break;  // fan3_inf_pwm_stp
        case 0x18: _setPidValue(0x18, retMsg5[3].toInt()); break;  // gh.getValue(0x01, 0x18)
        case 0x19: _setPidValue(0x19, retMsg5[3].toInt()); break;  // fan2_inf_pwm_light_stp
        case 0x1A: _setPidValue(0x1A, retMsg5[3].toInt()); break;  // fan3_inf_pwm_light_stp
        
        // === FLAGS ON/OFF ===
        case 0x1B: _setPidValue(0x1B, retMsg5[3].toInt()); break;  // irr_on_stp
        case 0x1C: _setPidValue(0x1C, retMsg5[3].toInt()); break;  // hum_int_on_stp
        
        // === RELAY 1: HORÁRIOS ===
        case 0x1D: _setPidValue(0x1D, retMsg5[3].toInt()); break;  // relay_1_on_hr_stp
        case 0x1E: _setPidValue(0x1E, retMsg5[3].toInt()); break;  // relay_1_on_min_stp
        case 0x1F: _setPidValue(0x1F, retMsg5[3].toInt()); break;  // relay_1_off_hr_stp
        case 0x20: _setPidValue(0x20, retMsg5[3].toInt()); break;  // relay_1_off_min_stp
        
        // === RELAY 2: HORÁRIOS ===
        case 0x21: _setPidValue(0x21, retMsg5[3].toInt()); break;  // relay_2_on_hr_stp
        case 0x22: _setPidValue(0x22, retMsg5[3].toInt()); break;  // relay_2_on_min_stp
        case 0x23: _setPidValue(0x23, retMsg5[3].toInt()); break;  // relay_2_off_hr_stp
        case 0x24: _setPidValue(0x24, retMsg5[3].toInt()); break;  // relay_2_off_min_stp
        
        // === RELAY 3: HORÁRIOS ===
        case 0x25: _setPidValue(0x25, retMsg5[3].toInt()); break;  // relay_3_on_hr_stp
        case 0x26: _setPidValue(0x26, retMsg5[3].toInt()); break;  // relay_3_on_min_stp
        case 0x27: _setPidValue(0x27, retMsg5[3].toInt()); break;  // relay_3_off_hr_stp
        case 0x28: _setPidValue(0x28, retMsg5[3].toInt()); break;  // relay_3_off_min_stp
        
        // === RELAY 4: HORÁRIOS ===
        case 0x29: _setPidValue(0x29, retMsg5[3].toInt()); break;  // relay_4_on_hr_stp
        case 0x2A: _setPidValue(0x2A, retMsg5[3].toInt()); break;  // relay_4_on_min_stp
        case 0x2B: _setPidValue(0x2B, retMsg5[3].toInt()); break;  // relay_4_off_hr_stp
        case 0x2C: _setPidValue(0x2C, retMsg5[3].toInt()); break;  // relay_4_off_min_stp
        
        // === REDIRECIONAMENTO DE RELAYS ===
        case 0x2D: _setPidValue(0x2D, retMsg5[3].toInt()); break;  // relay_1_red_stp
        case 0x2E: _setPidValue(0x2E, retMsg5[3].toInt()); break;  // relay_2_red_stp
        case 0x2F: _setPidValue(0x2F, retMsg5[3].toInt()); break;  // relay_3_red_stp
        case 0x30: _setPidValue(0x30, retMsg5[3].toInt()); break;  // relay_4_red_stp
        
        // === VPD: Valores com conversão float→int (*100) ===
        case 0x31: _setPidValueFloat(0x31, retMsg5[3]); break;  // vpd_int_max_stp 
        case 0x32: _setPidValueFloat(0x32, retMsg5[3]); break;  // vpd_int_min_stp
        
        // === CO2: Valores diretos ===
        case 0x33: _setPidValue(0x33, retMsg5[3].toInt()); break;  // co2_max_stp
        case 0x34: _setPidValue(0x34, retMsg5[3].toInt()); break;  // co2_min_stp

         // === Level Buzzer - habilitação ===
        case 0x35: _setPidValue(0x35, retMsg5[3].toInt()); break;  // Buzzer Enabled
        case 0x36: _setPidValue(0x36, retMsg5[3].toInt()); break;  // Irrig Level Enabled
        case 0x37: _setPidValue(0x37, retMsg5[3].toInt()); break;  // Hum Level Enabled

        case 0x38: _setPidValue(0x38, retMsg5[3].toInt()); break;  // Rega Tempo 2

        case 0x39: _setPidValue(0x39, retMsg5[3].toInt()); break;  // Rega Tempo 3
        case 0x3A: _setPidValue(0x3A, retMsg5[3].toInt()); break;  // Rega 3 (hora)
        case 0x3B: _setPidValue(0x3B, retMsg5[3].toInt()); break;  // Rega 3 (min)

        case 0x3C: _setPidValue(0x3C, retMsg5[3].toInt()); break;  // Rega Tempo 4
        case 0x3D: _setPidValue(0x3C, retMsg5[3].toInt()); break;  // Rega 4 (hora)
        case 0x3E: _setPidValue(0x3E, retMsg5[3].toInt()); break;  // Rega 4 (min)

        case 0x3F: _setPidValue(0x3F, retMsg5[3].toInt()); break;  // Rega Tempo 5
        case 0x40: _setPidValue(0x40, retMsg5[3].toInt()); break;  // Rega 5 (hora)
        case 0x41: _setPidValue(0x41, retMsg5[3].toInt()); break;  // Rega 5 (min)

        case 0x42: _setPidValue(0x42, retMsg5[3].toInt()); break;  // Rega Tempo 6
        case 0x43: _setPidValue(0x43, retMsg5[3].toInt()); break;  // Rega 6 (hora)
        case 0x44: _setPidValue(0x44, retMsg5[3].toInt()); break;  // Rega 6 (min)

        case 0x45: _setPidValue(0x45, retMsg5[3].toInt()); break;  // Rega Tempo 7
        case 0x46: _setPidValue(0x46, retMsg5[3].toInt()); break;  // Rega 7 (hora)
        case 0x47: _setPidValue(0x47, retMsg5[3].toInt()); break;  // Rega 7 (min)

        case 0x48: _setPidValue(0x48, retMsg5[3].toInt()); break;  // Rega Tempo 8
        case 0x49: _setPidValue(0x49, retMsg5[3].toInt()); break;  // Rega 8 (hora)
        case 0x4A: _setPidValue(0x4A, retMsg5[3].toInt()); break;  // Rega 8 (min)

        case 0x4B: _setPidValue(0x4B, retMsg5[3].toInt()); break;  // Rega Tempo 9
        case 0x4C: _setPidValue(0x4C, retMsg5[3].toInt()); break;  // Rega 9 (hora)
        case 0x4D: _setPidValue(0x4D, retMsg5[3].toInt()); break;  // Rega 9 (min)

        case 0x4E: _setPidValue(0x4E, retMsg5[3].toInt()); break;  // Rega Tempo 10
        case 0x4F: _setPidValue(0x4F, retMsg5[3].toInt()); break;  // Rega 10 (hora)
        case 0x50: _setPidValue(0x50, retMsg5[3].toInt()); break;  // Rega 10 (min)

        
        // === COMANDO ESPECIAL: Salvar na Flash ===
        case 0xFF:
            Serial.println("💾 Service 01: Salvando configurações na SPI Flash...");
            if (gh.saveService1()) {
                Serial.println("✓ Save concluído com sucesso!");
                // Atualiza dependências após salvar
                schedule_check();
                // beginFuzzy();  // Descomente se usar fuzzy logic
            } else {
                Serial.println("✗ Falha ao salvar na Flash!");
            }
            break;
      
        // === PID NÃO RECONHECIDO ===
        default:
            Serial.printf("⚠️ Service 01: PID 0x%02X não implementado\n", pid);
            break;
    }
}

// ============================================================================
// HELPERS INTERNOS (encapsulam lógica de conversão e chamada à classe)
// ============================================================================

/**
 * Define valor de um PID com suporte a escala opcional
 * @param pid ID do parâmetro (0x00-0x34)
 * @param value Valor inteiro recebido do protocolo
 * @param scale Se true, aplica fator de escala ao valor
 * @param factor Fator de multiplicação (ex: 1000 para ms, 100 para VPD)
 */
static void _setPidValue(uint8_t pid, int value, bool scale, float factor) {
    if (scale) {
        value = static_cast<int>(value * factor);
    }
    Serial.printf("setPidValue");
    
    // setValue com saveToFlash=false: atualiza RAM, salva apenas no 0xFF
    bool ok = gh.setValueS1(pid, value);

    if (!ok) Serial.printf("ERROR setPidValue");
    
    #ifdef DEBUG_SERVICE1
    Serial.printf("  PID 0x%02X: %s = %d %s\n", 
                 pid, 
                 ok ? "✓ OK" : "✗ Falha", 
                 value,
                 scale ? "(escalado)" : "");
    #endif
}

/**
 * Define valor de PID que recebe float como string (ex: VPD)
 * @param pid ID do parâmetro
 * @param floatStr String com valor decimal (ex: "1.25")
 */
static void _setPidValueFloat(uint8_t pid, String floatStr) {
    // Converte float para int com fator 100 (ex: 1.25 → 125)
    int scaledValue = static_cast<int>(floatStr.toFloat() * 100.0f);
    gh.setValue(0x01,pid, scaledValue);
    
    
    #ifdef DEBUG_SERVICE1
    Serial.printf("  PID 0x%02X (float): %s → %d (x100)\n", 
                 pid, floatStr.c_str(), scaledValue);
    #endif
}

// ============================================================================
// LEGACY WRAPPER (para compatibilidade com chamadas externas)
// ============================================================================

/**
 * Wrapper para código legado que ainda chama save_on_flash_serv1()
 * Redireciona para gh.saveService1() da classe.
 */
void save_on_flash_serv1() {
    Serial.println("💾 [LEGACY] save_on_flash_serv1() → gh.saveService1()");
    gh.saveService1();
}

// ============================================================================
// UTILITÁRIOS DE DEBUG (opcional, pode ser removido em produção)
// ============================================================================

#ifdef DEBUG_SERVICE1
void debugPrintService1Values() {
    Serial.println("\n🔍 [DEBUG] Valores atuais do Service 1:");
    Serial.printf("  temp_max: %d°C | temp_min: %d°C\n", 
                 gh.getValue(0x00), gh.getValue(0x01,0x01));
    Serial.printf("  hum_max: %d%% | hum_min: %d%%\n", 
                 gh.getValue(0x02), gh.getValue(0x01,0x03));
    Serial.printf("  light_pwm: %d | fan1_pwm: %d\n", 
                 gh.getValue(0x14), gh.getValue(0x01,0x15));
    Serial.println();
}
#endif