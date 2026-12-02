# Purik RF24 reference-based bench test - 2026-11-27

## Objective
Recheck wireless communication between Uno R4 WiFi transmitter and dedicated Uno Q ground-station receiver based on the CircuitDigest Arduino/nRF24L01 tutorial (https://circuitdigest.com/microcontroller-projects/interfacing-nRF24L01-with-arduino-uno). This is a simple link test, not GNSS telemetry.

## Setup
- Desktop Commander on Windows test laptop online; R4 COM3, Uno Q COM10 and ADB serial [device ID omitted].
- Only an nRF24L01 radio plus power adapter on each Arduino; user independently measured D7-to-CE continuity near zero ohms on both radios.
- Retained wiring: CE D7; CSN D8; MOSI D11; MISO D12; SCK D13.
- R4: RF24 library, address "00001", channel 76, 1 Mbps, PA_LOW, 16-byte fixed-length zero-padded text packets, auto ACK, 2-second interval.
- Q: native raw-SPI NRF24 driver mirroring tutorial receiver configuration; 5-byte "00001" RX pipe 1, channel 76, 1 Mbps, PA_LOW, 16-byte payload, 2-byte CRC, auto ACK pipe 1.
- R4 source: r4-sensor-node/src/radio_reference_main.cpp and platformio-radio-reference.ini.
- Q source: uno-q-ground-station/mcu/purik_radio_reference_rx.ino. Original installed Q sketch backed up locally as purik_radio_receiver_installed_backup_20261127.ino.

## Execution and results
- R4 compiled and uploaded with PlatformIO successfully.
- Q native sketch compiled and restarted successfully through arduino-app-cli.
- R4 serial observed TX PURIK 4 through TX PURIK 10, all ACK=0 (0 acknowledged / 7 sampled).
- Q monitor observed repeated RX_WAIT CFG=F RFSET=2 CH=76 PWSIZE=16 FIFO=11 STATUS=E; no RX TEXT messages.
- RESULT: FAIL - no received packets, unchanged from preceding 23-byte/250 kbps test.
- Interpretation: simplifying the data packet and using tutorial RF settings did not solve the link failure. Does not isolate TX vs RX radio, CE voltage/timing, RF power integrity, or pin-header alignment.

## Next
- Before additional firmware changes, verify CE pin voltage/high level on each actual radio adapter during operation (only measure when configured as voltage, never ohms on powered hardware).
- Check radio supply at module VCC-to-GND under operation and confirm adapter signal-level compatibility; antennas must be securely attached on PA/LNA units.
- Consider swapping a spare radio/adapter on one side at a time; then inspect live RF24 TX diagnostics.
- The original Purik test files were preserved; the simplified reference test is currently loaded on both boards.
