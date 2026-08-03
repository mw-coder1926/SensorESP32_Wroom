void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);
}
void loop() {
  Serial.println("On");
  digitalWrite(2, HIGH);
  delay(500);
  Serial.println("Off");
  digitalWrite(2, LOW);
  delay(500);
}
