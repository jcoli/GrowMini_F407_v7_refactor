/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#include "input_control.h"

DHT dht_interno(INT_DHT, DHTTYPE);
DHT dht_externo(EXT_DHT, DHTTYPE);

float my_map(float val, float li, float ls, float lio, float lso);
void test_dht(int idx);

// const uint8_t INP_PINS[NUM_INP] = {LUMI_ANA_DIG, DOOR, SOIL_HUM_DIG};

void input_begin(){
    Serial.println("Input Begin "); 
    dht_interno.begin();
    dht_externo.begin();
    
    pinMode(LV_L_IRR, INPUT_PULLDOWN); 
    pinMode(LV_L_HUM, INPUT_PULLDOWN); 
    pinMode(LV_LL_IRR, INPUT_PULLDOWN);
    pinMode(LV_H_HUM, INPUT_PULLDOWN);
    // attachInterrupt(digitalPinToInterrupt(LV_H_HUM), pump_hum_off, RISING);
    
}

void input_read(){ 
    
    float soil1 = map(analogRead(SOIL_HUM_1), 1450, 4095, 100, 0);
    Serial.println("================================");
    Serial.println("================================");
    Serial.print("Soil 1: ");
    Serial.print(analogRead(SOIL_HUM_1));
    Serial.print(" : ");
    Serial.println(soil1);
    Serial.println("================================");
    Serial.println("================================");
    if (soil1 > 100) soil1 = 100; if (soil1 < 0) soil1 = 0;
    gh.setSensorValueByName("soil_1_hum", soil1);  // PID 0x08 = soil_1_hum
    Serial.println(gh.getSensorValueByName("soil_1_hum"));
    
    soil1 = map(analogRead(SOIL_HUM_2), 1450, 4095, 100, 0);
    Serial.println("================================");
    Serial.println("================================");
    Serial.print("Soil 2: ");
    Serial.print(analogRead(SOIL_HUM_2));
    Serial.print(" : ");
    Serial.println(soil1);
    if (soil1 > 100) soil1 = 100; if (soil1 < 0) soil1 = 0;
    Serial.println("================================");
    Serial.println("================================");
    gh.setSensorValueByName("soil_2_hum", soil1);  // PID 0x08 = soil_1_hum
    Serial.println(gh.getSensorValueByName("soil_2_hum"));
    
    gh.setSensorValueByName("temp_int", dht_interno.readTemperature());  // PID 0x00 = temp_int
    gh.setSensorValueByName("hum_int", dht_interno.readHumidity());      // PID 0x02 = hum_int
    gh.setSensorValueByName("temp_ext", dht_externo.readTemperature());   // PID 0x01 = temp_ext
    gh.setSensorValueByName("hum_ext", dht_externo.readHumidity());

    if ((isnan(dht_externo.readTemperature())) || (isnan(dht_externo.readHumidity()))){
        digitalWrite(HT_POWER, LOW);
        delay(500);
        digitalWrite(HT_POWER, HIGH);
        delay(500);
        dht_interno.begin();
        dht_externo.begin();
        delay(800);    
        gh.setSensorValueByName("temp_ext", dht_externo.readTemperature());   // PID 0x01 = temp_ext
        gh.setSensorValueByName("hum_ext", dht_externo.readHumidity());
        gh.setSensorValueByName("temp_int", dht_interno.readTemperature());  // PID 0x00 = temp_intbool
        gh.setSensorValueByName("hum_int", dht_interno.readHumidity()); 
    }
    if ((isnan(dht_interno.readTemperature())) || (isnan(dht_interno.readHumidity()))){
        digitalWrite(HT_POWER, LOW);
        delay(500);
        digitalWrite(HT_POWER, HIGH);
        delay(500);
        dht_interno.begin();
        dht_externo.begin();
        delay(800);    
        gh.setSensorValueByName("temp_ext", dht_externo.readTemperature());   // PID 0x01 = temp_ext
        gh.setSensorValueByName("hum_ext", dht_externo.readHumidity());
        gh.setSensorValueByName("temp_int", dht_interno.readTemperature());  // PID 0x00 = temp_int
        gh.setSensorValueByName("hum_int", dht_interno.readHumidity()); 
    }
    // Serial.println("===========================");
    // Serial.print("Level Hum L:");
    // Serial.println(digitalRead(LV_L_HUM));
    gh.setStatusValueByName("level_hum_l", bool(digitalRead(LV_L_HUM) ? true : false));
    gh.setStatusValueByName("level_hum_h", bool(digitalRead(LV_H_HUM) ? true : false));
    gh.setStatusValueByName("level_irrig_l", bool(digitalRead(LV_L_IRR) ? true : false));
    gh.setStatusValueByName("level_irrig_ll", bool(digitalRead(LV_LL_IRR) ? true : false));
    
    
    if (gh.getStatusValueByName("level_hum_h")) pump_hum_off();
    // Serial.println(digitalRead(LV_H_HUM));
    avg_calculate();
    vpd_calculate();
    alarm_control();
    level_hum_control();
    hum_control();
    printValues();
    
}

