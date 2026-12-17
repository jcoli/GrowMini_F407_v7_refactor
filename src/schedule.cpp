/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "schedule.h"




void schedule_check(){ 
    Serial.println("===========================");
    Serial.printf("%02d/%02d/%02d ", day, month, year);
    Serial.printf("%02d:%02d\n", hours, minutes);
    Serial.print("Light setup: ");
    Serial.print(gh.getValueS1ByName("light_on_hr_stp"));
    Serial.print(":");
    Serial.print(gh.getValueS1ByName("light_on_min_stp"));
    Serial.print(" , ");
    Serial.print(gh.getValueS1ByName("light_off_hr_stp"));
    Serial.print(":");
    Serial.print(gh.getValueS1ByName("light_off_min_stp"));
        
   if (gh.getValueS1ByName("light_on_hr_stp")<gh.getValueS1ByName("light_off_hr_stp")){
        Serial.println("Schedule Check Light 1");
        
        if((gh.getValueS1ByName("light_on_hr_stp")<=hours) && (gh.getValueS1ByName("light_off_hr_stp")>=hours)){
            //light_on
            if ((gh.getValueS1ByName("light_off_hr_stp")==hours) && (gh.getValueS1ByName("light_off_min_stp")<=minutes)){
                Serial.println("Schedule Check Light off 1");
                schedule_run_light_off();
            }else{
                Serial.println("Schedule Check Light on 1");
                schedule_run_light_on();
            }
        }else if((gh.getValueS1ByName("light_on_hr_stp")<=hours) && (gh.getValueS1ByName("light_off_hr_stp")<=hours)){
            //light_off
            // if (gh.getValue(0x01, 0x09)<=minutes){
                Serial.println("Schedule Check Light off 2");
                schedule_run_light_off();
            // }
        }else if((gh.getValueS1ByName("light_on_hr_stp")>hours) && (gh.getValueS1ByName("light_off_hr_stp")>hours)){
            //light_off
            // if (gh.getValue(0x01, 0x09)<=minutes){
                Serial.println("Schedule Check Light off 3");
                schedule_run_light_off();
            // }
        }
    }
    if (gh.getValueS1ByName("light_on_hr_stp")>gh.getValueS1ByName("light_off_hr_stp")){
        Serial.println("Schedule Check Light 2");
        if((gh.getValueS1ByName("light_off_hr_stp")<=hours) ){
            Serial.println("Schedule Check Light 2a");
        }        
        if((gh.getValueS1ByName("light_on_hr_stp")<=hours)){
            Serial.println("Schedule Check Light 2b");
        }
        if((gh.getValueS1ByName("light_off_hr_stp")<hours) && (gh.getValueS1ByName("light_on_hr_stp")<hours)){
            //light_on
            // if (gh.getValue(0x01, 0x07)<=minutes){
                Serial.println("Schedule Check Light on 2");
                schedule_run_light_on();
            // }
        }else if((gh.getValueS1ByName("light_off_hr_stp")>hours) && (gh.getValueS1ByName("light_on_hr_stp")<hours)){
            //light_off
            // if (gh.getValue(0x01, 0x09)<=minutes){
                Serial.println("Schedule Check Light off 2");
                schedule_run_light_off();
            // }
        }else if((gh.getValueS1ByName("light_off_hr_stp")<hours) && (gh.getValueS1ByName("light_on_hr_stp")>hours)){
            //light_off
            // if (gh.getValue(0x01, 0x09)<=minutes){
                Serial.println("Schedule Check Light off 2a");
                schedule_run_light_off();
            // }
        }
    }

}

