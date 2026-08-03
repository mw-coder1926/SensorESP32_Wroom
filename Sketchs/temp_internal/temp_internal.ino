extern "C" {
  uint8_t temprature_sens_read();
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  // Returns temperature in Fahrenheit
  uint8_t tempF = temprature_sens_read();
  float tempC = (tempF - 32) / 1.8;
  Serial.printf("Internal Temp: %.2f °C\n", tempC);
  delay(5000);
}