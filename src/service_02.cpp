/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/



#include "service_02.h"


// ============================================================================
// HANDLER PRINCIPAL
// ============================================================================

void on_service_0x02(String line_in) {
    split_msg_5(line_in);
    uint8_t pid = toHexc(retMsg5[2]);
    
    // Serial.print("Receive Service 2: PID=0x");
    // Serial.print(pid, HEX); Serial.print(" ("); Serial.print(retMsg5[2]); Serial.println(")");

    switch (pid) {
        // === LEITURA DE SENSORES (GET) ===
        case 0x00: case 0x01:  // Temperatura
        case 0x02: case 0x03:  // Umidade
        case 0x04: case 0x05:  // CO2
        case 0x06:             // VPD
        case 0x07:             // Luz
        case 0x08: case 0x09:  // Solo
        break;
        
        // === BROADCAST MANUAL ===
       
        
        default:
            Serial.printf("⚠️ Service 02: PID 0x%02X não implementado\n", pid);
            break;
    }
}

// ============================================================================
// BROADCAST COMPLETO
// ============================================================================

void service2_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback) {
    if (!callback) return;
    
    // Inicializa _s2_lastSent na primeira chamada
    if (!_s2_initialized) {
        for (uint8_t i = 0; i < S2_PIDS_COUNT; i++) _s2_lastSent[i] = -9999.0f;
        _s2_initialized = true;
    }
    
    for (uint8_t pid = 0; pid < S2_PIDS_COUNT; pid++) {
        if (pid > 0x09 && pid < 0xF0) continue;  // Pula reservado
        
        float value = gh.getSensorValue(pid);
        String dataStr = String(value, 2);
        String svcStr = String(0x02, HEX), pidStr = String(pid, HEX);
        svcStr.toUpperCase(); pidStr.toUpperCase();
        
        callback(dest, svcStr, pidStr, dataStr);
        _s2_lastSent[pid] = value;  // Atualiza último enviado
        delay(50);
    }
}

// ============================================================================
// BROADCAST POR DELTA (só envia se mudou além do threshold)
// ============================================================================

uint8_t service2_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback, float threshold) {
    if (!callback) return 0;
    if (!_s2_initialized) service2_broadcastAll(gh, dest, callback);  // Primeira vez: envia tudo
    
    uint8_t sentCount = 0;
    
    for (uint8_t pid = 0; pid < S2_PIDS_COUNT; pid++) {
        if (pid > 0x09 && pid < 0xF0) continue;
        
        float currentValue = gh.getSensorValue(pid);
        float lastSent = _s2_lastSent[pid];
        
        // Envia se mudou além do threshold ou se é primeira leitura
        if (fabsf(currentValue - lastSent) >= threshold || lastSent < -9000.0f) {
            String dataStr = String(currentValue, 2);
            String svcStr = String(0x02, HEX), pidStr = String(pid, HEX);
            svcStr.toUpperCase(); pidStr.toUpperCase();
            
            callback(dest, svcStr, pidStr, dataStr);
            _s2_lastSent[pid] = currentValue;
            sentCount++;
            
            #ifdef DEBUG_SERVICE2
            Serial.printf("  📡 Delta: PID 0x%02X = %.2f (mudou %.2f)\n", 
                         pid, currentValue, fabsf(currentValue - lastSent));
            #endif
        }
    }
    return sentCount;
}

// ============================================================================
// INICIALIZAÇÃO (opcional)
// ============================================================================

void service2_init() {
    Serial.println("🌡️ [Service02] Inicializando (float RAM)...");
    for (uint8_t i = 0; i < S2_PIDS_COUNT; i++) _s2_lastSent[i] = -9999.0f;
    _s2_initialized = true;
    Serial.println("✅ [Service02] Pronto para receber valores via gh.setSensorValue()");
}