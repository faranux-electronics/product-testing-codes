# PN532 NFC / RFID Reader Module (13.56 MHz)

**Faranux Electronics | SKU: NRD03873**

[Product page](https://www.faranux.com/product/pn532-nfc-precise-rfid-ic-card-reader-module-13-56mhz-arduino-raspberry-pi/)

## Overview

The PN532 module reads compatible 13.56 MHz contactless cards and tags. It has an integrated antenna and supports SPI, I²C and high-speed UART (HSU). This guide demonstrates a read-only test using Arduino and the SPI interface.

## Specifications

| Parameter | Value |
| --- | --- |
| Controller | NXP PN532 |
| Frequency | 13.56 MHz |
| Supply input | 5 V (board pin marked 5V) |
| Interfaces | SPI, I²C, UART |
| Card standards | ISO/IEC 14443 Type A and Type B; library support varies |
| Typical test distance | Up to approximately 3 cm, depending on tag and surroundings |
| Antenna | Integrated PCB antenna |

The module does not read 125 kHz RFID tags. The sketch below tests ISO14443A tags only.

## Package contents

- PN532 NFC module
- 13.56 MHz RFID smart card
- 13.56 MHz RFID key fob

## Pinout

The following labels match the SET0/SET1 board layout. Verify the silkscreen on your module before wiring.

| Pin on module | SPI function | I²C function | UART function |
| --- | --- | --- | --- |
| SCK | Clock | — | — |
| MI | MISO (module output) | — | — |
| MO/SDA/TX | MOSI (module input) | SDA | TX (module output) |
| NSS/SCL/RX | Chip select, active low | SCL | RX (module input) |
| IRQ | Interrupt output | Interrupt output | Interrupt output |
| RST# | Active-low reset input | Reset input | Reset input |
| GND | Ground | Ground | Ground |
| 5V | Power input | Power input | Power input |

## Interface selection

Disconnect all power before changing the switches. Select the interface, then reconnect power.

| Mode | SET0 | SET1 |
| --- | --- | --- |
| UART / HSU | L (0) | L (0) |
| I²C / IIC | H (1) | L (0) |
| SPI | L (0) | H (1) |

Do not use the H/H combination. Follow the L/H markings on the board rather than assuming the physical direction of each switch.

## 1. Test with Arduino Uno (SPI)

### Required items

- Arduino Uno R3 or compatible board
- PN532 module and compatible test card or key fob
- Jumper wires and USB cable
- Suitable SPI logic-level translation if 5 V logic compatibility is not confirmed for your exact module

### Wiring

Set **SET0 = L, SET1 = H**.

| PN532 | Arduino Uno R3 |
| --- | --- |
| 5V | 5V |
| GND | GND |
| SCK | D13 |
| MI (MISO) | D12 |
| MO/SDA/TX (MOSI) | D11 |
| NSS/SCL/RX (SS) | D10 |
| IRQ | Not connected |
| RST# | Not connected |

> **Voltage caution:** The 5 V power input does not automatically mean every signal pin accepts 5 V. Verify the board's level-shifting circuitry or use suitable level translation for SPI. The PN532 itself operates with low-voltage logic. All grounds must be common.

### Install the Arduino library

1. Open Arduino IDE.
2. Go to **Sketch → Include Library → Manage Libraries**.
3. Search for **Adafruit PN532** and install it.
4. Install **Adafruit BusIO** when prompted.
5. Select your Arduino board and serial port under **Tools**.

### Arduino sketch: firmware and UID test

```cpp
#include <SPI.h>
#include <Adafruit_PN532.h>

constexpr uint8_t PN532_SS = 10;
Adafruit_PN532 nfc(PN532_SS);

void setup() {
  Serial.begin(115200);
  Serial.println(F("PN532 SPI test"));
  nfc.begin();

  uint32_t firmware = nfc.getFirmwareVersion();
  if (!firmware) {
    Serial.println(F("PN532 not detected. Check power, wiring and switches."));
    while (true) delay(1000);
  }

  Serial.print(F("Chip: PN5"));
  Serial.println((firmware >> 24) & 0xFF, HEX);
  Serial.print(F("Firmware: "));
  Serial.print((firmware >> 16) & 0xFF);
  Serial.print('.');
  Serial.println((firmware >> 8) & 0xFF);

  if (!nfc.SAMConfig()) {
    Serial.println(F("Reader configuration failed."));
    while (true) delay(1000);
  }
  nfc.setPassiveActivationRetries(0x05);
  Serial.println(F("Ready. Present your test card or key fob."));
}

void loop() {
  uint8_t uid[7] = {0};
  uint8_t uidLength = 0;

  if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 1000)) {
    Serial.print(F("UID: "));
    for (uint8_t i = 0; i < uidLength; i++) {
      if (uid[i] < 0x10) Serial.print('0');
      Serial.print(uid[i], HEX);
      if (i + 1 < uidLength) Serial.print(':');
    }
    Serial.println();
    delay(1000);
  }
}
```

### Expected result

Upload the sketch, open Serial Monitor at **115200 baud**, then bring the supplied card or key fob close to the antenna.

```text
PN532 SPI test
Chip: PN532
Firmware: 1.6
Ready. Present your test card or key fob.
UID: 04:A1:B2:C3
```

Firmware version and UID are examples; actual values will differ. A stationary card may be detected repeatedly. This test does not modify card contents.

## 2. Other interfaces

### I²C (Arduino Uno)

Set SET0 = H and SET1 = L. Connect 5V and GND as above; connect SDA to A4, SCL to A5, IRQ to D2 and RST# to D3, using appropriate logic levels. With the Adafruit library, replace the SPI constructor with `Adafruit_PN532 nfc(2, 3);` and include `Wire.h`. The usual 7-bit I²C address is `0x24`.

### UART (HSU)

Set SET0 = L and SET1 = L. Connect module TX to controller RX and module RX to controller TX, with common ground and suitable signal levels. Use a board with a spare hardware serial port (such as Arduino Mega or ESP32) and a PN532 library supporting HSU. The default HSU baud rate is typically 115200.

## 3. Troubleshooting

| Problem | Recommended action |
| --- | --- |
| Module not detected | Confirm SPI selection, wiring, common ground and power; power-cycle after switch changes. |
| No card detected | Use a known working 13.56 MHz ISO14443A tag; hold it close to the antenna and away from metal. |
| Compilation error | Verify Adafruit PN532 and Adafruit BusIO are installed. |
| Garbled serial text | Set Serial Monitor to 115200 baud. |
| Board LED off | Verify supply and polarity; LED behavior alone does not prove the board is functional. |
| Regulator becomes hot | Disconnect power immediately and follow the checks below. |

### Power-only test and overheating (662K regulator)

1. Disconnect all signal wires and power.
2. Inspect the board for solder bridges, damaged parts and reversed connections.
3. With power disconnected, measure resistance between 5V and GND. A brief continuity beep caused by charging capacitors can be normal; persistent near-zero resistance is suspicious.
4. If no obvious short is present, use a regulated 5 V supply with current limiting for a brief power-only test. Do not keep powering a board that heats rapidly or draws abnormal current.
5. Identify the exact regulator before measuring its pins. The `662K` marking is commonly associated with a 3.3 V LDO, but markings alone do not guarantee its pinout. With the part identified, verify input and output voltages against its datasheet.

If the regulator overheats with only 5V and GND connected, the cause is more likely a hardware fault, wrong supply, or excessive load than Arduino code. A short on the regulator's output or a damaged regulator are possible causes. Do not bridge its pins, bypass it, or change the interface switches while powered. Replace or return a confirmed defective module.

## Applications

- Educational NFC experiments
- Tag identification and inventory prototypes
- Attendance prototypes using authorized test tags
- Embedded systems and IoT projects

Card UIDs alone are not secure authentication credentials; use appropriate authentication for production systems.

## References

- [Faranux Electronics product listing](https://www.faranux.com/product/pn532-nfc-precise-rfid-ic-card-reader-module-13-56mhz-arduino-raspberry-pi/)
- [ITEAD PN532 module hardware manual](https://www.optimusdigital.ro/index.php?controller=attachment&id_attachment=561)
- [Adafruit PN532 Arduino library](https://github.com/adafruit/Adafruit-PN532)
- [NXP PN532 product information](https://www.nxp.com/products/rfid-nfc/nfc-hf/nfc-readers/near-field-communication-nfc-controller:PN532)

---

**Faranux Electronics** · [www.faranux.com](https://www.faranux.com) · Kigali, Rwanda
