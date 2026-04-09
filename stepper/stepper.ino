const int pinLightDiodeLeft = A0;
const int pinLightDiodeRight = A1;
const int pinMotor1 = 8;
const int pinMotor2 = 9;
const int pinMotor3 = 10;
const int pinMotor4 = 11;

// technically, these should be reversed, but because the
// stepper motor's gear powers another gear, the rotation
// gets reversed in practice.
const bool CW = false;
const bool CCW = true;

const float steps_per_deg = 60;
const float degree_limit = 70;
const int step_limit = round(degree_limit * steps_per_deg); // either direction

// keeps track of step sequence for stepper motor
int step_pos = 0;

int net_steps = 0;


void setup() {
  // Serial.begin(9600);

  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
}


void loop() {
  // the resistors scale from 600 to 1023 under most conditions
  float leftOutRaw = analogRead(pinLightDiodeLeft);
  float leftOutScaled = scale(leftOutRaw, 600, 1023);

  float rightOutRaw = analogRead(pinLightDiodeRight);
  float rightOutScaled = scale(rightOutRaw, 600, 1023);

  // higher values mean less resistance => less light
  // so, move towards the value with the most sunlight (lowest number)

  float threshold = 0.02;

  float diff = leftOutScaled - rightOutScaled;
  if (diff >= threshold && net_steps >= -step_limit) { // left is greater, so right has more light. move towards right.
    step(CW);
  } else if (diff <= -threshold && net_steps <= step_limit) { // right is greater, so left has more light. move towards left.
    step(CCW);
  }

  delay(1);  // dont remove the delay
}

float scale(float num, float min, float max) {
  // represents a number as a decimal between two numbers, e.g. scale(10, 5, 15) = 0.5
  return (num - min) / (max - min);
}

void step(bool dir) {
  if (dir) {
    net_steps += 1;
  } else {
    net_steps -= 1;
  }
  switch(step_pos){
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
    if (dir) {
      step_pos++;
    } else {
      step_pos--;
    }
    if (step_pos > 7) {
      step_pos = 0;
    }
    if (step_pos < 0) {
      step_pos = 7;
    }
}
