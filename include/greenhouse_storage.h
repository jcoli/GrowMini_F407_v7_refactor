#ifndef GREENHOUSE_STORAGE_H
#define GREENHOUSE_STORAGE_H

#include <stdint.h>
#include <stddef.h>

// Interface abstrata de persistência.
// STM32: implementação em Flash/NVS (GreenhouseStorageFlash).
// ESP32: implementação no-op (GreenhouseStorageNull) — RAM-Only.
class GreenhouseStorage {
public:
    virtual ~GreenhouseStorage() = default;

    // Persiste um valor identificado por PID.
    // value_str é a representação textual (ex.: "25.5", "1", "0").
    // Retorna true se persistiu; false se não há backend (RAM-Only) ou falhou.
    virtual bool save(uint16_t pid, const char* value_str) = 0;

    // Carrega um valor persistido.
    // Retorna true se encontrou; false se não havia valor (default em RAM).
    virtual bool load(uint16_t pid, char* out, size_t out_len) = 0;

    // Remove um valor persistido (usado em reset de fábrica).
    virtual bool erase(uint16_t pid) = 0;
};

#endif // GREENHOUSE_STORAGE_H