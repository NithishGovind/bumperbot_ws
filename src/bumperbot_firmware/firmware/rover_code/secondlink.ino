const int relayExtendPin = 30;
const int relayRetractPin = 28;
const int potPin         = A9;

// Measured limits (replace with your actual values)
const int POT_MIN = 150;   // ADC at fully retracted
const int POT_MAX = 440;   // ADC at fully extended

// Control parameters
const int DEAD_BAND   = 10;   // acceptable error due to noise
const int MAX_ERROR   = 200;  // clamp big jumps if needed

// State
int  targetAdc   = POT_MIN;   // target in raw ADC units
bool goalActive  = false;     // are we currently moving to a goal?

void setup() {
  pinMode(relayExtendPin, OUTPUT);
  pinMode(relayRetractPin, OUTPUT);
  stopActuator();

  Serial.begin(115200);
  Serial.println("Enter target ADC between POT_MIN and POT_MAX:");
  Serial.print("POT_MIN="); Serial.println(POT_MIN);
  Serial.print("POT_MAX="); Serial.println(POT_MAX);
}

int readPot() {
  int raw = analogRead(potPin);
  if (raw < POT_MIN) raw = POT_MIN;
  if (raw > POT_MAX) raw = POT_MAX;
  return raw;
}

void extendActuator() {
  digitalWrite(relayExtendPin, HIGH);   // flip HIGH/LOW if your relay is active-LOW
  digitalWrite(relayRetractPin, LOW);
}

void retractActuator() {
  digitalWrite(relayExtendPin, LOW);
  digitalWrite(relayRetractPin, HIGH);
}

void stopActuator() {
  digitalWrite(relayExtendPin, LOW);
  digitalWrite(relayRetractPin, LOW);
}

void handleSerialCommand() {
  if (Serial.available()) {
    int cmd = Serial.parseInt();  // read integer
    if (cmd >= POT_MIN && cmd <= POT_MAX) {
      targetAdc  = cmd;
      goalActive = true;
      Serial.print("New target ADC: ");
      Serial.println(targetAdc);
    } else {
      Serial.println("Invalid target, must be between POT_MIN and POT_MAX.");
    }
    // Clear any leftover chars
    while (Serial.available()) Serial.read();
  }
}

void loop() {
  handleSerialCommand();       // check for new goal

  int currentAdc = readPot();
  int error      = targetAdc - currentAdc;

  // Optional: limit crazy error due to spikes
  if (error >  MAX_ERROR) error =  MAX_ERROR;
  if (error < -MAX_ERROR) error = -MAX_ERROR;

  if (goalActive) {
    if (abs(error) <= DEAD_BAND) {
      // Within tolerance: stop and declare success
      stopActuator();
      goalActive = false;
      Serial.print("Goal reached at "); 
      Serial.println(currentAdc);
    } else if (error > 0) {
      // Need to extend
      extendActuator();
    } else {
      // Need to retract
      retractActuator();
    }
  } else {
    // No active goal: keep actuator stopped
    stopActuator();
  }

  // Debug output
  Serial.print("Current: "); Serial.print(currentAdc);
  Serial.print("  Target: "); Serial.print(targetAdc);
  Serial.print("  Error: ");  Serial.print(error);
  Serial.print("  GoalActive: "); Serial.println(goalActive);

  delay(10); // 100 Hz
}
