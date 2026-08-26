// Touch sensor (TTP223)
// Define the digital pin connected to the touch sensor's signal pin
const int TOUCH_PIN = 2;

// Track the sensor states
int currentTouchState = LOW;
int lastTouchState = LOW;

void setup() {
  // Initialize serial communication at 115200 baud
  Serial.begin(115200);
  while (!Serial)
    ; // Wait for the serial monitor to open

  // Configure the touch sensor pin as an input
  pinMode(TOUCH_PIN, INPUT);
  Serial.println("Touch sensor initialized.");
}

void loop() {
  // Read the current state of the touch sensor (HIGH if touched, LOW if not)
  currentTouchState = digitalRead(TOUCH_PIN);

  // Check if the state has changed since the last loop iteration
  if (currentTouchState != lastTouchState) {
    if (currentTouchState == HIGH) {
      Serial.println("Sensor state: Touched! ✋");
    } else {
      Serial.println("Sensor state: Released! ⭕");
    }

    // Tiny delay to filter out mechanical or electrical noise (debounce)
    delay(50);
  }

  // Save the current state for the next loop run
  lastTouchState = currentTouchState;
}
