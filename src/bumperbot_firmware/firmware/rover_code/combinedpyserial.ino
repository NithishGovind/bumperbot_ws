// =================== ACTUATOR STRUCT ===================
struct Actuator {
  int extendPin;
  int retractPin;
  int potPin;
  int potMin;
  int potMax;

  int target;
  bool active;
};

#define DEAD_BAND 10
#define LOOP_DT   10   // ms

// =================== ACTUATOR CONFIG ===================
Actuator links[3] = {
  // extend, retract, pot,  min, max, target, active
  {32, 34, A8,  460, 670, 460, false},  // LINK 1
  {30, 28, A9,  150, 440, 150, false},  // LINK 2
  {24, 26, A10,  85, 430,  85, false}   // LINK 3
};

// =================== HELPERS ===================
int readPot(Actuator &a) {
  int v = analogRead(a.potPin);
  return constrain(v, a.potMin, a.potMax);
}

void stopActuator(Actuator &a) {
  digitalWrite(a.extendPin, LOW);
  digitalWrite(a.retractPin, LOW);
}

void extendActuator(Actuator &a) {
  digitalWrite(a.extendPin, HIGH);
  digitalWrite(a.retractPin, LOW);
}

void retractActuator(Actuator &a) {
  digitalWrite(a.extendPin, LOW);
  digitalWrite(a.retractPin, HIGH);
}

// =================== SERIAL HANDLER ===================
void handleSerial() {
  if (!Serial.available()) return;

  int id     = Serial.parseInt();
  int target = Serial.parseInt();

  if (id >= 1 && id <= 3) {
    Actuator &a = links[id - 1];

    if (target >= a.potMin && target <= a.potMax) {
      a.target = target;
      a.active = true;

      Serial.print("LINK ");
      Serial.print(id);
      Serial.println(" START");
    } else {
      Serial.print("LINK ");
      Serial.print(id);
      Serial.println(" INVALID_TARGET");
    }
  } else {
    Serial.println("INVALID_LINK");
  }

  while (Serial.available()) Serial.read();
}

// =================== CLOSED LOOP ===================
void updateActuator(Actuator &a, int id) {
  if (!a.active) return;

  int pos   = readPot(a);
  int error = a.target - pos;

  if (abs(error) <= DEAD_BAND) {
    stopActuator(a);
    a.active = false;

    Serial.print("LINK ");
    Serial.print(id);
    Serial.println(" DONE");
    return;
  }

  if (error > 0) extendActuator(a);
  else retractActuator(a);
}

// =================== SETUP ===================
void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 3; i++) {
    pinMode(links[i].extendPin, OUTPUT);
    pinMode(links[i].retractPin, OUTPUT);
    stopActuator(links[i]);
  }

  Serial.println("SYSTEM READY");
}

// =================== LOOP ===================
void loop() {
  handleSerial();

  for (int i = 0; i < 3; i++) {
    updateActuator(links[i], i + 1);
  }

  delay(LOOP_DT);
}