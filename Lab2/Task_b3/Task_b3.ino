#include <Arduino_FreeRTOS.h>
#include "queue.h"

#define LED1 10
#define LED2 11
#define BUTTON 3

QueueHandle_t queue1;
QueueHandle_t queue2;

void ISR1(void)
{
  float temp;
  while (uxQueueMessagesWaiting(queue1) > 0) {
    xQueueReceive(queue1, &temp, 0); // Remove without waiting
  }
  while (uxQueueMessagesWaiting(queue2) > 0) {
    xQueueReceive(queue2, &temp, 0); // Remove without waiting
  }
}

void task1(void *pvParameters)
{
  Serial.print("Task 1 running " );
  float input;
  BaseType_t xStatus;
  const TickType_t xTicksToWait = pdMS_TO_TICKS(100UL);


  for(;;)
  {

    if (uxQueueMessagesWaiting(queue1) != 0)
    {
        Serial.println("Queue should have been empty!");
    }

    xStatus = xQueueReceive(queue1, &input, xTicksToWait);
    if (xStatus == pdPASS)
    {
      if(input > 1 && input < 2)
      {
        Serial.println("Task1");
        int value = (input - int(input)) * 255;
        analogWrite(LED1, value);
      }
      else if (input == 1.00)
      {
        Serial.println("Task1");
        analogWrite(LED1, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

void task2(void *pvParameters)
{
  Serial.print("Task 2 running " );
  float input;
  BaseType_t xStatus;
  const TickType_t xTicksToWait = pdMS_TO_TICKS(100UL);

  for(;;)
  {

    if (uxQueueMessagesWaiting(queue2) != 0)
    {
        Serial.println("Queue should have been empty!");
    }

    xStatus = xQueueReceive(queue2, &input, xTicksToWait);
    if (xStatus == pdPASS)
    {
      if(input > 2 && input < 3)
      {
        Serial.println("Task2");
        int value = (input - int(input)) * 255;
        analogWrite(LED2, value);
      }
      else if (input == 2.00)
      {
        Serial.println("Task2");
        analogWrite(LED2, 0);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(5000));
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
        if (input < 2)
        {
          xQueueSendToBack(queue1, &input, 0);  
        }
        else
        {
          xQueueSendToBack(queue2, &input, 0);
        }
    
      }
    } 
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  
  queue1 = xQueueCreate(5, sizeof(float));
  queue2 = xQueueCreate(5, sizeof(float));

  xTaskCreate(task1, "T1", 100, NULL, 2, NULL);
  xTaskCreate(task2, "T2", 100, NULL, 2, NULL);
  xTaskCreate(task3, "T3", 100, NULL, 1, NULL);
  attachInterrupt(digitalPinToInterrupt(BUTTON), ISR1, RISING);
  vTaskStartScheduler();

}

void loop() {
  // put your main code here, to run repeatedly:

}
