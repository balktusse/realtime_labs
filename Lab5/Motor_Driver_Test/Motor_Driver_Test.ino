//-----------------------
#define MOTOR_H_SPEED 3
#define MOTOR_V_SPEED 5
#define MOTOR_V_D1 8
#define MOTOR_V_D2 7
#define MOTOR_H_D1 2
#define MOTOR_H_D2 4
//-----------------------


void forward(){
  digitalWrite(MOTOR_V_D1, LOW);
  digitalWrite(MOTOR_V_D2, HIGH);
  digitalWrite(MOTOR_H_D1, LOW);
  digitalWrite(MOTOR_H_D2, HIGH);
}

void backward(){
  digitalWrite(MOTOR_V_D1, HIGH);
  digitalWrite(MOTOR_V_D2, LOW);
  digitalWrite(MOTOR_H_D1, HIGH);
  digitalWrite(MOTOR_H_D2, LOW);
}

void stop(){
  digitalWrite(MOTOR_V_D1, LOW);
  digitalWrite(MOTOR_V_D2, LOW);
  digitalWrite(MOTOR_H_D1, LOW);
  digitalWrite(MOTOR_H_D2, LOW);
}

void right(){
  digitalWrite(MOTOR_V_D1, LOW);
  digitalWrite(MOTOR_V_D2, HIGH);
  digitalWrite(MOTOR_H_D1, HIGH);
  digitalWrite(MOTOR_H_D2, LOW);
}

void left(){
  digitalWrite(MOTOR_V_D1, HIGH);
  digitalWrite(MOTOR_V_D2, LOW);
  digitalWrite(MOTOR_H_D1, LOW);
  digitalWrite(MOTOR_H_D2, HIGH);
}

void setup() {
  Serial.begin(9600);

  pinMode(MOTOR_H_SPEED, OUTPUT);
  pinMode(MOTOR_V_SPEED, OUTPUT);
  pinMode(MOTOR_V_D1, OUTPUT);
  pinMode(MOTOR_V_D2, OUTPUT);
  pinMode(MOTOR_H_D1, OUTPUT);
  pinMode(MOTOR_H_D2, OUTPUT);
  
}

void loop() {



  digitalWrite(MOTOR_V_D1, HIGH);
  digitalWrite(MOTOR_V_D2, LOW);
  analogWrite(MOTOR_V_SPEED, 100);
  
  digitalWrite(MOTOR_H_D1, HIGH);
  digitalWrite(MOTOR_H_D2, LOW);
  analogWrite(MOTOR_H_SPEED, 100);
  
  delay(3000);
  
  analogWrite(MOTOR_V_SPEED, 0);
  analogWrite(MOTOR_H_SPEED, 0);
  
  digitalWrite(MOTOR_V_D1, LOW);
  digitalWrite(MOTOR_V_D2, HIGH);
  analogWrite(MOTOR_V_SPEED, 100);

  digitalWrite(MOTOR_H_D1, LOW);
  digitalWrite(MOTOR_H_D2, HIGH);
  analogWrite(MOTOR_H_SPEED, 100);

  delay(3000);

  analogWrite(MOTOR_V_SPEED, 0);
  analogWrite(MOTOR_H_SPEED, 0);

}
