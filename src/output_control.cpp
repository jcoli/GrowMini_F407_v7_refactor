/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/
#include "output_control.h"

HardwareTimer *tim1 = new HardwareTimer(TIM1);

void output_begin(){
    Serial.println("Output Begin ");
    pinMode(RELAY1, OUTPUT);
    pinMode(RELAY2, OUTPUT);
    pinMode(RELAY3, OUTPUT);
    pinMode(RELAY4, OUTPUT);
    // pinMode(RELAY5, OUTPUT);
    // pinMode(RELAY6, OUTPUT);
    // pinMode(FAN01, PWM);
    // pinMode(FAN02, OUTPUT);
    // pinMode(LIGHTS, OUTPUT);
    
    pinMode(PUMP1, OUTPUT); 
    pinMode(PUMP2, OUTPUT);
    pinMode(HUM, OUTPUT);
    pinMode(DEHUM, OUTPUT); 
    pinMode(BT_POWER, OUTPUT);
    pinMode(HT_POWER, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    pinMode(LED_ALARM , OUTPUT);
    
    digitalWrite(RELAY1, LOW); 
    digitalWrite(RELAY2, LOW);
    digitalWrite(RELAY3, LOW);  
    digitalWrite(RELAY4, LOW);
    digitalWrite(PUMP1, LOW);
    digitalWrite(PUMP2, LOW);
    digitalWrite(HUM, LOW);
    digitalWrite(DEHUM, LOW);
    digitalWrite(BT_POWER, HIGH);
    digitalWrite(HT_POWER, HIGH);
    digitalWrite(BUZZER_PIN, LOW);    
    digitalWrite(LED_ALARM, LOW);
    
    tim1->setPWM(1, LIGHTS, 25000, 0);
    tim1->setMode(2, TIMER_OUTPUT_COMPARE_PWM2, FAN01);
    tim1->setPWM(2, FAN01, 25000, 0);
    tim1->setMode(3, TIMER_OUTPUT_COMPARE_PWM2, FAN02);
    tim1->setPWM(3, FAN02, 25000, 0);
    tim1->setMode(4, TIMER_OUTPUT_COMPARE_PWM2, FAN03);
    tim1->setPWM(4, FAN03, 25000, 0);
    tim1->setCaptureCompare(1, 0, PERCENT_COMPARE_FORMAT);
    tim1->setCaptureCompare(2, 0, PERCENT_COMPARE_FORMAT);
    tim1->setCaptureCompare(3, 0, PERCENT_COMPARE_FORMAT); 
    tim1->setCaptureCompare(4, 0, PERCENT_COMPARE_FORMAT);
    Serial.println("Output End ");
    
}
 
void pump_hum_off(){
    Serial.println("hum level off 2");
    digitalWrite(PUMP2, LOW);
    gh.setActuatorValueByName("pump_hum_on", false, false);
}

void pump_irr_off(){
    Serial.println("Pump 1 off 4");
    digitalWrite(PUMP1, LOW);
    gh.setActuatorValueByName("pump_irr_on", false, false);
}

// 
