#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
RF24 radio(7,8);
bool radioOK = false;
const uint8_t addr[6] = "00001";
uint8_t regRead(uint8_t reg) {
 SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
 digitalWrite(8, LOW);
 SPI.transfer(reg & 0x1F);
 uint8_t v = SPI.transfer(0xFF);
 digitalWrite(8, HIGH);
 SPI.endTransaction();
 return v;
}
void printHex(uint8_t r) {
 Serial.print("0x"); Serial.print(regRead(r),HEX);
}
void readAddress(uint8_t reg) {
 SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
 digitalWrite(8,LOW);
 SPI.transfer(reg & 0x1F);
 for (int i=0;i<5;i++) Serial.print((char)SPI.transfer(0xFF));
 digitalWrite(8,HIGH);
 SPI.endTransaction();
}
void dump() {
 Serial.print("R4_REG cfg="); printHex(0x00);
 Serial.print(" en_aa="); printHex(0x01);
 Serial.print(" en_rx="); printHex(0x02);
 Serial.print(" aw="); printHex(0x03);
 Serial.print(" ch="); Serial.print(regRead(0x05));
 Serial.print(" rf="); printHex(0x06);
 Serial.print(" status="); printHex(0x07);
 Serial.print(" pw0="); Serial.print(regRead(0x11));
 Serial.print(" fifo="); printHex(0x17);
 Serial.print(" tx_addr="); readAddress(0x10);
 Serial.println();
 Serial.print("R4_CHIP_CONNECTED="); Serial.println(radio.isChipConnected()?1:0);
}
void setup() {
 pinMode(LED_BUILTIN, OUTPUT);
 Serial.begin(115200);
 Serial.println("R4_REGISTER_BOOT");
 Serial.println("R4_BEFORE_RADIO_BEGIN");
 radioOK = radio.begin();
 Serial.print("R4_RADIO_BEGIN="); Serial.println(radioOK?1:0);
 if(radioOK) {
  radio.setChannel(76);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MIN);
  radio.setCRCLength(RF24_CRC_16);
  radio.setPayloadSize(20);
  radio.setAutoAck(true);
  radio.openWritingPipe(addr);
  radio.stopListening();
  Serial.println("R4_CONFIGURED_NO_TRANSMISSIONS");
  dump();
 }
}
void loop() {
 static bool led = false;
 led = !led;
 digitalWrite(LED_BUILTIN,led?HIGH:LOW);
 Serial.print("R4_HEARTBEAT millis="); Serial.print(millis());
 Serial.print(" led="); Serial.print(led?1:0);
 Serial.print(" radioOK="); Serial.println(radioOK?1:0);
 if(radioOK && (millis()/3000 != (millis()-1000)/3000)) dump();
 delay(1000);
}
