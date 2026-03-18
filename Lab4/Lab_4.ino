#include <Arduino_FreeRTOS.h>
#include <timers.h>
#include <semphr.h>

#define BUTTON_1 2
#define BUTTON_2 3
#define BUTTON_3 4  //Pin 4 is not an interrupt pin.

const int LEDS[] = {5, 6, 7, 8, 9, 10, 11, 12, 13};
const int NUM_LEDS = sizeof(LEDS) / sizeof(LEDS[0]);

TimerHandle_t DanceOne;
TimerHandle_t DanceTwo;
TimerHandle_t DanceThree;

void ISR1(void)
{
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;

  for (int i = 0; i < NUM_LEDS; i++) {
  digitalWrite(LEDS[i], LOW);
  }
  
  if(DanceOne != NULL){
    xTimerStartFromISR(DanceOne, &xHigherPriorityTaskWoken);
  }

  if(DanceTwo != NULL){
    xTimerStopFromISR(DanceTwo, &xHigherPriorityTaskWoken);
  }

  if(DanceThree != NULL){
    xTimerStopFromISR(DanceThree, &xHigherPriorityTaskWoken);
  }
}

void ISR2(void)
{
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;

  for (int i = 0; i < NUM_LEDS; i++) {
  digitalWrite(LEDS[i], LOW);
  }
  
  if(DanceOne != NULL){
    xTimerStopFromISR(DanceOne, &xHigherPriorityTaskWoken);
  }

  if(DanceTwo != NULL){
    xTimerStartFromISR(DanceTwo, &xHigherPriorityTaskWoken);
  }

  if(DanceThree != NULL){
    xTimerStopFromISR(DanceThree, &xHigherPriorityTaskWoken);
  }
}

void ISR3(void)
{
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;

  for (int i = 0; i < NUM_LEDS; i++) {
  digitalWrite(LEDS[i], LOW);
  }
  
  if(DanceOne != NULL){
    xTimerStopFromISR(DanceOne, &xHigherPriorityTaskWoken);
  }

  if(DanceTwo != NULL){
    xTimerStopFromISR(DanceTwo, &xHigherPriorityTaskWoken);
  }

  if(DanceThree != NULL){
    xTimerStartFromISR(DanceThree, &xHigherPriorityTaskWoken);
  }
}

void LEDDanceOne(TimerHandle_t timerHandle)
{
  static bool toggle = 0;
  static int n = 0;

  if(toggle == 0){
    if(n > 0){
      digitalWrite(LEDS[n-1], LOW);
    }
    digitalWrite(LEDS[n], HIGH);
    n++;

    if(n >= NUM_LEDS){
      toggle = 1;
    }
  }
  else{
    if(n > 0){
      digitalWrite(LEDS[n], LOW);
    }
    n--;
    digitalWrite(LEDS[n], HIGH); // turn LED back on as we sweep in reverse

    if(n < 0){
      n = 0;
      toggle = 0;
    } 
  }    
}

void LEDDanceTwo(TimerHandle_t timerHandle)
{
  static int n = 0;

  digitalWrite(LEDS[(n > 0) ? n-1 : NUM_LEDS-1], LOW);
  
  digitalWrite(LEDS[n], HIGH);
  digitalWrite(LEDS[(n + 1) % NUM_LEDS], HIGH);
  
  n = (n+1) % NUM_LEDS;

}

void LEDDanceThree(TimerHandle_t timerHandle)
{
  static bool toggle = 0;
  
    for(int i = 0; i < NUM_LEDS; i++){
      if (toggle == 0) {
      digitalWrite(LEDS[i], (i % 2 == 0) ? HIGH : LOW);
      } else {
        digitalWrite(LEDS[i], (i % 2 == 0) ? LOW : HIGH);
      }
    }
    toggle = !toggle;
}

void setup() {
  for(int n = 0; n < 11; n++){
    pinMode(LEDS[n], OUTPUT);
  }

  pinMode(BUTTON_1, INPUT_PULLUP);
  pinMode(BUTTON_2, INPUT_PULLUP);
  pinMode(BUTTON_3, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(BUTTON_1), ISR1, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUTTON_2), ISR2, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUTTON_3), ISR3, FALLING);

  DanceOne = xTimerCreate("DanceOne", pdMS_TO_TICKS(100), pdTRUE, NULL, LEDDanceOne);
  DanceTwo = xTimerCreate("DanceTwo", pdMS_TO_TICKS(100), pdTRUE, NULL, LEDDanceTwo);
  DanceThree = xTimerCreate("DanceThree", pdMS_TO_TICKS(500), pdTRUE, NULL, LEDDanceThree);

}

void loop() {
  

}
