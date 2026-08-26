// Code for HC-SR04P distance sensor for Arduino Nano 33 IoT
const int trigPin = 5;
const int echoPin = 6;

void setup() {
  Serial.begin(115200);
  while (!Serial)
    ; // Wait for the serial monitor to open

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  // Send a 10us pulse to trigger the ultrasonic burst
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure how long the echo pin stays HIGH (round-trip time of the pulse)
  long duration = pulseIn(echoPin, HIGH);

  if (duration == 0) {
    // No echo received within pulseIn's timeout: object out of range, not "0 cm away"
    Serial.println("Distance: fuera de rango");
  } else {
    // Convert round-trip time to distance using the speed of sound (0.034 cm/us), divided by 2 for the one-way trip
    float distance = duration * 0.034 / 2;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  delay(1000);
}
