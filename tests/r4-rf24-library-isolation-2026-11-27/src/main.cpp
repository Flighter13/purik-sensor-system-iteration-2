#include <Arduino.h>
#include <RF24.h>
RF24 radio(7,8);
void setup() {
 pinMode(LED_BUILTIN, OUTPUT);
 Serial.begin(115200);
 Serial.println("R4_RF24_LIBRARY_ONLY_BOOT");
 Serial.println("RADIO_BEGIN_NOT_CALLED");
}
void loop() {
 static bool led = false;
 led = !led;
 digitalWrite(LED_BUILTIN, led ? HIGH : LOW);
 Serial.print("R4_RF24_LIBRARY_ONLY_HEARTBEAT millis=");
 Serial.print(millis());
 Serial.print(" led=");
 Serial.println(led ? 1 : 0);
 delay(1000);
}
