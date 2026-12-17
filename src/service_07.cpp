/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "service_07.h"


void on_service_0x07(String line_in) {
    split_msg_5(line_in);
    uint8_t pid = toHexc(retMsg5[2]);
    
    // Serial.print("Receive Service 7: PID=0x"); Serial.print(pid, HEX); Serial.println();

    switch (pid) {
        case 0x00: case 0x01: case 0x02: case 0x03: case 0x04:
        case 0x05: case 0x06: case 0x07: case 0x08: case 0x09:
        case 0x0A: case 0x0B: case 0x0C: {
            // Atualiza apenas na RAM
            bool ok = gh.setValueS7(pid, retMsg5[3]);
            String dataStr = String(ok ? 1 : 0);
            String svcStr = String(0x07, HEX), pidStr = String(pid, HEX);
            svcStr.toUpperCase(); pidStr.toUpperCase();
            send_esp_bt(String("0x0F"), svcStr, pidStr, dataStr);
            break;
        }
        case 0xFF: // 💾 BULK SAVE
            Serial.println("💾 [S7] Command 0xFF: Triggering bulk save to Flash...");
            if (gh.saveService7()) {
                Serial.println("✅ Service 7 saved successfully!");
            } else {
                Serial.println("❌ Service 7 save failed!");
            }
            break;
            
        case 0xFD: service7_broadcastAll(gh, String("0x0F"), send_esp_bt); break;
        case 0xFE: gh.broadcastService7ByName(String("0x0F"), send_esp_bt); break;
        
        default: Serial.printf("⚠️ Service 07: PID 0x%02X não implementado\n", pid); break;
    }
}

void service7_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback) {
    if (!callback) return;
    gh.broadcastService7ByName(dest, callback);
}

void service7_init() {
    Serial.println("🌐 [Service07] Inicializando Network Settings...");
    // Valores já carregados via gh.loadService7() no begin()
    Serial.println("✅ [Service07] Pronto. Use 0xFF para salvar na Flash.");
}