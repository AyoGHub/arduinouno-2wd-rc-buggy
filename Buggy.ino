#define STBY 2
#define PWMA 11
#define PWMB 3
#define AIN1 7
#define AIN2 4
#define BIN1 8
#define BIN2 12
#define RX A4
#define TX A5
#define red_led A1
#define green_led A2
#define blue_led A3


#include <Arduino.h>
#include <SoftwareSerial.h>
SoftwareSerial bluetooth(A4, A5);

int r = 255;
int g = 0;
int b = 0;
int stage = 0;
unsigned long lastFade = 0;

bool stopped = true;
bool off = true;
void setup() {

  Serial.begin(9600);
  bluetooth.begin(9600);
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);

  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(13, OUTPUT);  
  pinMode(A1, OUTPUT);  
  pinMode(A2, OUTPUT);   
  pinMode(A3, OUTPUT); 
  pinMode(A0, OUTPUT);

  digitalWrite(A0, HIGH);


  digitalWrite(13, HIGH);


}
void MoveForward(){
// Forward direction
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
// PURPLE
  digitalWrite(A1, HIGH);
  digitalWrite(A2, LOW);
  digitalWrite(A3, HIGH);
    
  analogWrite(PWMA, 125); //Right
  analogWrite(PWMB, 125); //Left
}

void TiltRight(){

  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
// GREEN
  digitalWrite(A1, LOW);
  digitalWrite(A2, HIGH);
  digitalWrite(A3, LOW);
  
  analogWrite(PWMA, 90); //Right
  analogWrite(PWMB, 125); //Left
}

void TiltLeft(){

  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
// GREEN
  digitalWrite(A1, LOW);
  digitalWrite(A2, HIGH);
  digitalWrite(A3, LOW);
  
  analogWrite(PWMA, 125); //Right
  analogWrite(PWMB, 90); //Left
}

void MoveLeft(){
// Left direction
  digitalWrite(AIN2, HIGH);
  digitalWrite(AIN1, LOW);
  digitalWrite(BIN2, LOW);
  digitalWrite(BIN1, HIGH);
// CYAN
  digitalWrite(A1, LOW);
  digitalWrite(A2, HIGH);
  digitalWrite(A3, HIGH);
  
  analogWrite(PWMA, 125);
  analogWrite(PWMB, 125);
}
void MoveRight(){
// Right direction
  digitalWrite(AIN2, LOW);
  digitalWrite(AIN1, HIGH);
  digitalWrite(BIN2, HIGH);
  digitalWrite(BIN1, LOW);
// CYAN
  digitalWrite(A1, LOW);
  digitalWrite(A2, HIGH);
  digitalWrite(A3, HIGH);
  
  analogWrite(PWMA, 125);
  analogWrite(PWMB, 125);
}
void MoveBackward(){
// Reverse direction
  digitalWrite(AIN2, LOW);
  digitalWrite(AIN1, HIGH);
  digitalWrite(BIN2, LOW);
  digitalWrite(BIN1, HIGH);
// RED
  digitalWrite(A1, HIGH);
  digitalWrite(A2, LOW);
  digitalWrite(A3, LOW);
  analogWrite(PWMA, 125);
  analogWrite(PWMB, 125);
}
void Stop(){
  //No motion
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);

  analogWrite(PWMA, 0);  
  analogWrite(PWMB, 0);  
}
void loop() {

  
  if (bluetooth.available()){
    char command = bluetooth.read();
    
  
    

      if (command == 'B'){
        stopped = false;
        off = false;
        Serial.println("Action: Moving Backwards");
        bluetooth.println("Action: Moving Backwards");
        MoveBackward();

      }

      else if (command == 'F'){
        stopped = false;
        off = false;
        Serial.println("Action: Moving Forwards");
        bluetooth.println("Action: Moving Forwards");
        MoveForward();

      }
       else if (command == 's'){
        stopped = true;
        off = false;
        Serial.println("Action: Stopping");
        bluetooth.println("Action: Stopping");
        Stop();
        
      }
      else if (command == 'L'){
        stopped = false;
        off = false;
        Serial.println("Action: Moving Left");
        bluetooth.println("Action: Moving Left");
        MoveLeft();
      }
       else if (command == 'R'){
        stopped = false;
        off = false;
        Serial.println("Action: Moving Right");
        bluetooth.println("Action: Moving Right");
        MoveRight();
      }
      else if (command == 'l'){
        stopped = false;
        off = false;
        Serial.println("Action: Tilting Left");
        bluetooth.println("Action: Tilting Left");
        TiltLeft();
      }
       else if (command == 'r'){
        stopped = false;
        off = false;
        Serial.println("Action: Tilting Right");
        bluetooth.println("Action: Tilting Right");
        TiltRight();
      }
      else if (command == 'o'){
        stopped = false;
        off = !off;
        
        if (off) {
          // pure white and off toggle with each input
          
          digitalWrite(A1, LOW);
          digitalWrite(A2, LOW);
          digitalWrite(A3, LOW);
        } else{
            digitalWrite(A1, HIGH);
            digitalWrite(A2, HIGH);
            digitalWrite(A3, HIGH);
        }
         
      }
  

    }
    if (Serial.available()) {
    char laptopData = Serial.read();
       bluetooth.write(laptopData);
    Serial.write(laptopData);
  }

  if (stopped){
    // AMBIENT RAINBOW
    rainbow();
    
  }
 

}  
  


// Rainbow function
void rainbow(){
  
  
  if (millis() - lastFade >= 15) {
    lastFade = millis();

    if (stage == 0) {
      r--;
      g++;
      if (g == 255) stage = 1;
    } else if (stage == 1) {
      g--;
      b++;
      if (b == 255) stage = 2;
    } else if (stage == 2) {
      b--;
      r++;
      if (r == 255) stage = 0;
    }
  }

  // Software PWM on A1, A2, A3 -- edited
  unsigned long cycle = micros() % 2550;

  if (cycle < r * 10) digitalWrite(red_led, HIGH);
  else digitalWrite(red_led, LOW);

  if (cycle < g * 10) digitalWrite(green_led, HIGH);
  else digitalWrite(green_led, LOW);

  if (cycle < b * 10) digitalWrite(blue_led, HIGH);
  else digitalWrite(blue_led, LOW);
}
