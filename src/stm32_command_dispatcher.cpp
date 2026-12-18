#include "stm32_command_dispatcher.h"

// Dispatcher de comandos do STM32.
// Chamado após gh.setValueByServicePID() quando o frame é local.
// Aqui vive toda a lógica que antes estava em on_service_0x04 / on_service_0x05.
void stm32_command_dispatcher(uint8_t service, uint16_t pid,
                              const char* value_str) {
    switch (service) {
    case 0x04: {
        // Service 4: atuadores. PIDs 0x00..0x0E.
        if (pid > 0x0E) return;

        bool value = (value_str[0] == '1');

        // O gh já foi atualizado pelo parser; aqui só disparamos hardware.
        switch (pid) {
            case 0x00: fan_1_control();  break;
            case 0x01: fan_2_control();  break;
            case 0x02: fan_3_control();  break;
            case 0x03: light_control();  break;
            // 0x04 reservado (ver on_service_0x04 original)
            case 0x05:
                if (gh.getActuatorValueByName("pump_hum_on"))
                    level_hum_control();
                break;
            case 0x06:
                if (gh.getActuatorValueByName("pump_irr_on"))
                    irrig_control();
                break;
            case 0x07:
                digitalWrite(HUM,
                    gh.getActuatorValueByName("hum_1_on") ? HIGH : LOW);
                break;
            case 0x08:
                digitalWrite(DEHUM,
                    gh.getActuatorValueByName("dehum_1_on") ? HIGH : LOW);
                break;
            case 0x09: relay_1_control(); break;
            case 0x0A: relay_2_control(); break;
            case 0x0B: relay_3_control(); break;
            case 0x0C: relay_4_control(); break;
            // 0x0D, 0x0E: adicionar conforme o hardware tiver
            default: break;
        }
        break;
    }

    case 0x05: {
        // Service 5: setpoints / configuração.
        // Mudar um setpoint pode exigir reavaliar o controle periódico.
        // Ex.: mudar hum_int_min_stp → chamar hum_control() na próxima volta.
        // O ideal é apenas marcar um flag e deixar o loop do main fazer o resto,
        // evitando bloquear o parser.
        // Exemplo:
        //   if (pid == PID_HUM_INT_MIN) hum_control_needed = true;
        // A lógica concreta depende dos PIDs reais do seu Service 5.
        break;
    }
    case 0x09: {
    if (pid == 0x02 || pid == 0x09) {
        int year, month, day, hour, minute, second;
        if (sscanf(value_str, "%d,%d,%d,%d,%d,%d",
                   &year, &month, &day, &hour, &minute, &second) == 6) {
            // seta o RTC do STM32 (STM32RTC)
            rtc.setTime(hour, minute, second);
            rtc.setDate(day, month, year);
            Serial.printf("[S9] RTC sync: %04d-%02d-%02d %02d:%02d:%02d\n",
                          year, month, day, hour, minute, second);
            }
        }
        break;
    }

    default:
        break;
    }
}