#include <Arduino_FreeRTOS.h>
#include <IRremote.h>
#include <semphr.h>

#define TRIG 11
#define ECHO 10

#define RECV_PIN 9

#define POWER 0x00FF629D
#define A 0x00FF22DD
#define B 0x00FF02FD
#define C 0x00FFC23D
#define UP 0x00FF9867
#define DOWN 0x00FF38C7
#define LEFT 0x00FF30CF
#define RIGHT 0x00FF7A85
#define SELECT 0x00FF18E7

#define MOTOR_H_SPEED 6
#define MOTOR_V_SPEED 5
#define MOTOR_V_D1 2
#define MOTOR_V_D2 4
#define MOTOR_H_D1 8
#define MOTOR_H_D2 7

TaskHandle_t sensorTaskHandle;
SemaphoreHandle_t speedMutex;

decode_results results;
IRrecv receiver(RECV_PIN);

int speed;

void forward(){
  digitalWrite(MOTOR_V_D1, HIGH);
  digitalWrite(MOTOR_V_D2, LOW);
  digitalWrite(MOTOR_H_D1, HIGH);
  digitalWrite(MOTOR_H_D2, LOW);
}

void backward(){
  digitalWrite(MOTOR_V_D1, LOW);
  digitalWrite(MOTOR_V_D2, HIGH);
  digitalWrite(MOTOR_H_D1, LOW);
  digitalWrite(MOTOR_H_D2, HIGH);
}

void stop(){
  digitalWrite(MOTOR_V_D1, LOW);
  digitalWrite(MOTOR_V_D2, LOW);
  digitalWrite(MOTOR_H_D1, LOW);
  digitalWrite(MOTOR_H_D2, LOW);
}

void right(){
  digitalWrite(MOTOR_V_D1, HIGH);
  digitalWrite(MOTOR_V_D2, LOW);
  digitalWrite(MOTOR_H_D1, LOW);
  digitalWrite(MOTOR_H_D2, HIGH);
}

void left(){
  digitalWrite(MOTOR_V_D1, LOW);
  digitalWrite(MOTOR_V_D2, HIGH);
  digitalWrite(MOTOR_H_D1, HIGH);
  digitalWrite(MOTOR_H_D2, LOW);
}

void enginecontrol(unsigned long value){
  switch (value) {
    case POWER:
      //
      break;

    case A:
      xSemaphoreTake(speedMutex, portMAX_DELAY);
      speed = 85;
      analogWrite(MOTOR_H_SPEED, speed);
      analogWrite(MOTOR_V_SPEED, speed);
      xSemaphoreGive(speedMutex);
      break;

    case B:
      xSemaphoreTake(speedMutex, portMAX_DELAY);
      speed = 170;
      analogWrite(MOTOR_H_SPEED, speed);
      analogWrite(MOTOR_V_SPEED, speed);
      xSemaphoreGive(speedMutex);
      break;

    case C:
      xSemaphoreTake(speedMutex, portMAX_DELAY);
      speed = 255;
      analogWrite(MOTOR_H_SPEED, speed);
      analogWrite(MOTOR_V_SPEED, speed);
      xSemaphoreGive(speedMutex);
      break;

    case UP:
      forward();
      break;

    case DOWN:
      backward();
      break;

    case LEFT:
      left();
      break;

    case RIGHT:
      right();
      break;

    case SELECT:
      stop();
      break;

    default:
      //stop();
      break;
  }
}

void distanceSensor(void *pvParameters) {
  while (1) {
    digitalWrite(TRIG, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG, LOW);

    unsigned long duration = pulseIn(ECHO, HIGH, 30000); // Timeout after 30ms
    if (duration > 0) {
      float distance = duration * 0.0343 / 2.0;

      if (distance < 20.0) {
        xSemaphoreTake(speedMutex, portMAX_DELAY);
        analogWrite(MOTOR_H_SPEED, 0);
        analogWrite(MOTOR_V_SPEED, 0);
        xSemaphoreGive(speedMutex);
      
        Serial.print("Distance: ");
        Serial.print(distance);
        Serial.println(" cm");
      }
      else{
        xSemaphoreTake(speedMutex, portMAX_DELAY);
        analogWrite(MOTOR_H_SPEED, speed);
        analogWrite(MOTOR_V_SPEED, speed);
        xSemaphoreGive(speedMutex);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void receivert(void *pvParameters){
  while (1){
    if (receiver.decode(&results)) {
      enginecontrol(results.value);
      Serial.println(results.value);
    	receiver.resume();
  	}
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void setup() {
  Serial.begin(9600);
  receiver.enableIRIn();

  pinMode(RECV_PIN, INPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(MOTOR_H_SPEED, OUTPUT);
  pinMode(MOTOR_V_SPEED, OUTPUT);
  pinMode(MOTOR_V_D1, OUTPUT);
  pinMode(MOTOR_V_D2, OUTPUT);
  pinMode(MOTOR_H_D1, OUTPUT);
  pinMode(MOTOR_H_D2, OUTPUT);

  speedMutex = xSemaphoreCreateMutex();

  xTaskCreate(distanceSensor, "T1", 128, NULL, 1, NULL);
  xTaskCreate(receivert, "T2", 128, NULL, 1, NULL);
}

void loop() {
  
}