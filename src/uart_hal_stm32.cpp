#include "uart_hal_stm32.h"

// ============================================================================
// HAL da UART sobre o HardwareSerial do framework Arduino-STM32.
//
// HardwareSerial nao expoe onReceive(), mas o RX ja e interrupt-driven
// internamente (uart_serial.c do core preenche o _rx_buffer via IRQ).
// Basta ler o buffer no poll() do protocolo.
// ============================================================================



void uart_hal_init(void) {
    _uart = &STM32_UART_SERIAL;
    // Se o main.cpp ja chama Serial1.begin(...), NAO chame de novo.
    // _uart->begin(STM32_UART_BAUD);
    _uart_ready = true;
}

// Chamado por uart_protocol_poll() — drena o buffer RX do framework
// e empurra os bytes para o ring buffer do protocolo.
void uart_hal_rx_pump(void) {
    if (!_uart || !_uart_ready) return;
    while (_uart->available() > 0) {
        uart_protocol_rx_byte_isr((uint8_t)_uart->read());
    }
}

void uart_hal_tx_kick(void) {
    if (!_uart || !_uart_ready) return;
    int b;
    while ((b = uart_protocol_tx_next_byte_isr()) >= 0) {
        _uart->write((uint8_t)b);
    }
}