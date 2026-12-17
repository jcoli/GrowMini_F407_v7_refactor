#include "greenhouse_storage_flash.h"
#include "eprom.h"

// O "::" é obrigatório: evita ambiguidade entre o método da classe
// e a função homônima de eprom.h.
bool GreenhouseStorageFlash::writeShort(uint32_t addr, int16_t value) {
    return ::writeShort(addr, value);
}

bool GreenhouseStorageFlash::writeByte(uint32_t addr, uint8_t value) {
    return ::writeByte(addr, value);
}

bool GreenhouseStorageFlash::writeString(uint32_t addr, const String& value) {
    return ::writeString(addr, value);
}

bool GreenhouseStorageFlash::eraseSector(uint32_t addr) {
    return ::eraseSector(addr);
}

int16_t GreenhouseStorageFlash::readShort(uint32_t addr) {
    // eprom.h tem read_long() que internamente chama flash.readShort().
    // Mantemos a mesma função para preservar o comportamento atual.
    return static_cast<int16_t>(::read_long(addr));
}

uint8_t GreenhouseStorageFlash::readByte(uint32_t addr) {
    return ::read_Byte(addr);
}

String GreenhouseStorageFlash::readString(uint32_t addr) {
    return ::read_String(addr);
}

GreenhouseStorageFlash storage_flash;