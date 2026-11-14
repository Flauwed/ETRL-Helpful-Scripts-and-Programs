const int ssrPin = 9;                  // Connected to DIN-A-MITE Pin 5 (+)
const unsigned long windowSize = 2000; // 2-second cycle window (ms)
unsigned long windowStartTime;
float powerPercentage = 0.0;           // Default to 0% power on startup

void setup() {
  Serial.begin(9600);                  // Serial communication rate
  pinMode(ssrPin, OUTPUT);
  digitalWrite(ssrPin, LOW);           // Ensure heater starts OFF
  windowStartTime = millis();
}

void loop() {
  // 1. Check if LabVIEW sent a new power percentage over USB
  if (Serial.available() > 0) {
    int inputVal = Serial.parseInt();  // Read numeric string sent from LabVIEW
    if (inputVal >= 0 && inputVal <= 100) {
      powerPercentage = inputVal / 100.0;
    }
  }

  // 2. Execute Time-Proportional Switching (Slow PWM)
  unsigned long now = millis();
  if (now - windowStartTime >= windowSize) {
    windowStartTime += windowSize;     // Reset 2-second window counter
  }

  unsigned long onTime = windowSize * powerPercentage;

  if ((now - windowStartTime) < onTime && powerPercentage > 0) {
    digitalWrite(ssrPin, HIGH);        // DIN-A-MITE ON
  } else {
    digitalWrite(ssrPin, LOW);         // DIN-A-MITE OFF
  }
}