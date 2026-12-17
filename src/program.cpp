/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "program.h"

void program_begin(){
   
    uint16_t addr;
    uint8_t data = 0;
    uint32_t data_int = 0;
    
    send_bool_command();
    send_float_command();
    scheduleRun = true;  
    
}

void hum_control(){
    gh.setActuatorValueByName("hum_1_on", false, false);
    gh.setActuatorValueByName("dehum_1_on", false, false);
    if (gh.getValueS1ByName("hum_int_min_stp")>gh.getSensorValueByName("hum_int")){
        gh.setActuatorValueByName("hum_1_on", true, false);
        send_esp_bt("1","4","5", "1");
    }
    if (gh.getValueS1ByName("hum_int_min_stp")<=gh.getSensorValueByName("hum_int")){
        gh.setActuatorValueByName("hum_1_on", false, false); 
        send_esp_bt("1","4","5", "0");
    }
    if (!gh.getStatusValueByName("level_hum_l")){
        gh.setActuatorValueByName("hum_1_on", false, false); 
        send_esp_bt("1","4","5", "0");
    }
    Serial.print("PUMP HUM ON: ");
    digitalWrite(HUM, gh.getActuatorValueByName("hum_1_on"));  
}

void irrig_control(){
    Serial.println("irrig control");
    
    if ((gh.getStatusValueByName("level_irrig_ll")) || (!gh.getValueS1ByName("lv_irr_en"))){
        digitalWrite(PUMP1, gh.getActuatorValueByName("pump_irr_on")); 
        Serial.println("PUMP IRRIG ON");
        loopDelay_pump = millis();
        send_esp_bt("1","4","6", "1");
        
    }else{
        gh.setActuatorValueByName("pump_irr_on", false, false); 
        Serial.print("PUMP IRRIG OFF: ");
        digitalWrite(PUMP1, false); 
        send_esp_bt("1","4","6", "0");
    }
    
}

void level_hum_control(){

    if (gh.getValueS1ByName("lv_hum_en")){
        if (!gh.getStatusValueByName("level_hum_l") ){
            gh.setActuatorValueByName("hum_1_on", true, false); 
        }
        if (gh.getStatusValueByName("level_hum_h")){
            gh.setActuatorValueByName("hum_1_on", false, false);  
        }else{
            gh.setActuatorValueByName("hum_1_on", true, false); 
        }
        if ( (!gh.getStatusValueByName("level_hum_l"))){
            gh.setActuatorValueByName("pump_hum_on", true, false); 
            digitalWrite(PUMP2, gh.getActuatorValueByName("pump_hum_on"));    
            loopDelay_hum_pump = millis();
        }else{
            gh.setActuatorValueByName("pump_hum_on", false, false); 
            digitalWrite(PUMP2, gh.getActuatorValueByName("pump_hum_on"));  
        }
    }
}



void alarm_control(){
    if ((!gh.getStatusValueByName("level_irrig_l")) || (!gh.getStatusValueByName("level_irrig_ll")) || (!gh.getStatusValueByName("level_hum_l")) ){
        alarm_on = true;
        // Serial.println("alarm control on");
    }else{
        alarm_on = false;
        // Serial.println("alarm control off");
    }
    digitalWrite(LED_ALARM,alarm_on);    
}

void relay_1_control(){
    Serial.println("Relay Control 1");
   
    if (gh.getValueS1ByName("relay_1_red_stp") == 1){
        Serial.println("Relay Control 1 - 1 LIGHT");
        if ((gh.getValueS5ByName("light_pwm")>0) && (gh.getActuatorValueByName("light_on"))){
            gh.setActuatorValueByName("relay_1_on", true, false); 
        }else{
            gh.setActuatorValueByName("relay_1_on", false, false); 
        }
    }else if (gh.getValueS1ByName("relay_1_red_stp") == 2){
        Serial.println("Relay Control 1 2 FAN");
        if ((gh.getValueS5ByName("fan1_pwm")>0) && (gh.getActuatorValueByName("fan1_on"))){
            gh.setActuatorValueByName("relay_1_on", true, false); 
        }else{
            gh.setActuatorValueByName("relay_1_on", false, false); 
        }
    }else if (gh.getValueS1ByName("relay_1_red_stp") == 3){
        Serial.println("Relay Control 1 3 HUM");
        if  (gh.getActuatorValueByName("hum_1_on")){
            gh.setActuatorValueByName("relay_1_on", true, false);
        }else{
            gh.setActuatorValueByName("relay_1_on", false, false);
        }
    }else if (gh.getValueS1ByName("relay_1_red_stp") == 4){
        Serial.println("Relay Control 1 4 DEhUM");
        if  (gh.getActuatorValueByName("dehum_1_on")){
            gh.setActuatorValueByName("relay_1_on", true, false);
        }else{
            gh.setActuatorValueByName("relay_1_on", false, false);
        } 
    }
    digitalWrite(RELAY1, gh.getActuatorValueByName("relay_1_on"));
}

