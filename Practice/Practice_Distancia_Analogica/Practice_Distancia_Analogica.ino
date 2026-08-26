// Code for the Sharp GP2Y0E03 distance sensor, analog output, for Arduino Nano 33 IoT
// This sketch reads only the ANALOG side of the sensor (its Vout pin).
// The same sensor also offers a digital I2C output for the exact same measurement;
// see Lecture.md for why that dual output matters conceptually.

const int SENSOR_PIN = A0;

// The Nano 33 IoT's analog input reference is 3.3V, and analogRead() defaults to
// 10-bit resolution (0-1023) unless analogReadResolution() is called.
const float ADC_REFERENCE_VOLTAGE = 3.3;
const int ADC_MAX_VALUE = 1023;

void setup() {
  Serial.begin(115200);
  while (!Serial)
    ; // Wait for the serial monitor to open

  Serial.println("Sharp GP2Y0E03 (analog) initialized.");
}

void loop() {
  int rawReading = analogRead(SENSOR_PIN);
  float voltage = rawReading * (ADC_REFERENCE_VOLTAGE / ADC_MAX_VALUE);

  Serial.print("Raw ADC: ");
  Serial.print(rawReading);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.println(" V");

  delay(200);
}
