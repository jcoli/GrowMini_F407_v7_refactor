/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "service_04.h"

// ============================================================================
// HANDLER PRINCIPAL DO SERVICE 0x04
// ============================================================================

void on_service_0x04(String line_in) {
    split_msg_5(line_in);
    uint8_t pid = toHexc(retMsg5[2]);
    bool value = bool(retMsg5[3] == "1");  // "0"→false, "1"→true
    
    // Serial.print("Receive Service 4: PID=0x");
    // Serial.print(pid, HEX);
    // Serial.print(" = ");
    // Serial.println(value ? "ON" : "OFF");

    // === ATUADORES: PIDs 0x00 a 0x0E (SET + GET no mesmo comando) ===
    if (pid >= 0x00 && pid <= 0x0E) {
        // Atualiza RAM e salva na Flash automaticamente (persistência)
        bool ok = gh.setActuatorValue(pid, value, false);  
        // Serial.print("Receive Service 4: ");
        // Serial.printf("  Atuador 0x%02X: %s %s\n", 
        //              pid, gh.getServiceTable(0x04)[pid].descr, 
        //              ok ? "✓ OK" : "✗ Falha");
        
        // Broadcast imediato da mudança (eco para app/HA)
        // String dataStr = String(value ? 1 : 0);
        // String svcStr = String(0x04, HEX);
        // String pidStr = String(pid, HEX);
        

        if (pid == 0x00) fan_1_control();
        if (pid == 0x01) fan_2_control();
        if (pid == 0x02) fan_3_control();
        if (pid == 0x03) light_control();
        if ((pid == 0x05) && (gh.getActuatorValueByName("pump_hum_on"))) level_hum_control();
        if ((pid == 0x06) && (gh.getActuatorValueByName("pump_irr_on"))) irrig_control();
        if (pid == 0x07) digitalWrite(HUM, gh.getActuatorValueByName("hum_1_on"));
        if (pid == 0x08) digitalWrite(DEHUM, gh.getActuatorValueByName("dehum_1_on"));;
        if (pid == 0x09) relay_1_control();
        if (pid == 0x0A) relay_2_control();
        if (pid == 0x0B) relay_3_control();
        if (pid == 0x0C) relay_4_control();

        // svcStr.toUpperCase(); pidStr.toUpperCase();
        // send_esp_bt("0x0F", svcStr, pidStr, dataStr);
        // send_bool_command();
    } 
    // === BROADCAST MANUAL (opcional, para sincronização) === 
    else if (pid == 0xFD) {  // Delta broadcast
        uint8_t sent = service4_broadcastDelta(gh, String("0x0F"), send_esp_bt);
        Serial.printf("  Broadcast delta: %d atuadores enviados\n", sent);
    }
    else if (pid == 0xFE) {  // Broadcast completo 
        service4_broadcastAll(gh, String("0x0F"), send_esp_bt);
        Serial.println("  Broadcast completo de atuadores enviado");
    }
    // === PID não implementado ===
    else {
        Serial.printf("⚠️ Service 04: PID 0x%02X fora do range 0x00-0x0E\n", pid);
    }
}

// ============================================================================
// BROADCAST COMPLETO
// ============================================================================

void service4_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback) {
    if (!callback) return;
    
    for (uint8_t pid = 0; pid < S4_PIDS_COUNT; pid++) {
        bool value = gh.getActuatorValue(pid);
        String dataStr = String(value ? 1 : 0);
        String svcStr = String(0x04, HEX);
        String pidStr = String(pid, HEX);
        svcStr.toUpperCase(); pidStr.toUpperCase();
        
        callback(dest, svcStr, pidStr, dataStr);
        delay(30);
    }
}

// ============================================================================
// BROADCAST POR DELTA (só envia se mudou de estado)
// ============================================================================

uint8_t service4_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback) {
    gh.broadcastService4(dest, callback, true);  // deltaOnly = true
    return S4_PIDS_COUNT;
}

// ============================================================================
// INICIALIZAÇÃO (opcional)
// ============================================================================

void service4_init() {
    Serial.println("🔌 [Service04] Inicializando atuadores...");
    // Valores iniciais serão carregados da Flash por loadService4()
    Serial.println("✅ [Service04] Pronto para gh.setActuatorValue()");
}