void relay_2_control(){
    
      if (gh.getValueS1ByName("relay_2_red_stp") == 1){
        Serial.println("Relay Control 2 - 1 LIGHT");
        if ((gh.getValueS5ByName("light_pwm")>0) && (gh.getActuatorValueByName("light_on"))){
            gh.setActuatorValueByName("relay_2_on", true, false); 
        }else{
            gh.setActuatorValueByName("relay_2_on", false, false); 
        }
    }else if (gh.getValueS1ByName("relay_2_red_stp") == 2){
        Serial.println("Relay Control 2 2 FAN");
        if ((gh.getValueS5ByName("fan1_pwm")>0) && (gh.getActuatorValueByName("fan1_on"))){
            gh.setActuatorValueByName("relay_2_on", true, false); 
        }else{
            gh.setActuatorValueByName("relay_2_on", false, false); 
        }
    }else if (gh.getValueS1ByName("relay_2_red_stp") == 3){
        Serial.println("Relay Control 2 3 HUM");
        if  (gh.getActuatorValueByName("hum_1_on")){
            gh.setActuatorValueByName("relay_2_on", true, false);
        }else{
            gh.setActuatorValueByName("relay_2_on", false, false);
        }
    }else if (gh.getValueS1ByName("relay_2_red_stp") == 4){
        Serial.println("Relay Control 2 4 DEhUM");
        if  (gh.getActuatorValueByName("dehum_1_on")){
            gh.setActuatorValueByName("relay_2_on", true, false);
        }else{
            gh.setActuatorValueByName("relay_2_on", false, false);
        }
    }
    digitalWrite(RELAY2, gh.getActuatorValueByName("relay_2_on"));
}

void relay_3_control(){
    
      if (gh.getValueS1ByName("relay_3_red_stp") == 1){
        Serial.println("Relay Control 3 - 1 LIGHT");
        if ((gh.getValueS5ByName("light_pwm")>0) && (gh.getActuatorValueByName("light_on"))){
            gh.setActuatorValueByName("relay_3_on", true, false); 
        }else{
            gh.setActuatorValueByName("relay_3_on", false, false); 
        }
    }else if (gh.getValueS1ByName("relay_3_red_stp") == 2){
        Serial.println("Relay Control 3 2 FAN");
        if ((gh.getValueS5ByName("fan1_pwm")>0) && (gh.getActuatorValueByName("fan1_on"))){
            gh.setActuatorValueByName("relay_3_on", true, false); 
        }else{
            gh.setActuatorValueByName("relay_3_on", false, false); 
        }
    }else if (gh.getValueS1ByName("relay_3_red_stp") == 3){
        Serial.println("Relay Control 1 3 HUM");
        if  (gh.getActuatorValueByName("hum_1_on")){
            gh.setActuatorValueByName("relay_3_on", true, false);
        }else{
            gh.setActuatorValueByName("relay_3_on", false, false);
        }
    }else if (gh.getValueS1ByName("relay_3_red_stp") == 4){
        Serial.println("Relay Control 3 4 DEhUM");
        if  (gh.getActuatorValueByName("dehum_1_on")){
            gh.setActuatorValueByName("relay_3_on", true, false);
        }else{
            gh.setActuatorValueByName("relay_3_on", false, false);
        } 
    }
    digitalWrite(RELAY3, gh.getActuatorValueByName("relay_3_on"));
    
}

void relay_4_control(){
    
    if (gh.getValueS1ByName("relay_4_red_stp") == 1){
        Serial.println("Relay Control 4 - 1 LIGHT");
        if ((gh.getValueS5ByName("light_pwm")>0) && (gh.getActuatorValueByName("light_on"))){
            gh.setActuatorValueByName("relay_4_on", true, false); 
        }else{
            gh.setActuatorValueByName("relay_4_on", false, false); 
        }
    }else if (gh.getValueS1ByName("relay_4_red_stp") == 2){
        Serial.println("Relay Control 4 2 FAN");
        if ((gh.getValueS5ByName("fan1_pwm")>0) && (gh.getActuatorValueByName("fan1_on"))){
            gh.setActuatorValueByName("relay_4_on", true, false); 
        }else{
            gh.setActuatorValueByName("relay_4_on", false, false); 
        }
    }else if (gh.getValueS1ByName("relay_4_red_stp") == 3){
        Serial.println("Relay Control 4 3 HUM");
        if  (gh.getActuatorValueByName("hum_1_on")){
            gh.setActuatorValueByName("relay_4_on", true, false);
        }else{
            gh.setActuatorValueByName("relay_4_on", false, false);
        }
    }else if (gh.getValueS1ByName("relay_4_red_stp") == 4){
        Serial.println("Relay Control 4 4 DEhUM");
        if  (gh.getActuatorValueByName("dehum_1_on")){
            gh.setActuatorValueByName("relay_4_on", true, false);
        }else{
            gh.setActuatorValueByName("relay_4_on", false, false);
        } 
    }
    digitalWrite(RELAY4, gh.getActuatorValueByName("relay_4_on"));
    
}

