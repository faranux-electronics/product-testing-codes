# SX1278 / Ra-02 LoRa 433 MHz

This folder contains a basic LoRa sender and receiver for the 433 MHz SX1278 or Ai-Thinker Ra-02 module. Use two Arduino boards, each connected to its own LoRa module. The sender transmits `Hello World` once per second; the receiver prints each packet and its RSSI to the Serial Monitor.

The examples use the [LoRa library by Sandeep Mistry](https://github.com/sandeepmistry/arduino-LoRa).

## Files

```text
SX1278/
├── Sender/Sender.ino
├── Receiver/Receiver.ino
└── README.md
```

## Wiring: Ra-02 to Arduino Uno or classic Nano

Make these connections on **both** Arduino setups:

| Ra-02 / SX1278 pin | Arduino Uno/Nano pin |
| --- | --- |
| VCC / 3.3V | Regulated 3.3V |
| **Both GND pins beside the 3.3V pin** | **GND** (connect both to ground) |
| SCK | D13 |
| MISO | D12 |
| MOSI | D11 |
| NSS / CS | D10 |
| RESET | D9 |
| DIO0 | D2 |
| ANT | 433 MHz antenna |

> **Pay close attention to the power pins:** on the Ra-02, the two GND pins beside the 3.3V pin are both ground. Connect **both** to Arduino GND (or to the same ground rail). Do not mistake either GND pin for 3.3V.

The SX1278 is a 3.3V device. Connect VCC to a stable 3.3V supply, **never 5V**. The signal pins use 3.3V logic too; when using a 5V Uno/Nano, use level shifting for the Arduino-to-module signals (SCK, MOSI, NSS, and RESET). Make sure the 3.3V supply can handle the module's transmit current. Connect a suitable 433 MHz antenna before transmitting.

The pin numbers above are for an Uno or classic Nano. Other boards may use different hardware SPI pins and logic voltage; check the board pinout and adjust the `LoRa.setPins(10, 9, 2)` call if needed. The sender and receiver must use the same frequency.

## Install and run

1. In Arduino IDE, open **Tools → Manage Libraries**.
2. Search for **LoRa** and install **LoRa by Sandeep Mistry**.
3. Connect the sender Arduino, open `Sender/Sender.ino`, select the board and port, and upload it.
4. Connect the receiver Arduino, open `Receiver/Receiver.ino`, select the board and port, and upload it.
5. Open the receiver's Serial Monitor at **9600 baud**. You should see `Hello World` and the received signal's RSSI.

The product reference lists the Ra-02 as a 433 MHz SPI module and provides the Uno/Nano pin mapping used here: [Faranux SX1278 / Ra-02 product page](https://www.faranux.com/product/lora-sx1278-and-ra-02-modules-433mhz-10km-with-antenna-com44-r17/).
