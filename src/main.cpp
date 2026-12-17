/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "main.h"

static int32_t readVref();
static int32_t readTempSensor(int32_t VRef);

HardwareSerial ESP_SERIAL(RX_BT, TX_BT);
STM32RTC& rtc = STM32RTC::getInstance();
HardwareTimer *LedAlTim = new HardwareTimer(TIM9);
HardwareTimer *LedTim = new HardwareTimer(TIM10);

void serialEventRun(void)
{
  // #if defined(HAVE_HWSERIAL2)
    if (serialEvent2 && ESP_SERIAL.available()) {
      serialEvent2();
     
    } 
}


void setup() {
    Serial.begin(115200); //PC
    ESP_SERIAL.begin(115200);
    uart_protocol_set_accept_peer_callback(nullptr);
    uart_protocol_set_foreign_callback(nullptr);
    uart_protocol_set_command_callback(stm32_command_dispatcher);
    uart_protocol_init();
    delay(5000); 

    output_begin();
    // display_begin();
    delay(1000);
    flash_begin();
    delay(200);

    Serial.println("");
    Serial.println("");
    Serial.println("===================================");
    Serial.println("===================================");
    Serial.println("Main ");
    delay(500);


    if (!gh_setup_all(gh, send_esp_bt, false)) {
        Serial.println("⚠️ Setup concluído com warnings. Verifique logs.");
    } 

    gh.setActuatorValueByName("relay_1_on", false, false); 
    gh.setActuatorValueByName("relay_2_on", false, false); 
    gh.setActuatorValueByName("relay_3_on", false, false); 
    gh.setActuatorValueByName("relay_4_on", false, false); 

    Serial.println("Main 1");
    
    analogReadResolution(12);
    Serial.println("Main 1a");
    configureRTC();
    Serial.println("Main 1b");
    STM32RTC& rtc = STM32RTC::getInstance();
    Serial.println("Main 1c");
    rtc.setClockSource(STM32RTC::LSE_CLOCK);
    Serial.println("Main 1d");
    // rtc.begin();
    Serial.println("Main 1e");

    Serial.println("Main 2");

    can_begin();
    delay(200);
    // struc_mount_begin();
    buttons_begin();
    delay(200);

    Serial.println("Main 3");

    input_begin();
    delay(200);
    Serial.println("Main 4");
        
    beginFuzzy();
    delay(200);
    Serial.println("Main 5");

    IWatchdog.begin(50000000);
    loopDelay_watchdog = millis();
    rtc.getDate(&weekDay, &day, &month, &year);
    rtc.getTime(&hours, &minutes, &seconds, &subSec);
    lastMinutes = minutes;
    Serial.println("Main 6");

    checkRTCConfig();
    LedAlTim->setOverflow(5, HERTZ_FORMAT); 
    LedTim->setOverflow(1, HERTZ_FORMAT); 
    LedAlTim->attachInterrupt(Timer_Handler_LedAl);
    LedTim->attachInterrupt(Timer_Handler_Led);
    LedAlTim->refresh(); 
    LedTim->refresh(); 
    LedAlTim->resume(); 
    LedTim->resume(); 

    Serial.println("✅ Sistema pronto! Loop principal iniciando...");

    // gh_setup_all(gh, send_esp_bt, true);
    loopDelay_first = millis();
    first_run = true;
    play_sleep_sound();
  
}


