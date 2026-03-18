#include <IRremote.h>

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

decode_results results;

IRrecv receiver(RECV_PIN);


void setup() {
  Serial.begin(9600);
  receiver.enableIRIn();

  pinMode(RECV_PIN, INPUT);

}

void loop() {
  if (receiver.decode(&results)) {
    
    Serial.println(results.value, HEX);  // Print the IR code in hexadecimal
    receiver.resume();                   // Prepare to receive the next value
  }
}
