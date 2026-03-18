#define TRIG 11
#define ECHO 10

float distance;

void task1(){
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  float duration = pulseIn(ECHO, HIGH);
  digitalWrite(TRIG, LOW);

  distance = (duration*.0343)/2; 
  
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
}

void loop() {
  task1();
  Serial.println(distance);
}
