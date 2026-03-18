#include <Arduino_FreeRTOS.h>
#include <semphr.h>

#define LED1 10
#define LED2 11
volatile float sharedRes = 0;

SemaphoreHandle_t xSemaphore;

void task1(void *pvParameters){
  for(;;)
  {
    xSemaphoreTake(xSemaphore, portMAX_DELAY);
    if(sharedRes > 1 && sharedRes < 2)
    {
      int value = (sharedRes - int(sharedRes)) * 255;
      analogWrite(LED1, value);
      sharedRes = -1;
    }
    else if (sharedRes == 1.00)
    {
      analogWrite(LED1, 0);
    }
    xSemaphoreGive(xSemaphore);
    vTaskDelay(100);
  }
}

void task2(void *pvParameters){
  for(;;)
  {
    xSemaphoreTake(xSemaphore, portMAX_DELAY);
    if(sharedRes > 2 && sharedRes < 3)
    {
      int value = (sharedRes - int(sharedRes)) * 255;
      analogWrite(LED2, value);
      sharedRes = -1;
    }
    else if (sharedRes == 2.00)
    {
      analogWrite(LED2, 0);
    }
    xSemaphoreGive(xSemaphore);
    vTaskDelay(100);
  }
}

void task3(void *pvParameters){
  for(;;)
  {
    if(Serial.available() > 0)
    {
      String inputString = Serial.readStringUntil('\n');
      float input = inputString.toFloat();
      Serial.println(input);

      if(input < 1.000 ||	input >= 3.00)
      {
        Serial.println("Bad input!");
      }
      else
      {
        xSemaphoreTake(xSemaphore, portMAX_DELAY);
        sharedRes = input;
        xSemaphoreGive(xSemaphore);
        Serial.println(sharedRes, 6);
      }
    } 
  }
}


void setup() {
  Serial.begin(9600);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  xTaskCreate(task1, "T1", 100, NULL, 2, NULL);
  xTaskCreate(task2, "T2", 100, NULL, 2, NULL);
  xTaskCreate(task3, "T3", 100, NULL, 1, NULL);
  vTaskStartScheduler();

  xSemaphore = xSemaphoreCreateMutex();

  if (xSemaphore == NULL) {
    Serial.println("Failed to create mutex!");
  }

}

void loop() {
  // put your main code here, to run repeatedly:

}
