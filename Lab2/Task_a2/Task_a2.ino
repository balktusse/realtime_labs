#include <Arduino_FreeRTOS.h>

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(8,OUTPUT);
  pinMode(7,OUTPUT);
  xTaskCreate(task1, "T1", 100, NULL, 2, NULL);
  xTaskCreate(task2, "T2", 100, NULL, 1, NULL);
  vTaskStartScheduler();
}

void task1(void *pvParameters){
  (void) pvParameters;
    //vTaskDelay(pdMS_TO_TICKS(0));

  for (;;){
    digitalWrite(7,LOW);
    //busyDelay(1000);
    vTaskDelay(pdMS_TO_TICKS(1000));
    digitalWrite(8,HIGH);
    vTaskDelay(pdMS_TO_TICKS(3000));
    //busyDelay(3000);
  }
}

void task2(void *pvParameters){
  (void) pvParameters;
  //vTaskDelay(pdMS_TO_TICKS(1500));
  for (;;){
    digitalWrite(8,LOW);
    //busyDelay(1000);
    vTaskDelay(pdMS_TO_TICKS(1000));
    digitalWrite(7,HIGH);
    vTaskDelay(pdMS_TO_TICKS(3000));
    //busyDelay(3000);
  }
}

void busyDelay(unsigned long delayTime)
{
  unsigned long startTime = millis();  // Start time
  while (millis() - startTime < delayTime)
  {
    // Just a simple loop to keep the CPU busy for the specified delay
  }
}

void loop() {
  // put your main code here, to run repeatedly:

}