void fan_1_control(){
    if (gh.getActuatorValueByName("fan1_on")){
        tim1->setCaptureCompare(2, gh.getValueS5ByName("fan1_pwm"), PERCENT_COMPARE_FORMAT);
    }else{
        tim1->setCaptureCompare(2, 0, PERCENT_COMPARE_FORMAT); 
    }
}

void fan_2_control(){
   if(gh.getActuatorValueByName("fan2_on")) {
        tim1->setCaptureCompare(3, gh.getValueS5ByName("fan2_pwm"), PERCENT_COMPARE_FORMAT);
    }else{
        tim1->setCaptureCompare(3, 0, PERCENT_COMPARE_FORMAT);
    }
}

void fan_3_control(){
   if(gh.getActuatorValueByName("fan3_on")) {
        tim1->setCaptureCompare(4, gh.getValueS5ByName("fan3_pwm"), PERCENT_COMPARE_FORMAT);
    }else{
        tim1->setCaptureCompare(4, 0, PERCENT_COMPARE_FORMAT);
    }
}

void light_control(){
   if (gh.getActuatorValueByName("light_on")){
        tim1->setCaptureCompare(1, gh.getValueS5ByName("light_pwm"), PERCENT_COMPARE_FORMAT);
    }else{
        tim1->setCaptureCompare(1, 0, PERCENT_COMPARE_FORMAT);
    }
}



void send_bool_command(){
    
}

void send_float_command(){
    if (gh.getActuatorValueByName("light_on")) tim1->setCaptureCompare(1, gh.getValueS5ByName("light_pwm"), PERCENT_COMPARE_FORMAT);
    if (gh.getActuatorValueByName("fan1_on")) tim1->setCaptureCompare(2, gh.getValueS5ByName("fan1_pwm"), PERCENT_COMPARE_FORMAT);
    if (gh.getActuatorValueByName("fan2_on")) tim1->setCaptureCompare(3, gh.getValueS5ByName("fan2_pwm"), PERCENT_COMPARE_FORMAT);
    if (gh.getActuatorValueByName("fan3_on")) tim1->setCaptureCompare(4, gh.getValueS5ByName("fan3_pwm"), PERCENT_COMPARE_FORMAT);
}

void avg_calculate(){
     if ((gh.getSensorValueByName("hum_int")>0) && (gh.getSensorValueByName("temp_int"))){
        if (sum_hum_int == 0){
            sum_hum_int = gh.getSensorValueByName("hum_int") * 100;
        }
        if (sum_temp_int==0){
            sum_temp_int = gh.getSensorValueByName("temp_int") *100; 
        }
        if (sum_vpd_int==0){
           sum_vpd_int = gh.getSensorValueByName("vpd_int") * 100;
        }
        if (sum_hum_int>0){
            avg_hum_int = sum_hum_int/100;
        }
        if (sum_temp_int>0){
            avg_temp_int = sum_temp_int/100;
        }
        if (sum_vpd_int>0){
            avg_vpd_int = sum_vpd_int/100;
        }
    }
} 

void vpd_calculate(){ 
    if ((gh.getSensorValueByName("temp_int")>0) && (gh.getSensorValueByName("hum_int")>0)){
        float es = 0.6108 * exp((17.27 * gh.getSensorValueByName("temp_int")) / (gh.getSensorValueByName("temp_int") + 237.3));
        float ea = es * (gh.getSensorValueByName("temp_int") / 100.0);
        gh.setSensorValueByName("vpd_int", es - ea);
        if ((sum_hum_int>0) && (sum_temp_int>0) && (sum_vpd_int>0)){
            sum_hum_int = sum_hum_int - avg_hum_int + gh.getSensorValueByName("temp_int");
            sum_temp_int = sum_temp_int - avg_temp_int + gh.getSensorValueByName("temp_int");
            sum_vpd_int = sum_vpd_int - avg_vpd_int + gh.getSensorValueByName("vpd_int");
        }    
        if ((avg_hum_int>0) && (avg_temp_int>0) && (avg_vpd_int>0)){
            avg_hum_int = sum_hum_int/100;
            avg_temp_int = sum_temp_int/100;
            avg_vpd_int = sum_vpd_int/100;
            gh.setSensorValueByName("vpd_int", avg_vpd_int);
        }  
    }
    

}



 