
#include "Arduino_FreeRTOS.h"
#include "semphr.h"
#include <time.h>
#include <stdlib.h>

int head = 0;
int tail = 0;
#define size 10

SemaphoreHandle_t xSemaphoreFull;
SemaphoreHandle_t xSemaphoreFree;
SemaphoreHandle_t xMutex;

int array[size];

void init_(){
  xSemaphoreFull = xSemaphoreCreateCounting(size,0);
  xSemaphoreFree = xSemaphoreCreateCounting(size,size);
  xMutex = xSemaphoreCreateMutex();

  if (xSemaphoreFull == NULL){
    Serial.println("semaphore not initialized");
  }
  if (xSemaphoreFree == NULL){
    Serial.println("semaphore not initialized");
  }
  if (xMutex == NULL){
    Serial.println("mutex not initialized");
  }
}

int read(){
  xSemaphoreTake(xSemaphoreFull,portMAX_DELAY);
  xSemaphoreTake(xMutex,portMAX_DELAY);
  int nr;

  nr = array[head];
  head = (head+1) % size;
  
  xSemaphoreGive(xMutex);
  xSemaphoreGive(xSemaphoreFree);

  return nr;
}

void add(int nr){
  xSemaphoreTake(xSemaphoreFree,portMAX_DELAY);
  xSemaphoreTake(xMutex,portMAX_DELAY);

  array[tail] = nr;
  tail = (tail+1) % size;

  xSemaphoreGive(xMutex);
  xSemaphoreGive(xSemaphoreFull);
}

void producer1(){
  while(1){
    int nr = rand(); 
    add(nr);
    vTaskDelay(pdMS_TO_TICKS(300));
  }
}

void producer2(){
  while(1){
    int nr = rand(); 
    add(nr);
    vTaskDelay(pdMS_TO_TICKS(300));
  }
}

void consumer1(){
  while(1){
    int nr = read();
    Serial.println(nr);
    vTaskDelay(pdMS_TO_TICKS(300));
  }
}

void consumer2(){
  while(1){
    int nr = read();
    Serial.println(nr);
    vTaskDelay(pdMS_TO_TICKS(300));
  }
}

void setup() {
  Serial.begin(9600);
  xTaskCreate(producer1,"producer1",100,NULL,1,NULL);
  xTaskCreate(producer2,"producer2",100,NULL,1,NULL);
  xTaskCreate(consumer1,"consumer1",100,NULL,1,NULL);
  xTaskCreate(consumer2,"consumer2",100,NULL,1,NULL);

  srand(time(NULL)); // Initialization, should only be called once, i.e., in setup()

  init_();


}

void loop() {
  // put your main code here, to run repeatedly:

}


