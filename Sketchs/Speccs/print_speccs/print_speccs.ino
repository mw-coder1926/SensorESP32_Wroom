void setup() {
  Serial.begin(115200);
  delay(2000);  // Wait 2 seconds before printing
  Serial.printf("Specs -------------------------------\n");
  Serial.printf("Model              : %s\n", ESP.getChipModel());
  Serial.printf("Revision           : %d\n", ESP.getChipRevision());
  Serial.printf("Cores              : %d\n", ESP.getChipCores());
  Serial.printf("CPU Freq           : %d\n", ESP.getCpuFreqMHz());
  Serial.printf("Free Heap          : %d\n", ESP.getFreeHeap());
  Serial.printf("Flash Size         : %d\n", ESP.getFlashChipSize());
  Serial.printf("Sketch Size        : %d\n", ESP.getSketchSize());
  Serial.printf("Free Sketch Space  : %d\n", ESP.getFreeSketchSpace());
  Serial.printf("SDK Version        : %s\n", ESP.getSdkVersion());
  Serial.printf("Core Version       : %s\n", ESP.getCoreVersion());  
}

void loop() {
  // put your main code here, to run repeatedly:
  esp_sleep_enable_timer_wakeup(100000); // 100ms in microseconds
  esp_light_sleep_start();
}
