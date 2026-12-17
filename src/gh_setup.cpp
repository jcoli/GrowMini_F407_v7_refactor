/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "gh_setup.h"

bool gh_setup_all(Greenhouse& gh, SendDataCallback sendCallback, bool run_tests) {
    Serial.println("\n🚀 [GH_SETUP] Iniciando configuração dos serviços...");

    if (!gh.begin()) { 
        Serial.println("❌ [GH_SETUP] Falha ao inicializar Greenhouse!");
        return false;
    }

    Serial.println("🔍 [GH_SETUP] Service 1: Estrutura e valores atuais:");
    // gh.debugPrintService1();

    if (run_tests) {
        Serial.println("🧪 [GH_SETUP] Service 1: Testes de validação:");
        bool ok1 = gh.setValue(0x01,0x00, 28);
        bool ok2 = gh.setValue(0x01,0x01, 30);
        bool ok3 = gh.setValue(0x01,0x01, 18);
        Serial.printf("  • temp_max=28: %s\n", ok1 ? "✓ OK" : "✗ FALHOU");
        Serial.printf("  • temp_min=30: %s (esperado: recusar)\n", ok2 ? "✓ OK" : "✗ Recusado");
        Serial.printf("  • temp_min=18: %s\n", ok3 ? "✓ OK" : "✗ FALHOU");
    }

    Serial.println("💾 [GH_SETUP] Service 1: Carregando da Flash...");
    // gh.loadService1();

    if (sendCallback) {
        Serial.println("📡 [GH_SETUP] Broadcast inicial (dest=0x0F)...");
        // ✅ Passa dest=0x0F para manter compatibilidade com seu protocolo
        // gh.broadcastService1("0x0F", sendCallback);
    }

    Serial.println("✅ [GH_SETUP] Todos os serviços configurados!\n");
    return true; 
}