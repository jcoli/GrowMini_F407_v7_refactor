/**
Version: 2.0 (Refatorado para classe Greenhouse)
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "service_03.h"
 


void on_service_0x03(String line_in) {
    split_msg_5(line_in);
    uint8_t pid = toHexc(retMsg5[2]);
    bool value = (retMsg5[3].toInt() ? 1 : 0);
    
    // Serial.print("Receive Service 3: PID=0x");
    // Serial.print(pid, HEX); Serial.print(" = "); Serial.println(value ? "1" : "0");

    if (pid >= 0x00 && pid <= 0x0E) {
       
        gh.setStatusValue(pid, value ? 1 : 0);  
        // Broadcast imediato da mudança (eco para app/HA)
        String dataStr = String(value ? 1 : 0);
        String svcStr = String(0x03, HEX);
        String pidStr = String(pid, HEX); 
        svcStr.toUpperCase(); pidStr.toUpperCase();
        
        if (pid == 0x05){
            bt_connected = value ? 1 : 0;
            if (bt_connected){
                Serial.println("send on_connect_bt");
                on_connect_bt();
            }    
            
            gh.setStatusValueByName("bt_connected", value ? 1 : 0);
        }
        if (pid == 0x04){ 
            wifi_connected = value ? 1 : 0; 
            gh.setStatusValueByName("wifi_connected", value ? 1 : 0);
        }
        if (pid == 0x06){
            ha_connected = value ? 1 : 0; 
            gh.setStatusValueByName("ha_connected", value ? 1 : 0);
        }
        
        send_esp_bt("0x0F", svcStr, pidStr, dataStr);
    }
    // === BROADCAST MANUAL (opcional, para sincronização) ===
    
    // === PID não implementado ===
    else {
        Serial.printf("⚠️ Service 03: PID 0x%02X fora do range 0x00-0x0E\n", pid);
    }

    
}

void service3_broadcastAll(Greenhouse& gh, String dest, SendDataCallback callback) {
    if (!callback) return;
    for (uint8_t pid = 0; pid < S3_PIDS_COUNT; pid++) {
        bool value = gh.getStatusValue(pid);
        String dataStr = String(value ? 1 : 0);
        String svcStr = String(0x03, HEX), pidStr = String(pid, HEX);
        svcStr.toUpperCase(); pidStr.toUpperCase();
        callback(dest, svcStr, pidStr, dataStr);
        delay(30);
    }
}

uint8_t service3_broadcastDelta(Greenhouse& gh, String dest, SendDataCallback callback) {
    gh.broadcastService3(dest, callback, true);
    return S3_PIDS_COUNT;
}

void service3_init() {
    Serial.println("🔘 [Service03] Inicializando status flags...");
    for (uint8_t i = 0; i < S3_PIDS_COUNT; i++) gh.setStatusValue(i, false);
    Serial.println("✅ [Service03] Pronto para gh.setStatusValue()");
}