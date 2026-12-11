#include <SPI.h>
#include <LoRa.h>

const long LORA_FREQUENCY = 433E6;

void setup() {
  Serial.begin(9600);
  while (!Serial);

  Serial.println("LoRa Sender");

  // NSS/CS, RESET, and DIO0 pins for an Arduino Uno or classic Nano.
  LoRa.setPins(10, 9, 2);

  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println("Starting LoRa failed!");
    while (true);
  }
}

void loop() {
  Serial.println("Sending packet...");

  LoRa.beginPacket();
  LoRa.print("Hello World");
  LoRa.endPacket();

  delay(1000);
}