void printValues() {
    Serial.println("printValues()");
    // Serial.println("===========================");
    // Serial.printf("%02d/%02d/%02d ", day, month, year);
    // Serial.printf("%02d:%02d\n", hours, minutes);
    // Serial.print("soil humidity 1: ");
    // Serial.println(gh.getSensorValueByName("soil_1_hum"));
    // Serial.print("soil humidity 2: ");
    // Serial.println(gh.getSensorValueByName("soil_2_hum"));
    // Serial.print("Temp Int: ");
    // Serial.println(gh.getSensorValueByName("temp_int"));
    // Serial.print("Hum Int: ");
    // Serial.print(gh.getSensorValueByName("hum_int"));
    // Serial.print(" : ");
    // Serial.print(gh.getValueS1ByName("temp_int_min_stp"));
    // Serial.print(" : ");
    // Serial.println(gh.getValueS1ByName("hum_int_max_stp"));

    // Serial.print("Temp Ext: ");
    // Serial.println(gh.getSensorValueByName("temp_ext" ));
    // Serial.print("Hum Ext: ");
    // Serial.println(gh.getSensorValueByName("hum_ext"));
    // Serial.print("VPD: ");
    // Serial.print(gh.getSensorValueByName("vpd_int"));
    // Serial.println(" kPa");
    // Serial.print("VPD Medio: ");
    // Serial.print(avg_vpd_int);
    // Serial.println(" kPa");

    // Serial.println("===========================");
    // Serial.println("===========================");
    // Serial.print("Level Irr. L: ");   
    // Serial.print(gh.getStatusValueByName("level_irrig_l"));
    // Serial.print(" : ");
    // Serial.println(digitalRead(LV_L_IRR));
    // Serial.print("Level Irr. LL: ");
    // Serial.print(gh.getStatusValueByName("level_irrig_ll"));
    // Serial.print(" : ");
    // Serial.println(digitalRead(LV_LL_IRR));
    // Serial.print("Level Hum. L: ");
    // Serial.print(gh.getStatusValueByName("level_hum_l"));
    // Serial.print(" : ");
    // Serial.println(digitalRead(LV_L_HUM));
    // Serial.print("Level Hum. h: ");
    // Serial.print(gh.getStatusValueByName("level_hum_h"));
    // Serial.print(" : ");
    // Serial.println(digitalRead(LV_H_HUM));
    // Serial.println("===========================");
    // Serial.println("===========================");

    // Serial.print("Buzzer: ");
    // Serial.println(gh.getValueS1ByName("buzzer_en"));
    // Serial.print("Irrig Level Enabled: "); 
    // Serial.println(gh.getValueS1ByName("lv_irr_en"));
    // Serial.print("lv_hum_en: ");
    // Serial.println(gh.getValueS1ByName("Hum Level Enabled"));
    

    // Serial.println("===========================");
    // Serial.print("Light setup: ");
    // Serial.print(gh.getValueS1ByName("light_on_hr_stp"));
    // Serial.print(":");
    // Serial.print(gh.getValueS1ByName("light_on_min_stp"));
    // Serial.print(" , ");
    // Serial.print(gh.getValueS1ByName("light_off_hr_stp"));
    // Serial.print(":");
    // Serial.print(gh.getValueS1ByName("light_off_min_stp"));
    // Serial.print(" : ");
    // Serial.print(gh.getValueS1ByName("light_pwm_stp"));
    // Serial.print(" : ");
    // Serial.print(gh.getActuatorValueByName("light_on"));
    // Serial.print(" : ");
    // Serial.print(gh.getActuatorValueByName("light_on") ? "true" : "false");
    // Serial.print(" : ");
    // Serial.print(bool(gh.getActuatorValueByName("light_on") ? "true" : "false"));
    // Serial.print(" : ");
    // Serial.println(gh.getValueS5ByName("light_on"));


    // Serial.println("===========================");
    // Serial.print("Irrig setup: ");
    // Serial.print(gh.getValueS1ByName("irr_1_time_stp"));
    // Serial.print("  ----  ");
   
    // Serial.print(gh.getValueS1ByName("irr_1_hr_stp"));
    // Serial.print(":");
    // Serial.print(gh.getValueS1ByName("irr_1_min_stp"));
    // Serial.print(" , ");
    // Serial.print(gh.getValueS1ByName("irr_2_hr_stp"));
    // Serial.print(":");
    // Serial.println(gh.getValueS1ByName("irr_2_min_stp"));
    
    // Serial.print(",  ");
    // Serial.println(gh.getValueS1ByName("lv_irr_en")? "true" : "false");

    // Serial.print("Fan1: ");
    // Serial.println(gh.getActuatorValueByName("fan1_on"));
    // Serial.print("Fan2: ");
    // Serial.println(gh.getActuatorValueByName("fan2_on"));
    // Serial.print("Fan3: ");
    // Serial.println(gh.getActuatorValueByName("fan3_on"));

    // Serial.print("Fan 1 setup: ");
    // Serial.print(gh.getValueS1ByName("fan1_pwm_stp"));
    // Serial.print(" : ");
    // Serial.print(gh.getValueS1ByName("fan1_pwm_light_stp"));
    // Serial.print(" : ");
    // Serial.println(gh.getValueS5ByName("fan1_pwm"));
    
    // Serial.print("Hum: ");
    // Serial.print(gh.getActuatorValueByName("hum_1_on"));
    // Serial.print(" : ");
    // Serial.print(gh.getActuatorValueByName("hum_1_on") ? "true" : "false");
    // Serial.print(" :    ");
    // Serial.println(gh.getValueS1ByName("lv_hum_en")? "true" : "false");    
    // // gh.setActuatorValueByName("dehum_1_on", false, false);
    // Serial.print("DeHum: ");
    // Serial.print(gh.getActuatorValueByName("dehum_1_on"));
    // Serial.print(" : ");
    // Serial.println(gh.getActuatorValueByName("dehum_1_on") ? "true" : "false");

    // Serial.print("Relay 1: ");
    // Serial.print(gh.getActuatorValueByName("relay_1_on"));
    // Serial.print(" : ");
    // Serial.print(gh.getActuatorValueByName("relay_1_on") ? "true" : "false");
    // Serial.print(" : ");
    // Serial.println(bool(gh.getActuatorValueByName("relay_1_on") ? "true" : "false"));

    // Serial.print("Relay 2: ");
    // Serial.print(gh.getActuatorValueByName("relay_2_on"));
    // Serial.print(" : ");
    // Serial.print(gh.getActuatorValueByName("relay_2_on") ? "true" : "false");
    // Serial.print(" : ");
    // Serial.println(bool(gh.getActuatorValueByName("relay_2_on") ? "true" : "false"));

    // Serial.print("Relay 3: ");
    // Serial.print(gh.getActuatorValueByName("relay_3_on"));
    // Serial.print(" : ");
    // Serial.print(gh.getActuatorValueByName("relay_3_on") ? "true" : "false");
    // Serial.print(" : ");
    // Serial.println(bool(gh.getActuatorValueByName("relay_3_on") ? "true" : "false"));

    // Serial.print("Relay 4: ");
    // Serial.print(gh.getActuatorValueByName("relay_4_on"));
    // Serial.print(" : ");
    // Serial.print(gh.getActuatorValueByName("relay_4_on") ? "true" : "false");
    // Serial.print(" : ");
    // Serial.println(bool(gh.getActuatorValueByName("relay_4_on") ? "true" : "false"));
    
    // Serial.print("BlueTooth: ");
    // Serial.println(gh.getStatusValueByName("bt_connected"));
    // Serial.print("WiFi: ");
    // Serial.println(gh.getStatusValueByName("wifi_connected"));
    // Serial.print("Ha Connected: ");
    // Serial.println(gh.getStatusValueByName("ha_connected"));
    // Serial.print("CAN Connected: ");
    // Serial.println(gh.getStatusValueByName("can_connected"));
    
    
    

    // Serial.println(gh.getValue(0x01, 0x18));
    // Serial.print("Fan 2 setup: ");
    // Serial.print(fan2_inf_pwm);
    // Serial.print(" : ");
    // Serial.print(fan2_inf_pwm_stp);
    // Serial.print(" : ");
    // Serial.println(fan2_inf_pwm_light_stp);
    // Serial.print("Irrig. Interval: ");
    // Serial.println(irr_1_time_stp);
    // Serial.print("Irrig. ON/OFF: ");
    // Serial.println(pump_irr_on);
    
}

