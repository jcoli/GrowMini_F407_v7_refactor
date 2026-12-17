#include "uart_protocol.h"
#include "greenhouse_instance.h"
#include "program.h"          

void stm32_command_dispatcher(uint8_t service, uint16_t pid, const char* value_str);
