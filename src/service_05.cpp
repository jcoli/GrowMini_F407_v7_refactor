/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "service_05.h"


void on_service_0x05(String line_in) {
    split_msg_5(line_in);
    uint8_t pid = toHexc(retMsg5[2]);
    
    //  Serial.print("Receive Service 5: PID=0x"); 
    //  Serial.println(pid, HEX); Serial.println();

    switch (pid) {
        case 0x00: case 0x01: case 0x02: case 0x03: case 0x04: {
            int val = retMsg5[3].toInt();
            bool ok = gh.setValueS5(pid, val); // Auto-save on set
            String dataStr = String(val); String svcStr = String(0x05, HEX), pidStr = String(pid, HEX);
            svcStr.toUpperCase(); pidStr.toUpperCase();
            send_esp_bt(String("0x0F"), svcStr, pidStr, dataStr);
            break;
        }
        case 0xFF: // Save Flash
            Serial.println("💾 Service 05: Salvando PWM na Flash...");
            if (gh.saveService5()) Serial.println("✓ Save concluído!"); else Serial.println("✗ Falha!");
            break;
        case 0xFD: // Broadcast Delta
            { uint8_t sent = service5_broadcastDelta(gh, String("0x0F"), send_esp_bt);
              Serial.printf("  Broadcast delta: %d PWMs enviados\n", sent); break; }
        case 0xFE: // Broadcast Completo
            service5_broadcastAll(gh, String("0x0F"), send_esp_bt);
            Serial.println("  Broadcast completo de PWM enviado"); break;
        default: Serial.printf("⚠️ Service 05: PID 0x%02X não implementado\n", pid); break; 
    }
    send_float_command();
}

void service5_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t pid = 0; pid < S5_PIDS_COUNT; pid++) {
        int val = gh.getValueS5(pid); String dataStr = String(val);
        String svcStr = String(0x05, HEX), pidStr = String(pid, HEX);
        svcStr.toUpperCase(); pidStr.toUpperCase();
        callback(dest, svcStr, pidStr, dataStr); delay(100);
    }
}

uint8_t service5_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback) {
    // Service 5 não usa delta interno por padrão (é config), mas pode adicionar se quiser.
    // Por enquanto, faz broadcast completo ou adaptável conforme necessidade.
    service5_broadcastAll(gh, dest, callback);
    return S5_PIDS_COUNT;
}

void service5_init() {
    Serial.println("🌡️ [Service05] Inicializando PWM Settings...");
    // Valores padrão ou carregados da Flash
    Serial.println("✅ [Service05] Pronto.");
}