float my_map(float val, float li, float ls, float lio, float lso){
    float a =  (lso - lio) / (ls - li);
    float b = li-(a*lio);
    float ret_val = (val*a) - b;
    return ret_val;
}

void test_dht(int idx)
{
  // //  READ DATA
  // uint32_t start = micros();
  // int chk = dht[idx].read();
  // uint32_t stop = micros();

  // Serial.print(idx);
  // Serial.print(",\t");

  // switch (chk)
  // {
  //   case DHTLIB_OK:
  //     Serial.print("OK,\t");
  //     break;
  //   case DHTLIB_ERROR_CHECKSUM:
  //     Serial.print("Checksum error,\t");
  //     break;
  //   case DHTLIB_ERROR_TIMEOUT_A:
  //     Serial.print("Time out A error,\t");
  //     break;
  //   case DHTLIB_ERROR_TIMEOUT_B:
  //     Serial.print("Time out B error,\t");
  //     break;
  //   case DHTLIB_ERROR_TIMEOUT_C:
  //     Serial.print("Time out C error,\t");
  //     break;
  //   case DHTLIB_ERROR_TIMEOUT_D:
  //     Serial.print("Time out D error,\t");
  //     break;
  //   case DHTLIB_ERROR_SENSOR_NOT_READY:
  //     Serial.print("Sensor not ready,\t");
  //     break;
  //   case DHTLIB_ERROR_BIT_SHIFT:
  //     Serial.print("Bit shift error,\t");
  //     break;
  //   case DHTLIB_WAITING_FOR_READ:
  //     Serial.print("Waiting for read,\t");
  //     break;
  //   default:
  //     Serial.print("Unknown: ");
  //     Serial.print(chk);
  //     Serial.print(",\t");
  //     break;
  // }

  // //  DISPLAY DATA
  // Serial.print(dht[idx].getHumidity(), 1);
  // Serial.print(",\t");
  // Serial.print(dht[idx].getTemperature(), 1);
  // Serial.print(",\t");
  // uint32_t duration = stop - start;
  // Serial.print(duration);
  // Serial.print(",\t");
  // Serial.println(dht[idx].getType());
  // delay(500);
}