void loop() {
  check_button();
  if ((gh.getStatusValueByName("level_hum_h")) && (gh.getActuatorValueByName("pump_hum_on"))) pump_hum_off();

  if (millis() - loopDelay_watchdog  > TIMER_WATCHDOG){ 
    loopDelay_watchdog  = millis();
    
    IWatchdog.reload(); 
    sendValuesBoolean(CANID_OUTPUT , 0x04, 0x02, 85);
    if (gh.getStatusValue(0x03)) pump_hum_off();
    Serial.println("loopDelay_watchdog");
    
  //  digitalWrite(BT_POWER,!(digitalRead(BT_POWER)));
  }

  // if (millis() - loopDelay_led > TIMER_LED){
  //   loopDelay_led = millis();
  //   digitalWrite(LED_PIN, !digitalRead(LED_PIN));
  // }

  // if (millis() - loopDelay_led_alarm > TIMER_LED_ALARM){
  //   loopDelay_led_alarm = millis();
  //   if (alarm_on) digitalWrite(LED_ALARM, !digitalRead(LED_ALARM));
  // }


  if ((millis() - loopDelay > TIMER_ANALOG) && !first_run){
    Serial.println("loopDelay");
    rtc.getDate(&weekDay, &day, &month, &year);
    rtc.getTime(&hours, &minutes, &seconds, &subSec);
    VRef = readVref();
    intTemp = readTempSensor(VRef);
    delay(200);
    input_read();
    send_ana_values();
    
    // tft_page++;
    // if (tft_page>4) tft_page=1;  
    // change_display();
    
    loopDelay = millis();
    }
          
    if ((millis() - loopDelay_first > TIMER_FIRST) && first_run){
          Serial.println("=================================");
          Serial.println("=================================");
          Serial.println("loopDelay_first");
          Serial.println("=================================");
          Serial.println("=================================");
          rtc.getDate(&weekDay, &day, &month, &year);
          rtc.getTime(&hours, &minutes, &seconds, &subSec);
          loopDelay_first = millis();
          init_ble();
          delay(500);
          init_wifi();
          delay(3500);
          init_mqtt();
          delay(500);
          program_begin();
          delay(500); 
          schedule_check();
          first_run = false;
          play_finish_sound();
           
    }

    

    if ((millis() - loopDelay_schedule > TIMER_SCHEDULE) && (scheduleRun)){
      Serial.println("loopDelay_schedule");
    // if ((millis() - loopDelay_schedule > TIMER_SCHEDULE) ){
          loopDelay_schedule = millis();
          rtc.getDate(&weekDay, &day, &month, &year);
          rtc.getTime(&hours, &minutes, &seconds, &subSec);
          Serial.printf("%02d/%02d/%02d ", day, month, year);
          Serial.printf("%02d:%02d\n", hours, minutes);
          Serial.println(""); 
          Serial.println(lastMinutes);

          schedule_run();
         
          
          alarm_control();
          String msg = String(year) +","+
                 String(month) +","+
                 String(day) +","+ 
                 String(hours)+","+
                 String(minutes)+","+
                 String(seconds);
          send_esp_bt("9", "9","9",msg);

          
      }

  if ((millis() - loopDelay_pump > gh.getValueS1ByName("irr_1_time_stp")*1000) && (gh.getActuatorValueByName("pump_irr_on"))){ 
      gh.setActuatorValueByName("pump_irr_on", false, false);
      digitalWrite(PUMP1, false );
      loopDelay_pump = millis();
      // Serial.println("##########################################");display.print("Temp In:");
        // display.setCursor(53, y);
        // display.print(gh.getSensorValueByName("temp_int"),0);
        // display.setCursor(82, y);
        // display.print("Ex:");
        // display.setCursor(108, y);
        // display.print(gh.getSensorValueByName("temp_ext"),0);

        // y=y+d_y;

        // display.setCursor(0, y);
        // display.print("Hum In:");
        // display.setCursor(53, y);
        // display.print(gh.getSensorValueByName("hum_int"),0);
        // display.setCursor(82, y);
        // display.print("Ex:");
        // display.setCursor(108, y);
        // display.print(gh.getSensorValueByName("hum_ext"),0);

        // y=y+d_y;

      Serial.println("PUMP IRRIG OFF ");
      // Serial.println(irr_1_time_stp);
      // Serial.println("##########################################");
      // Serial.println(irr_1_time_stp);
      send_esp_bt("0x01","4","6", "0");
      play_door_sound();
      
  } 
  
  

  if ((millis() - loopDelay_hum_pump > TIMER_HUM_PUMP) && (gh.getActuatorValueByName("pump_hum_on"))){ 
      gh.setActuatorValueByName("pump_hum_on", false, false); 
      digitalWrite(PUMP2, false );
      loopDelay_hum_pump = millis();
      loopDelay_hum_pump_start = millis();
      Serial.println("##########################################");
      Serial.println("PUMP HUM OFF ");
      Serial.println("##########################################");
      send_esp_bt("0x01","4","5", "0");
      // Serial.println(irr_1_time_stp);
  }    
  
}

void Timer_Handler_LedAl() {
    // Inverte o estado do LED
    if (alarm_on) digitalWrite(LED_ALARM, !digitalRead(LED_ALARM));
    
}

