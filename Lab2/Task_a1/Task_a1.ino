#define pdMS_TO_TICKS(xTimeInMs)((TickType_t) (((unsigned long) (xTimeInMs)*(TickType_t) configTICK_RATE_HZ)/(TickType_t) 1000));
#define configTICK_RATE_HZ ((TickType_t)(1000));
#include <Arduino_FreeRTOS.h>

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(10,OUTPUT);
  xTaskCreate(task1, "T1", 100, NULL, 1, NULL);

}

void task1(){
  for (;;){
    digitalWrite(10,HIGH);
    delay(3000);
    digitalWrite(10,LOW);
    delay(1000);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
}


