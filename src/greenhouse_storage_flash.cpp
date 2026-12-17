#include "greenhouse_storage.h"
#include "stm32f4xx_hal.h"   // ou o driver de EEPROM/Flash que você usa
#include <string.h>

// Backend de persistência em Flash/NVS do STM32.
// A implementação concreta depende do que o projeto já usa:
//   - EEPROM emulada (ex.: EEPROM_Emul, STM32 EEPROM library)
//   - Sector da Flash interna
//   - FRAM/EEPROM externa via I2C/SPI
// Abaixo, um esqueleto com a interface do HAL pronta para plugar o driver real.

class GreenhouseStorageFlash : public GreenhouseStorage {
public:
    bool save(uint16_t pid, const char* value_str) override {
        // Chave = pid; valor = string.
        // Exemplo com EEPROM emulada:
        //   return eeprom_write(EEPROM_BASE + pid * SLOT_SIZE,
        //                       (const uint8_t*)value_str,
        //                       strlen(value_str) + 1);
        return false;  // substituir pela chamada real
    }

    bool load(uint16_t pid, char* out, size_t out_len) override {
        // Exemplo:
        //   return eeprom_read(EEPROM_BASE + pid * SLOT_SIZE,
        //                      (uint8_t*)out, out_len) > 0;
        return false;  // substituir pela chamada real
    }

    bool erase(uint16_t pid) override {
        // Exemplo: eeprom_erase(EEPROM_BASE + pid * SLOT_SIZE);
        return false;
    }
};

// Instância global usada no main.
GreenhouseStorageFlash storage_flash;