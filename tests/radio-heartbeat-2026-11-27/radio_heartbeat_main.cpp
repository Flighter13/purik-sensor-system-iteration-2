#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>

// Purik radio-only heartbeat/link diagnostic, adapted from CircuitDigest.
// R4 transmitter. Keep hardware wiring: CE D7, CSN D8, HW SPI.
// Both boards: address "00001", channel 76, 1 Mbps, 20-byte fixed payload.
constexpr uint8_t CE_PIN = 7;
constexpr uint8_t CSN_PIN = 8;
constexpr uint8_t CHANNEL = 76;
constexpr uint8_t PACKET_SIZE = 20;
const uint8_t ADDRESS[6] = "00001";
RF24 radio(CE_PIN, CSN_PIN);

bool radioReady = false;
uint32_t seq = 0;
uint32_t sent = 0;
uint32_t acked = 0;
uint32_t lastHeartbeat = 0;
uint32_t lastSend = 0;
bool ledState = false;

void heartbeat() {
  const uint32_t now = millis();
  if (now - lastHeartbeat < 1000) return;
  lastHeartbeat = now;
  ledState = !ledState;
  digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
  Serial.print("R4_HEARTBEAT uptime_ms=");
  Serial.print(now);
  Serial.print(" radio_ready=");
  Serial.print(radioReady ? 1 : 0);
  Serial.print(" sent=");
  Serial.print(sent);
  Serial.print(" acked=");
  Serial.print(acked);
  Serial.print(" D7_CE_read=");
  Serial.println(digitalRead(CE_PIN));
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.begin(115200);
  delay(700);
  Serial.println("R4_BOOT heartbeat diagnostic v1");
  Serial.println("R4_BEFORE_RF24_BEGIN");
  radioReady = radio.begin();
  Serial.print("R4_AFTER_RF24_BEGIN ready=");
  Serial.println(radioReady ? 1 : 0);
  if (!radioReady) {
    Serial.println("R4_ERROR RF24.begin failed; heartbeat remains active");
    return;
  }
  radio.setChannel(CHANNEL);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setCRCLength(RF24_CRC_16);
  radio.setAutoAck(true);
  radio.setRetries(5, 15);
  radio.setPayloadSize(PACKET_SIZE);
  radio.openWritingPipe(ADDRESS);
  radio.stopListening();
  Serial.print("R4_CONFIG channel=");
  Serial.print(radio.getChannel());
  Serial.print(" rate=1Mbps size=");
  Serial.print(radio.getPayloadSize());
  Serial.print(" chip=");
  Serial.println(radio.isChipConnected() ? 1 : 0);
  Serial.println("R4_TX_READY");
}

void loop() {
  heartbeat();
  const uint32_t now = millis();
  if (now - lastSend < 2000) return;
  lastSend = now;
  if (!radioReady) {
    Serial.println("R4_TX_SKIPPED radio_not_ready");
    return;
  }
  char payload[PACKET_SIZE] = {};
  snprintf(payload, sizeof(payload), "PURIK TEST %04lu",
           static_cast<unsigned long>(seq++ % 10000UL));
  Serial.print("R4_BEFORE_TX seq=");
  Serial.println(seq - 1);
  bool ok = radio.write(payload, sizeof(payload));
  sent++;
  if (ok) acked++;
  Serial.print("R4_TX text=\"");
  Serial.print(payload);
  Serial.print("\" ack=");
  Serial.print(ok ? 1 : 0);
  Serial.print(" sent=");
  Serial.print(sent);
  Serial.print(" acked=");
  Serial.println(acked);
}