void schedule_run_light_on(){
                
        gh.setActuatorValueByName("light_on", true, false);
        gh.setValueS5ByName("light_pwm", gh.getValueS1ByName("light_pwm_stp"));
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=================SCHEDULE================");
        Serial.println ("=============+===LIGHT ON================");
        Serial.println (gh.getValueS1ByName("light_pwm_stp"));
        Serial.println (gh.getValueS5ByName("light_pwm"));
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println (gh.getValueS1ByName("light_pwm_stp"));
        Serial.println (gh.getValueS5ByName("light_pwm"));
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");

        tim1->setCaptureCompare(1, gh.getValueS5ByName("light_pwm"), PERCENT_COMPARE_FORMAT);
        
        // Serial.println("Fan");
       
        Serial.print("Fan 1 PWM Light ON: "); 
        // Serial.println(fan1_inf_pwm);   
        if (gh.getValueS1ByName("fan1_pwm_light_stp")>0){
            gh.setActuatorValueByName("fan1_on", true, false);
            gh.setValueS5ByName("fan1_pwm", gh.getValueS1ByName("fan1_pwm_light_stp"));
            tim1->setCaptureCompare(2, gh.getValueS5ByName("fan1_pwm"), PERCENT_COMPARE_FORMAT);
        }else{
            gh.setActuatorValueByName("fan1_on", false, false);
            gh.setValueS5ByName("fan1_pwm", 0);
            tim1->setCaptureCompare(2, 0, PERCENT_COMPARE_FORMAT);
        }             
        // sendValuesFloat(CANID_OUTPUT, 0x05, 0x01, fan1_inf_pwm);
        
        // fan2_inf_pwm = gh.getValue(0x01,0x19); 
        // Serial.print("Fan 2: ");
        // Serial.println("fan2_inf_pwm");
        if (gh.getValueS1ByName("fan2_pwm_light_stp")>0){
            gh.setActuatorValueByName("fan2_on", true, false);
            gh.setValueS5ByName("fan2_pwm", gh.getValueS1ByName("fan2_pwm_light_stp"));
            tim1->setCaptureCompare(3, gh.getValueS5ByName("fan2_pwm"), PERCENT_COMPARE_FORMAT);
        }else{
            gh.setActuatorValueByName("fan2_on", false, false);
            gh.setValueS5ByName("fan2_pwm", 0);
            tim1->setCaptureCompare(3, 0, PERCENT_COMPARE_FORMAT);
        }
        // hum_1_on = *var_grow_1[27].var_int;
        // digitalWrite(HUM, hum_1_on);    
        // soilHumidityControl();  
        
        relay_1_control();
        relay_2_control();
        relay_3_control(); 
        relay_4_control();
    
}

void schedule_run_light_off(){
       
        gh.setValueS5ByName("light_pwm", gh.getValueS1ByName("light_pwm_stp"));
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("===============SCHEDULE==================");
        Serial.println ("===============LIGHT OFF=================");
        Serial.println (gh.getValueS1ByName("light_pwm_stp"));
        Serial.println (gh.getValueS5ByName("light_pwm"));
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println (gh.getValueS1ByName("light_pwm_stp"));
        Serial.println (gh.getValueS5ByName("light_pwm"));
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        Serial.println ("=========================================");
        
        
        gh.setActuatorValueByName("light_on", false, false);
        gh.setValueS5ByName("light_pwm", 0);
        tim1->setCaptureCompare(1, 0, PERCENT_COMPARE_FORMAT);
        
        if (gh.getValueS1ByName("fan1_pwm_stp")>0){
            gh.setActuatorValueByName("fan1_on", true, false);
            gh.setValueS5ByName("fan1_pwm", gh.getValueS1ByName("fan1_pwm_stp"));
            tim1->setCaptureCompare(2, gh.getValueS5ByName("fan1_pwm"), PERCENT_COMPARE_FORMAT);
            Serial.println ("==================FAN 1=======================");
            Serial.println(gh.getValueS5ByName("fan1_pwm"));
        }else{
            gh.setActuatorValueByName("fan1_on", false, false);
            gh.setValueS5ByName("fan1_pwm", 0);
            tim1->setCaptureCompare(2, 0, PERCENT_COMPARE_FORMAT);
        }   
        
        
        if (gh.getValueS1ByName("fan2_pwm_stp")>0){
            gh.setActuatorValueByName("fan2_on", true, false);
            gh.setValueS5ByName("fan2_pwm", gh.getValueS1ByName("fan2_pwm_stp"));
            tim1->setCaptureCompare(3, gh.getValueS5ByName("fan2_pwm"), PERCENT_COMPARE_FORMAT);
            Serial.println ("==================FAN 2=======================");
            Serial.println(gh.getValueS5ByName("fan2_pwm"));
        }else{
            gh.setActuatorValueByName("fan2_on", false, false);
            gh.setValueS5ByName("fan2_pwm", 0);
            tim1->setCaptureCompare(3, 0, PERCENT_COMPARE_FORMAT);
        }
        // hum_1_on = *var_grow_1[28].var_int;
        // digitalWrite(HUM, hum_1_on);
        relay_1_control();
        relay_2_control();
        relay_3_control();
        relay_4_control();
            

    
}



