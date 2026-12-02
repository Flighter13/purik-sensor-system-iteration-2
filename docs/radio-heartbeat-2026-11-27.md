# NRF24 heartbeat test (2026-11-27)

Diagnostic baseline derived from the simple one-way RF24 send/receive arrangement in https://circuitdigest.com/microcontroller-projects/interfacing-nRF24L01-with-arduino-uno .

## Physical connections (both boards)

- CE -> D7
- CSN -> D8
- MOSI -> D11; MISO -> D12; SCK -> D13 (hardware SPI, verify UNO Q board pinout)
- GND -> common GND
- Regulated adapter supply -> verified adapter input; radio itself requires 3.3 V.
- No other sensors connected.

## Radio settings (both boards)
- Address "00001" (5 bytes, RX pipe 1 on Q, TX writing pipe on R4)
- RF channel 76, data rate 1 Mbps, 2-byte CRC, auto ACK on pipe 1
- Fixed 20-byte payload, low RF output power, transmission every 2 seconds

## Files
- R4: src/radio_heartbeat_main.cpp and platformio-heartbeat.ini
- Q: purik_radio_heartbeat_receiver.ino (raw SPI MCU sketch)
- These files are separate from the previous packet tests and do not replace their source.

## Steps / expected outputs
1. Flash R4 using PlatformIO:
   pio run -c platformio-heartbeat.ini -t upload --upload-port COM3
2. Observe R4 115200 serial with DTR enabled: R4_BOOT, R4_BEFORE_RF24_BEGIN, R4_AFTER_RF24_BEGIN, R4_TX_READY, repeating R4_HEARTBEAT and R4_TX messages.
3. Install Q sketch in the existing Uno Q radio receiver App sketch and start the App using arduino-app-cli. Back up original sketch before replacement.
4. Observe Uno Q MCU monitor: Q_BOOT, Q_BEFORE_SPI_BEGIN, Q_AFTER_SPI_BEGIN, Q_RX_READY, recurring Q_HEARTBEAT, Q_STATUS, Q_RX.
5. Expected successful transmission: R4_TX ack=1 and matching Q_RX text.
6. Failure diagnosis: No R4_BOOT indicates serial/program startup; R4_BEFORE_RF24_BEGIN with no AFTER indicates blocked library initialization; continuous ACK=0 and Q_RX absent indicates RF/CE/power/adapter/config issue; Q_STATUS register values show SPI response but do NOT prove CE electrically HIGH.

## Measured previous anomalies
- Earlier hardware readings while firmware ran: CE R4 ~4.8 V; CE Q ~0.002 V; both are suspicious relative to expected CE behavior.
- R4 serial produced zero lines after last tutorial-based firmware upload even though PlatformIO reported success.
- Q SPI reported plausible configuration with an empty receive FIFO.
- Previous tutorial-based files contained malformed quotation marks in R4_TX and Q_RX printing statements. New heartbeat files use valid quoted strings and build R4 successfully.

## Validation status
- R4 heartbeat sketch built successfully with PlatformIO RF24 1.6.2 on 2026-11-27.
- Q heartbeat sketch not yet compiled/uploaded or measured. Its compatibility must be verified when deployed.
- No new packet delivery has been claimed.
