#include <Arduino.h>
#include <RF24.h>
RF24 radio(7, 8);
const uint8_t address[6] = "00001";
bool radioOK = false;
uint32_t lastHeartbeat = 0;
void setup() {
 pinMode(LED_BUILTIN, OUTPUT);
 Serial.begin(115200);
 Serial.println("R4_LIBRARY_DIAGNOSTIC_BOOT");
 Serial.println("BEFORE_RADIO_BEGIN");
 radioOK = radio.begin();
 Serial.print("AFTER_RADIO_BEGIN result=");
 Serial.println(radioOK ? 1 : 0);
 if (radioOK) {
  radio.setChannel(76);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MIN);
  radio.setCRCLength(RF24_CRC_16);
  radio.setPayloadSize(20);
  radio.setAutoAck(true);
  radio.openWritingPipe(address);
  radio.stopListening();
  Serial.print("CHIP_CONNECTED=");
  Serial.println(radio.isChipConnected() ? 1 : 0);
  Serial.print("CHANNEL="); Serial.println(radio.getChannel());
  Serial.print("DATA_RATE_ENUM="); Serial.println((int)radio.getDataRate());
  Serial.print("CRC_ENUM="); Serial.println((int)radio.getCRCLength());
  Serial.print("PAYLOAD_SIZE="); Serial.println(radio.getPayloadSize());
  Serial.println("RF24_PRINT_DETAILS_BEGIN");
  radio.printDetails();
  Serial.println("RF24_PRINT_DETAILS_END");
 }
}
void loop() {
 if (millis()-lastHeartbeat >= 1000) {
  lastHeartbeat = millis();
  static bool led = false;
  led = !led;
  digitalWrite(LED_BUILTIN, led ? HIGH : LOW);
  Serial.print("R4_LIB_HEARTBEAT millis=");
  Serial.print(millis());
  Serial.print(" led="); Serial.print(led ? 1 : 0);
  Serial.print(" radioOK="); Serial.println(radioOK ? 1 : 0);
 }
}
