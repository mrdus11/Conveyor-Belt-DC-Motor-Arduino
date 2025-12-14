// Simple motor control:
// - Pot on A0 controls speed
// - Button on D2 toggles motor on/off (INPUT_PULLUP)
// - ENA on D9 (PWM), IN1 on D8, IN2 on D7

const int potPin    = A0;
const int pwmPin    = 9;   // ENA (PWM)
const int in1Pin    = 7;   // IN1
const int in2Pin    = 6;   // IN2
const int buttonPin = 2;   // button to GND (use INPUT_PULLUP)

bool motorOn = false;

void setup() {
  pinMode(pwmPin, OUTPUT);
  pinMode(in1Pin, OUTPUT);
  pinMode(in2Pin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  // Ensure motor is stopped at boot
  digitalWrite(in1Pin, LOW);
  digitalWrite(in2Pin, LOW);
  analogWrite(pwmPin, 0);

  Serial.begin(9600); // optional for debugging
}

void loop() {
  // simple button toggle (blocking debounce)
  if (digitalRead(buttonPin) == LOW) {   // button pressed
    motorOn = !motorOn;                  // toggle state
    delay(200);                          // simple debounce + wait for release
    while (digitalRead(buttonPin) == LOW) { delay(10); } // wait until released
  }

  int pot = analogRead(potPin);          // 0..1023
  int speed = map(pot, 0, 1023, 0, 255); // 0..255 PWM

  if (motorOn) {
    // forward direction
    digitalWrite(in1Pin, HIGH);
    digitalWrite(in2Pin, LOW);
    analogWrite(pwmPin, speed);
  } else {
    // motor off (coast)
    analogWrite(pwmPin, 0);
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, LOW);
  }

  // optional debug
  Serial.print("Btn:"); Serial.print(motorOn ? "ON " : "OFF ");
  Serial.print(" Pot:"); Serial.print(pot);
  Serial.print(" PWM:"); Serial.println(speed);

  delay(20); // small loop delay
}
