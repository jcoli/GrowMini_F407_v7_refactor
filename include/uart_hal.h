#ifndef UART_HAL_H
#define UART_HAL_H

#include <stdint.h>

void uart_hal_init(void);
void uart_hal_tx_kick(void);

// NOVO: drena o buffer RX do periferico e alimenta o ring do protocolo.
// Implementacao especifica de plataforma.
void uart_hal_rx_pump(void);

#endif