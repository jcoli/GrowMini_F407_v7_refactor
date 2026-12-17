#ifndef GREENHOUSE_STORAGE_FLASH_H
#define GREENHOUSE_STORAGE_FLASH_H

#include "greenhouse_storage.h"

// Backend STM32: delega para as funções do eprom.cpp (SPIFlash).
// Comportamento idêntico ao que já funciona no firmware legado.
class GreenhouseStorageFlash : public GreenhouseStorage {
public:
    bool writeShort(uint32_t addr, int16_t value) override;
    bool writeByte(uint32_t addr, uint8_t value) override;
    bool writeString(uint32_t addr, const String& value) override;
    bool eraseSector(uint32_t addr) override;

    int16_t readShort(uint32_t addr) override;
    uint8_t readByte(uint32_t addr) override;
    String  readString(uint32_t addr) override;
};

extern GreenhouseStorageFlash storage_flash;

#endif // GREENHOUSE_STORAGE_FLASH_H