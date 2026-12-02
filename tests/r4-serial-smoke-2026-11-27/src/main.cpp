#include <Arduino.h>
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("R4_SMOKE_BOOT");
}
void loop() {
  static bool led = false;
  led = !led;
  digitalWrite(LED_BUILTIN, led ? HIGH : LOW);
  Serial.print("R4_ALIVE millis=");
  Serial.print(millis());
  Serial.print(" led=");
  Serial.println(led ? 1 : 0);
  delay(1000);
}
