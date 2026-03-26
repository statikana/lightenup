#include <Stepper.h>;
const int pinLightDiode1 = A0;
const int pinLightDiode2 = A1;
const int pinMotor1 = 8;
const int pinMotor2 = 9;
const int pinMotor3 = 10;
const int pinMotor4 = 11;

// keeps track of step sequence for stepper motor
int _step = 0;

void setup() {
  Serial.begin(9600);

  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
}

void loop() {
  float out = analogRead(pinLightDiode1);
  float scaled_output = (out - 20) / 100;  // 20-120
  step(scaled_output >= .5);
  delay(1);
}

void step(bool dir) {
  switch(_step){
    case 0:
      digitalWrite(pinMotor1, LOW);
      digitalWrite(pinMotor2, LOW);
      digitalWrite(pinMotor3, LOW);
      digitalWrite(pinMotor4, HIGH);
      break;
    case 1:
      digitalWrite(pinMotor1, LOW);
      digitalWrite(pinMotor2, LOW);
      digitalWrite(pinMotor3, HIGH);
      digitalWrite(pinMotor4, HIGH);
      break;
    case 2:
      digitalWrite(pinMotor1, LOW);
      digitalWrite(pinMotor2, LOW);
      digitalWrite(pinMotor3, HIGH);
      digitalWrite(pinMotor4, LOW);
      break;
    case 3:
      digitalWrite(pinMotor1, LOW);
      digitalWrite(pinMotor2, HIGH);
      digitalWrite(pinMotor3, HIGH);
      digitalWrite(pinMotor4, LOW);
      break;
    case 4:
      digitalWrite(pinMotor1, LOW);
      digitalWrite(pinMotor2, HIGH);
      digitalWrite(pinMotor3, LOW);
      digitalWrite(pinMotor4, LOW);
      break;
    case 5:
      digitalWrite(pinMotor1, HIGH);
      digitalWrite(pinMotor2, HIGH);
      digitalWrite(pinMotor3, LOW);
      digitalWrite(pinMotor4, LOW);
      break;
    case 6:
      digitalWrite(pinMotor1, HIGH);
      digitalWrite(pinMotor2, LOW);
      digitalWrite(pinMotor3, LOW);
      digitalWrite(pinMotor4, LOW);
      break;
    case 7:
      digitalWrite(pinMotor1, HIGH);
      digitalWrite(pinMotor2, LOW);
      digitalWrite(pinMotor3, LOW);
      digitalWrite(pinMotor4, HIGH);
      break;
    default:
      digitalWrite(pinMotor1, LOW);
      digitalWrite(pinMotor2, LOW);
      digitalWrite(pinMotor3, LOW);
      digitalWrite(pinMotor4, LOW);
      break;
    }
    if(dir){
      _step++;
    } else {
      _step--;
    }
    if(_step>7){
      _step=0;
    }
    if(_step<0){
      _step=7;
    }
}
