#include <Arduino.h>
#include <SPI.h>

// Purik Uno Q raw-SPI NRF24 receiver diagnostic.
// CircuitDigest-style on-air settings, RF24-equivalent register configuration.
// Keep CE D7, CSN D8, hardware SPI, address "00001", channel 76,
// 1 Mbps, CRC16, enabled auto ACK on receive pipe 1, 20-byte fixed payload.
constexpr uint8_t CE_PIN = 7;
constexpr uint8_t CSN_PIN = 8;
constexpr uint8_t PACKET_SIZE = 20;
constexpr uint8_t CHANNEL = 76;
bool ledState = false;
uint32_t received = 0;
uint32_t lastHeartbeat = 0;
uint32_t lastStatus = 0;

void selectRadio() { digitalWrite(CSN_PIN, LOW); }
void deselectRadio() { digitalWrite(CSN_PIN, HIGH); }
void writeReg(uint8_t reg, uint8_t val) {
  selectRadio();
  SPI.transfer(0x20 | (reg & 0x1F));
  SPI.transfer(val);
  deselectRadio();
}
uint8_t readReg(uint8_t reg) {
  selectRadio();
  SPI.transfer(reg & 0x1F);
  uint8_t value = SPI.transfer(0xFF);
  deselectRadio();
  return value;
}
void sendCommand(uint8_t cmd) {
  selectRadio();
  SPI.transfer(cmd);
  deselectRadio();
}
void writePipe1Address() {
  const char addr[6] = "00001";
  selectRadio();
  SPI.transfer(0x20 | 0x0B);  // W_REGISTER RX_ADDR_P1
  for (uint8_t i = 0; i < 5; i++) SPI.transfer((uint8_t)addr[i]);
  deselectRadio();
}
void printPipe1Address() {
  selectRadio();
  SPI.transfer(0x0B);
  for (uint8_t i = 0; i < 5; i++) Serial.print((char)SPI.transfer(0xFF));
  deselectRadio();
}
void showStatus() {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  Serial.print("Q_STATUS cfg=0x"); Serial.print(readReg(0x00), HEX);
  Serial.print(" en_aa=0x"); Serial.print(readReg(0x01), HEX);
  Serial.print(" en_rx=0x"); Serial.print(readReg(0x02), HEX);
  Serial.print(" aw=0x"); Serial.print(readReg(0x03), HEX);
  Serial.print(" ch="); Serial.print(readReg(0x05));
  Serial.print(" rf=0x"); Serial.print(readReg(0x06), HEX);
  Serial.print(" pw="); Serial.print(readReg(0x12));
  Serial.print(" fifo=0x"); Serial.print(readReg(0x17), HEX);
  Serial.print(" status=0x"); Serial.print(readReg(0x07), HEX);
  Serial.print(" addr="); printPipe1Address();
  SPI.endTransaction();
  Serial.print(" D7_CE_read="); Serial.println(digitalRead(CE_PIN));
}
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.begin(115200);
  delay(500);
  Serial.println("Q_BOOT heartbeat diagnostic v1");
  pinMode(CE_PIN, OUTPUT);
  digitalWrite(CE_PIN, LOW);
  pinMode(CSN_PIN, OUTPUT);
  digitalWrite(CSN_PIN, HIGH);
  Serial.println("Q_BEFORE_SPI_BEGIN");
  SPI.begin();
  Serial.println("Q_AFTER_SPI_BEGIN");
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  writeReg(0x00, 0x0C); // EN_CRC, 2-byte CRC, power down
  writeReg(0x01, 0x02); // auto ACK pipe 1
  writeReg(0x02, 0x02); // enable RX pipe 1
  writeReg(0x03, 0x03); // five-byte address
  writeReg(0x05, CHANNEL);
  writeReg(0x06, 0x02); // 1 Mbps, low PA (RF_PWR bits 01)
  writePipe1Address();
  writeReg(0x12, PACKET_SIZE);
  writeReg(0x07, 0x70); // clear interrupt flags
  sendCommand(0xE2);   // flush RX
  writeReg(0x00, 0x0F); // PWR_UP, PRIM_RX, CRC16
  SPI.endTransaction();
  delay(5);
  digitalWrite(CE_PIN, HIGH);
  Serial.println("Q_RX_READY CE_commanded_HIGH");
  showStatus();
}
void loop() {
  const uint32_t now = millis();
  if (now - lastHeartbeat >= 1000) {
    lastHeartbeat = now;
    ledState = !ledState;
    digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
    Serial.print("Q_HEARTBEAT uptime_ms=");
    Serial.print(now);
    Serial.print(" rx_count=");
    Serial.print(received);
    Serial.print(" D7_CE_read=");
    Serial.println(digitalRead(CE_PIN));
  }
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  uint8_t fifo = readReg(0x17);
  if ((fifo & 0x01) == 0) {
    char payload[PACKET_SIZE + 1] = {};
    selectRadio();
    SPI.transfer(0x61); // R_RX_PAYLOAD
    for (uint8_t i = 0; i < PACKET_SIZE; i++)
      payload[i] = (char)SPI.transfer(0xFF);
    deselectRadio();
    writeReg(0x07, 0x40); // clear RX_DR
    received++;
    Serial.print("Q_RX count=");
    Serial.print(received);
    Serial.print(" text=\"");
    Serial.print(payload);
    Serial.println("\"");
  }
  SPI.endTransaction();
  if (now - lastStatus >= 3000) {
    lastStatus = now;
    showStatus();
  }
  delay(20);
}
