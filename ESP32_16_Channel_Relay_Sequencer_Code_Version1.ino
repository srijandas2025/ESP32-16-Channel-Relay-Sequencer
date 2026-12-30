/*
  ==========================================
       ESP32 16 CHANNEL RELAY LIGHT SHOW
  ==========================================

  Board: ESP32-WROOM-32 DevKit
  Relay: 16 Channel LOW LEVEL TRIGGER

  LOW  = ON
  HIGH = OFF
*/

#define TOTAL_RELAYS 16

const int relayPins[TOTAL_RELAYS] = {
  4, 13, 14, 16,
  17, 18, 19, 21,
  22, 23, 25, 26,
  27, 32, 33, 2
};

// Speed settings
int blinkDelay = 400;
int sequenceDelay = 180;
int chaseDelay = 120;

// ==========================================
// BASIC FUNCTIONS
// ==========================================

void allOn() {
  for (int i = 0; i < TOTAL_RELAYS; i++) {
    digitalWrite(relayPins[i], LOW);
  }
}

void allOff() {
  for (int i = 0; i < TOTAL_RELAYS; i++) {
    digitalWrite(relayPins[i], HIGH);
  }
}

void relayOn(int i) {
  digitalWrite(relayPins[i], LOW);
}

void relayOff(int i) {
  digitalWrite(relayPins[i], HIGH);
}

// ==========================================
// PATTERN 1: ALL BLINK
// ==========================================

void allBlink() {
  for (int i = 0; i < 3; i++) {
    allOn();
    delay(blinkDelay);

    allOff();
    delay(blinkDelay);
  }
}

// ==========================================
// PATTERN 2: SEQUENTIAL OFF
// First all ON, then OFF one by one
// ==========================================

void sequentialOff() {

  allOn();
  delay(500);

  for (int i = 0; i < TOTAL_RELAYS; i++) {
    relayOff(i);
    delay(sequenceDelay);
  }

  delay(300);
}

// ==========================================
// PATTERN 3: SEQUENTIAL ON
// All OFF, then ON one by one
// ==========================================

void sequentialOn() {

  allOff();
  delay(300);

  for (int i = 0; i < TOTAL_RELAYS; i++) {
    relayOn(i);
    delay(sequenceDelay);
  }

  delay(500);
}

// ==========================================
// PATTERN 4: RUNNING CHASE
// ==========================================

void runningChase() {

  for (int i = 0; i < TOTAL_RELAYS; i++) {
    allOff();
    relayOn(i);
    delay(chaseDelay);
  }
}

// ==========================================
// PATTERN 5: REVERSE CHASE
// ==========================================

void reverseChase() {

  for (int i = TOTAL_RELAYS - 1; i >= 0; i--) {
    allOff();
    relayOn(i);
    delay(chaseDelay);
  }
}

// ==========================================
// PATTERN 6: ALTERNATE GROUPS
// ==========================================

void alternateGroups() {

  allOff();

  for (int i = 0; i < TOTAL_RELAYS; i += 2) {
    relayOn(i);
  }

  delay(600);
  allOff();

  for (int i = 1; i < TOTAL_RELAYS; i += 2) {
    relayOn(i);
  }

  delay(600);
  allOff();
}

// ==========================================
// PATTERN 7: CENTER OUT
// ==========================================

void centerOut() {

  allOff();

  for (int i = 0; i < 8; i++) {
    relayOn(7 - i);
    relayOn(8 + i);

    delay(sequenceDelay);
  }

  delay(500);
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  // Initialize relay outputs
  for (int i = 0; i < TOTAL_RELAYS; i++) {
    digitalWrite(relayPins[i], HIGH);
    pinMode(relayPins[i], OUTPUT);
  }

  allOff();
  delay(1000);
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  allBlink();
  delay(300);

  sequentialOff();
  delay(300);

  sequentialOn();
  delay(300);

  runningChase();
  delay(300);

  reverseChase();
  delay(300);

  alternateGroups();
  delay(300);

  centerOut();
  delay(1000);

  allOff();
  delay(1000);
}