void Timer_Handler_Led() {
    // Inverte o estado do LED
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    
}


// void send_esp_bt(uint8_t dest, String svc, String pid, String data) {
//         Serial.printf(">> TX [dest:%d] SVC:%s PID:%s = %s\n", 
//                       dest, svc.c_str(), pid.c_str(), data.c_str());
//         // Sua lógica BLE/CAN existente aqui...
// }

void serialEvent2(){
  // Serial.print("serial 1: ");
  while(ESP_SERIAL.available()){
    char inChar = (char)ESP_SERIAL.read();
    line1 += inChar;
    // Serial.println(line1);
    if (inChar == '#'){
      string1Complete = true;
      // on_loop();
    }
    if (string1Complete){
      Serial.print("serial 2: ");
      Serial.println(line1);
      on_ser_comm(line1);
      string1Complete = false;
      line1 = "";
    }
  }
}


void configureRTC() {
    // Habilitar clock para PWR
    __HAL_RCC_PWR_CLK_ENABLE();
    HAL_PWR_EnableBkUpAccess();
    
    // Configurar LSE
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSE;
    RCC_OscInitStruct.LSEState = RCC_LSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        // Tratar erro
        return;
    }
    
    // Configurar prescalers diretamente nos registradores RTC
    // Para LSE 32768Hz: PREDIV_A = 127, PREDIV_S = 255
    // Resulta em: 32768 / (127+1) = 256Hz -> 256 / (255+1) = 1Hz
    RTC->PRER = (127 << 16) | 255;
}

void checkRTCConfig() {
    // Ler registradores do RTC diretamente
    uint32_t prer = RTC->PRER;
    uint32_t prediv_a = (prer >> 16) & 0x7F;
    uint32_t prediv_s = prer & 0x7FFF;
    
    // Serial.print("PREDIV_A: ");
    // Serial.println(prediv_a);
    // Serial.print("PREDIV_S: ");
    // Serial.println(prediv_s);
    
    // Calcular frequência resultante
    float freq = 32768.0 / ((prediv_a + 1) * (prediv_s + 1));
    // Serial.print("Frequência do RTC: ");
    // Serial.print(freq);
    // Serial.println(" Hz");
}

static int32_t readVref()
{
#ifdef __LL_ADC_CALC_VREFANALOG_VOLTAGE
#ifdef STM32U5xx
  return (__LL_ADC_CALC_VREFANALOG_VOLTAGE(ADC1, analogRead(AVREF), LL_ADC_RESOLUTION));
#else
  return (__LL_ADC_CALC_VREFANALOG_VOLTAGE(analogRead(AVREF), LL_ADC_RESOLUTION));
#endif
#else
    }
    if (string1Complete){
      Serial.print("serial 2: ");
      Serial.println(line1);
      on_ser_comm(line1);
      string1Complete = false;
      line1 = "";
    }
  }
}


  return (VREFINT * ADC_RANGE / analogRead(AVREF)); // ADC sample to mV
#endif
}

#ifdef ATEMP
static int32_t readTempSensor(int32_t VRef)
{
#ifdef __LL_ADC_CALC_TEMPERATURE
#ifdef STM32U5xx
  return (__LL_ADC_CALC_TEMPERATURE(ADC1, VRef, analogRead(ATEMP), LL_ADC_RESOLUTION));
#else
  return (__LL_ADC_CALC_TEMPERATURE(VRef, analogRead(ATEMP), LL_ADC_RESOLUTION));
#endif
#elif defined(__LL_ADC_CALC_TEMPERATURE_TYP_PARAMS)
  return (__LL_ADC_CALC_TEMPERATURE_TYP_PARAMS(AVG_SLOPE, V25, CALX_TEMP, VRef, analogRead(ATEMP), LL_ADC_RESOLUTION));
#else
  return 0;
#endif
}
#endif

static int32_t readVoltage(int32_t VRef, uint32_t pin)
{
#ifdef STM32U5xx
  return (__LL_ADC_CALC_DATA_TO_VOLTAGE(ADC1, VRef, analogRead(pin), LL_ADC_RESOLUTION));
#else
  return (__LL_ADC_CALC_DATA_TO_VOLTAGE(VRef, analogRead(pin), LL_ADC_RESOLUTION));
#endif
}