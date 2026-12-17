#ifndef GREENHOUSE_INSTANCE_H
#define GREENHOUSE_INSTANCE_H

/**
 * @file greenhouse_instance.h
 * @brief Declaração da instância global Greenhouse
 * 
 * Este header permite que outros módulos acessem a instância
 * única da estufa via 'extern Greenhouse gh'.
 * 
 * @note A definição real está em greenhouse_instance.cpp
 * @author Jeferson Coli - jcoli@tecnocoli.com.br
 * @version 1.0
 * @date 04/2026
 */

// Forward declaration para evitar include circular
class Greenhouse;

/**
 * @brief Instância global única da estufa
 * 
 * Use em outros arquivos:
 * @code
 * #include "greenhouse_instance.h"
 * 
 * void algumModulo() {
 *     int tempMax = gh.getValue(0x01,0x00);
 *     gh.setValue(0x01, 18, true);
 * }
 * @endcode
 */
extern Greenhouse gh;

#endif // GREENHOUSE_INSTANCE_H