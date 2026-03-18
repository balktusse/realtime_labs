#include "Arduino_FreeRTOS.h"
#include "semphr.h"

int head = 0;
int tail = 0;
int i = 0;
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

void setup() {
  Serial.begin(9600);
  
  init_();


}

void loop() {
 add(i);
 int n = read();
 Serial.println(n);
 i = i + 1;
}











