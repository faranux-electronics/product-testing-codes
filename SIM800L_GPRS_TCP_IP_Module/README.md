# SIM800L Module Testing Guide

Test the SIM800L GSM/GPRS module using a USB-to-TTL adapter and AT commands. No microcontroller sketch is required for this initial test.

## Equipment

- SIM800L module and compatible GSM antenna
- Active SIM with SMS credit and access to a 2G GSM network
- Regulated 4.0 V power supply capable of supplying 2 A bursts
- USB-to-TTL serial adapter and suitable UART level shifting
- Short power wires; optional 470–1000 µF capacitor rated at least 6.3 V
- Computer with a serial terminal

## 1. Power and preparation

1. With power disconnected, insert the SIM and attach the antenna.
2. Set and measure the external supply at **4.0 V** before connecting it.
3. Connect supply positive to VCC and negative to GND.
4. Keep power wires short. If needed, fit the capacitor close to the module between VCC and GND, observing polarity.

**Do not apply 5 V directly to the VCC of the small bare SIM800L board described on the product page. Do not power it from an Arduino's 3.3 V pin or the USB-to-TTL adapter.** Some other SIM800L carrier boards have regulators; follow the specifications of your exact board.

The module can draw approximately 2 A during transmit bursts. A weak supply can cause resets even when its unloaded voltage looks correct.

## 2. Serial wiring

| SIM800L pin | Connect to |
|---|---|
| VCC | External regulated 4.0 V supply positive |
| GND | Supply negative and USB-to-TTL GND |
| TXD | USB-to-TTL RX, with level translation if required by the adapter |
| RXD | USB-to-TTL TX through suitable level translation to the module's approximately 2.8 V logic |

Leave the USB-to-TTL adapter's power pin disconnected. Use a TTL UART adapter, not an RS-232 interface. Do not assume that 3.3 V or 5 V adapter TX is safe for the module's RXD.

If the board does not start when powered, check its power-key/startup instructions. Do not randomly short pins.

## 3. Open a serial terminal

1. Select the USB adapter's COM port.
2. Start with **9600 baud, 8 data bits, no parity, 1 stop bit (8N1)** and no hardware flow control.
3. Set command line endings to **CR** or **CR+LF**.
4. Send uppercase `AT` a few times, allowing time for startup.
5. Expect `OK`. If there is no response, check wiring and try 115200 baud; an existing fixed baud setting may differ.

## 4. Basic checks

Send each command separately and wait for its response.

| Command | Expected result / interpretation |
|---|---|
| `AT` | `OK`: UART communication works |
| `ATI` | Module identification followed by `OK` |
| `AT+CPIN?` | `+CPIN: READY`: SIM is ready; `SIM PIN` means a PIN is required |
| `AT+CSQ` | `+CSQ: <rssi>,<ber>`: RSSI 0–31 is the signal reading; 99 means unknown/unavailable |
| `AT+CREG?` | The registration status (second number) should be 1 for home network or 5 for roaming |
| `AT+COPS?` | Reports the selected network operator when available |

Allow time for network registration. For `AT+CREG?`, status 2 means searching and 3 means registration denied. SIM800L supports **2G GSM/GPRS**, so a SIM working in a 4G phone does not by itself prove compatibility.

## 5. Send an SMS

SMS sending may consume credit. Replace the example with a phone number you control.

Send:

```text
AT+CMGF=1
```

After `OK`, send:

```text
AT+CMGS="+250XXXXXXXXX"
```

Wait for the `>` prompt, then enter:

```text
SIM800L test successful
```

Send the actual **Ctrl+Z character (ASCII 26 / hexadecimal 1A)** to submit. Typing the words `Ctrl+Z` does not work. Use a terminal that supports sending control characters; some serial monitors do not.

Success normally returns:

```text
+CMGS: <message reference>
OK
```

Confirm the receiving phone gets the message. SMS success verifies basic module operation, SIM access and network transmission; it does not verify internet/GPRS connectivity.

## 6. Troubleshooting

| Symptom | Check |
|---|---|
| No response to `AT` | Module startup, crossed TX/RX, common ground, logic levels, baud rate and carriage return |
| Garbled characters | Baud rate, grounding and serial signal integrity |
| Repeated restarts | Supply voltage during transmission, current capability, short wires and local capacitor |
| SIM not ready | Power off, reseat SIM, check orientation and SIM PIN status |
| Searching continuously | Antenna, coverage, SIM provisioning and local 2G availability |
| Registration denied | SIM/account restrictions, operator support and roaming permissions |
| SMS error | Registration, credit, recipient format and the exact `+CMS ERROR` response |

## Test record

```text
Supply voltage:
USB-to-TTL model / logic levels:
Serial baud rate:
AT response:
ATI response:
AT+CPIN? response:
AT+CSQ response:
AT+CREG? response:
AT+COPS? response:
SMS result:
```

## References

- [Faranux SIM800L product page](https://www.faranux.com/product/sim800l-gprs-tcp-ip-module/)
- [SIMCom SIM800L hardware design manual](https://simcom.ee/documents/SIM800L/SIM800L%28MT6261%29_Hardware%20Design_V1.01.pdf)

For an ESP32 or Arduino test, use a serial bridge sketch and appropriate UART level translation; keep the SIM800L on its separate power supply with a common ground.
