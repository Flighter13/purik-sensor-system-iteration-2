#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>

// Identical RF24 settings on both Uno R4 WiFi boards.
// Radio adapters: CE=D7, CSN=D8, MOSI=D11, MISO=D12, SCK=D13.
// Module VCC must be regulated to 3.3V; regulator alone may not level-shift GPIO.
RF24 radio(7, 8);
static const uint8_t address[6] = "00001";
constexpr uint8_t LENGTH = 20;
constexpr uint8_t CHANNEL = 76;
uint32_t sent = 0, received = 0, acked = 0, lastHeart = 0, lastTx = 0;
bool okRadio = false;
bool led = false;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  delay(900);
#if defined(ROLE_RX)
  Serial.println("PURIK_R4_RX_BOOT_COM9");
#else
  Serial.println("PURIK_R4_TX_BOOT_COM3");
#endif
  Serial.println("BEFORE_RF24_BEGIN");
  okRadio = radio.begin();
  Serial.print("AFTER_RF24_BEGIN="); Serial.println(okRadio ? 1 : 0);
  if (!okRadio) return;
  radio.setChannel(CHANNEL);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MIN);
  radio.setCRCLength(RF24_CRC_16);
  radio.setPayloadSize(LENGTH);
  radio.setAutoAck(true);
  radio.setRetries(5, 15);
#if defined(ROLE_RX)
  radio.openReadingPipe(1, address);
  radio.startListening();
  Serial.println("RX_LISTENING");
#else
  radio.openWritingPipe(address);
  radio.stopListening();
  Serial.println("TX_READY");
#endif
  Serial.print("CONFIG chip="); Serial.print(radio.isChipConnected() ? 1 : 0);
  Serial.print(" channel="); Serial.print(radio.getChannel());
  Serial.print(" payload="); Serial.print(radio.getPayloadSize());
  Serial.print(" ce_d7="); Serial.println(digitalRead(7));
  radio.printDetails();
}

void loop() {
  uint32_t now = millis();
  if (now - lastHeart >= 1000) {
    lastHeart = now; led = !led;
    digitalWrite(LED_BUILTIN, led ? HIGH : LOW);
    Serial.print("HEART role=");
#if defined(ROLE_RX)
    Serial.print("RX");
#else
    Serial.print("TX");
#endif
    Serial.print(" uptime="); Serial.print(now);
    Serial.print(" radio="); Serial.print(okRadio ? 1 : 0);
    Serial.print(" sent="); Serial.print(sent);
    Serial.print(" acked="); Serial.print(acked);
    Serial.print(" received="); Serial.println(received);
  }
  if (!okRadio) return;
#if defined(ROLE_RX)
  static uint32_t lastDetails=0;
  if (now-lastDetails>=5000) {lastDetails=now; Serial.println("RX_DETAILS_BEGIN"); radio.printDetails(); Serial.print("D7_CE_READ="); Serial.println(digitalRead(7)); Serial.println("RX_DETAILS_END");}
#endif
#if defined(ROLE_RX)
  while (radio.available()) {
    char buffer[LENGTH+1] = {};
    radio.read(buffer, LENGTH);
    received++;
    Serial.print("RX_HEX n="); Serial.print(received); Serial.print(" bytes="); for (uint8_t i=0;i<LENGTH;i++){if ((uint8_t)buffer[i]<16) Serial.print("0"); Serial.print((uint8_t)buffer[i],HEX); Serial.print(" ");} Serial.println();
    Serial.print("RX_PACKET n="); Serial.print(received);
    Serial.print(" text=\""); Serial.print(buffer); Serial.println("\"");
  }
#else
  if (now - lastTx >= 2000) {
    lastTx = now;
    char buffer[LENGTH] = {};
    snprintf(buffer, sizeof(buffer), "PURIK TEST %04lu", (unsigned long)(sent % 10000UL));
    Serial.print("TX_BEFORE n="); Serial.println(sent);
    Serial.flush();
    bool success = radio.write(buffer, LENGTH);
    sent++;
    if(success) acked++;
    Serial.print("TX_AFTER ack="); Serial.print(success ? 1 : 0);
    Serial.print(" sent="); Serial.print(sent);
    Serial.print(" acked="); Serial.println(acked);
  }
#endif
}
