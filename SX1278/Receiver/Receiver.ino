#include <SPI.h>
#include <LoRa.h>

const long LORA_FREQUENCY = 433E6;

void setup() {
  Serial.begin(9600);
  while (!Serial);

  Serial.println("LoRa Receiver");

  // NSS/CS, RESET, and DIO0 pins for an Arduino Uno or classic Nano.
  LoRa.setPins(10, 9, 2);

  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println("Starting LoRa failed!");
    while (true);
  }
}

void loop() {
  const int packetSize = LoRa.parsePacket();
  if (packetSize) {
    Serial.print("Received packet: ");

    while (LoRa.available()) {
      Serial.write(LoRa.read());
    }

    Serial.print(" with RSSI ");
    Serial.println(LoRa.packetRssi());
  }
}
