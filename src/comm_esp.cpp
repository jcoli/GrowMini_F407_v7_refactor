/**
Version: 1a
Tecnocoli - 04/2026
jcoli - Jeferson Coli - jcoli@tecnocoli.com.br
STM32F407VET6 - Grown
**/

#include "comm_esp.h"

void init_wifi(){
    String LOCAL_SSID="";
    String LOCAL_PASS="";  
    String USERNAME_BROKER="";
    String PASSWORD_BROKER="";
    String IP_BROKER="";
    Serial.println("on_wifi_init 1");
    
    LOCAL_SSID = gh.getValueS7ByName("ssid_name");
        
    LOCAL_PASS =  gh.getValueS7ByName("ssid_pwd");
    
    if ((LOCAL_PASS == NULL) ||(LOCAL_SSID == NULL) || (LOCAL_PASS == "FF") ||(LOCAL_SSID == "FF") ||(LOCAL_SSID == "0") || (LOCAL_PASS == "0" )){
       Serial.println("sem dados de wifi");
    }else{
      
      uart_send_local(7, 0, LOCAL_SSID.c_str());
      uart_send_local(7, 1, LOCAL_PASS.c_str());
      uart_send_local(6, 0, "1");
    }  
    Serial.println("on_wifi_init 1a");
}

void init_ble(){
  String BT_NAME="";
  // Serial.println("on_wifi_init 1");

  BT_NAME = gh.getValueS7ByName("bt_name");

  if (BT_NAME == NULL){
    Serial.println("sem dados de bluetooth");
  }else{
    String send_value="1";
    uart_send_local(7,12,BT_NAME.c_str());
    uart_send_local(6,1,send_value.c_str());
    delay(50);
  }

}

void init_mqtt(){
  String ip_broker ="";
  String username_broker="";
  String password_broker="";
  String name_device = "";
  ip_broker = gh.getValueS7ByName("ha_ip");
  extern String retMsg10[10];

 

  username_broker = gh.getValueS7ByName("ha_user");

  password_broker = gh.getValueS7ByName("ha_pwd");

  name_device = gh.getValueS7ByName("ha_device_name");
  String send_value="1";
  uart_send_local(7,5,ip_broker.c_str());
  // delay(50);
  uart_send_local(7,6,username_broker.c_str());
  // delay(50);
  uart_send_local(7,7,password_broker.c_str());
  // delay(50);
  uart_send_local(7,8,name_device.c_str());
  // delay(150);
  uart_send_local(6,2,send_value.c_str());
  // delay(50);

}


void call_list_net(){
    // Serial.println("on_call_list");
    String send_value="1";
    uart_send_local(0,0,send_value.c_str());
} 




void addlistNetworks() {
    // Serial.println("wifi - case 0: "+retMsg5[3]+" - "+ list_size+" - "+ ind_list_size);
    if (ind_list_size <= list_size){
      Ssid[0][ind_list_size] = retMsg5[2];
      Ssid[1][ind_list_size] = retMsg5[3];
      ind_list_size++;
    }
        // Serial.println("SSID: "+Ssid[0][ind_list_size-1]+" RSSI: "+Ssid[1][ind_list_size-1]); 
        // Serial.print(ind_list_size);
        // Serial.print("::::");
        // Serial.println(list_size);
    // }
}  

void listNetworks(){    
      delay(500);
      for (int i = 0; i<list_size; i++ ){
          // Serial.println("SSID: "+Ssid[0][i]+" RSSI: "+Ssid[1][i]);
          // HC05_SERIAL.println("SSID: "+Ssid[0][i]+" RSSI: "+Ssid[1][i]); 
      }
      // HC05_SERIAL.println("4,1,0,0,#");
      // Serial.println("===================");
      // Serial.println("");
}