void schedule_run(){
    
   
    if (lastHours != hours){
        lastHours = hours;
        if (alarm_on)  play_finish_sound();
    }
    if ((lastMinutes != minutes)){
        lastMinutes = minutes;
        
        if ((gh.getValueS1ByName("light_on_hr_stp")==hours) && (gh.getValueS1ByName("light_on_min_stp")==minutes)){
            Serial.println("Light ON 1");
            schedule_run_light_on();
        }
        if ((gh.getValueS1ByName("light_off_hr_stp")==hours) && (gh.getValueS1ByName("light_off_min_stp")==minutes)){
            Serial.println("Light OFF 1");
            schedule_run_light_off();
        }
        
        if ((gh.getValueS1ByName("irr_1_hr_stp")==hours) && (gh.getValueS1ByName("irr_1_min_stp")==minutes)){
            if ((gh.getValueS1ByName("irr_1_hr_stp")!=0) && (gh.getValueS1ByName("irr_1_min_stp")!=0)){
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("IRRIG 1");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                gh.setActuatorValueByName("pump_irr_on", true, false);
                irrig_control();
            }    
        }

        if ((gh.getValueS1ByName("irr_2_hr_stp")==hours) && (gh.getValueS1ByName("irr_2_min_stp")==minutes)){
            if ((gh.getValueS1ByName("irr_2_hr_stp")!=0) && (gh.getValueS1ByName("irr_2_min_stp")!=0)){
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("IRRIG 2");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                gh.setActuatorValueByName("pump_irr_on", true, false);
                irrig_control();
            }    
        }

        if ((gh.getValueS1ByName("irr_3_hr_stp")==hours) && (gh.getValueS1ByName("irr_3_min_stp")==minutes)){
            if ((gh.getValueS1ByName("irr_3_hr_stp")!=0) && (gh.getValueS1ByName("irr_3_min_stp")!=0)){
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("IRRIG 3");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                gh.setActuatorValueByName("pump_irr_on", true, false);
                irrig_control();
            }    
        }

        if ((gh.getValueS1ByName("irr_4_hr_stp")==hours) && (gh.getValueS1ByName("irr_4_min_stp")==minutes)){
            if ((gh.getValueS1ByName("irr_4_hr_stp")!=0) && (gh.getValueS1ByName("irr_4_min_stp")!=0)){
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("IRRIG 4");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                gh.setActuatorValueByName("pump_irr_on", true, false);
                irrig_control();
            }    
        }

        if ((gh.getValueS1ByName("irr_5_hr_stp")==hours) && (gh.getValueS1ByName("irr_5_min_stp")==minutes)){
            if ((gh.getValueS1ByName("irr_5_hr_stp")!=0) && (gh.getValueS1ByName("irr_5_min_stp")!=0)){
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("IRRIG 5");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                gh.setActuatorValueByName("pump_irr_on", true, false);
                irrig_control();
            }    
        }

        if ((gh.getValueS1ByName("irr_6_hr_stp")==hours) && (gh.getValueS1ByName("irr_6_min_stp")==minutes)){
            if ((gh.getValueS1ByName("irr_6_hr_stp")!=0) && (gh.getValueS1ByName("irr_6_min_stp")!=0)){
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("IRRIG 6");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                Serial.println("++++++++++++++++++++++++++++++++++++++++");
                gh.setActuatorValueByName("pump_irr_on", true, false);
                irrig_control();
            }    
        }
        
    }

}