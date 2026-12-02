// Triple Independent Watlow DIN-A-MITE (Option C0) Controller
// Expects comma-separated integer percentages from LabVIEW: "P1,P2,P3\n" (0-100)

const int ssrPins[3] = {9, 10, 11};       // Digital pins -> DIN-A-MITE Pin 5 (+)
const unsigned long windowSize = 2000;    // 2-second cycle window (ms)
const unsigned long watchdogMs = 5000;    // Shut off heaters if no serial data for 5s

unsigned long windowStartTime = 0;
unsigned long lastCommandTime = 0;
float powerPct[3] = {0.0, 0.0, 0.0};      // Duty cycle (0.0 to 1.0) for each heater

String serialBuffer = "";

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 3; i++) {
    pinMode(ssrPins[i], OUTPUT);
    digitalWrite(ssrPins[i], LOW);        // Ensure all heaters start OFF
  }
  windowStartTime = millis();
  lastCommandTime = millis();
}

void loop() {
  unsigned long now = millis();

  // 1. Non-blocking serial read from LabVIEW ("50,75,0\n")
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (serialBuffer.length() > 0) {
        parseCommand(serialBuffer);
        serialBuffer = "";
        lastCommandTime = now;
      }
    } else {
      serialBuffer += c;
    }
  }

  // 2. Safety Watchdog: shut off all heaters if LabVIEW stops sending commands
  if (now - lastCommandTime > watchdogMs) {
    for (int i = 0; i < 3; i++) {
      powerPct[i] = 0.0;
    }
  }

  // 3. Advance the 2-second time-proportional window
  if (now - windowStartTime >= windowSize) {
    windowStartTime += windowSize;
  }

  // 4. Update each DIN-A-MITE output independently
  unsigned long elapsedInWindow = now - windowStartTime;
  for (int i = 0; i < 3; i++) {
    unsigned long onTime = (unsigned long)(windowSize * powerPct[i]);
    if (elapsedInWindow < onTime && powerPct[i] > 0.0) {
      digitalWrite(ssrPins[i], HIGH);     // DIN-A-MITE ON (5V DC)
    } else {
      digitalWrite(ssrPins[i], LOW);      // DIN-A-MITE OFF (0V DC)
    }
  }
}

void parseCommand(String cmd) {
  int firstComma = cmd.indexOf(',');
  int secondComma = cmd.indexOf(',', firstComma + 1);

  if (firstComma > 0 && secondComma > firstComma) {
    int p1 = cmd.substring(0, firstComma).toInt();
    int p2 = cmd.substring(firstComma + 1, secondComma).toInt();
    int p3 = cmd.substring(secondComma + 1).toInt();

    int vals[3] = {p1, p2, p3};
    for (int i = 0; i < 3; i++) {
      vals[i] = constrain(vals[i], 0, 100);
      powerPct[i] = vals[i] / 100.0;
    }
  }
}