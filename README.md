# Laboratory Activity 8: Wired Communication (UART, I²C, and SPI)

## Objective
Verify the three primary wired communication interfaces on an **ESP32-WROOM-32 (ESP-32D)** board—**UART (`Serial2`)**, **I²C (`Wire`)**, and **SPI (`VSPI`)**—using loopback tests, an I²C peripheral address scan (`2004A` 20x4 LCD with `HW-61` PCF8574 backpack), and baud-rate synchronization experiments.

---

## Pin Assignment Table

| Signal | GPIO Used | Connection / Role |
| :--- | :--- | :--- |
| **UART TX** | `GPIO 17` | Jumpered to `GPIO 16` (`UART RX`) for loopback |
| **UART RX** | `GPIO 16` | Jumpered from `GPIO 17` (`UART TX`) for loopback |
| **I²C SDA** | `GPIO 21` | Connected to `SDA` on `HW-61` I²C backpack (Yellow wire) |
| **I²C SCL** | `GPIO 22` | Connected to `SCL` on `HW-61` I²C backpack (Orange wire) |
| **SPI SCK** | `GPIO 18` | Left unconnected (clock output driven by SPI peripheral) |
| **SPI MOSI** | `GPIO 23` | Jumpered to `GPIO 19` (`SPI MISO`) for loopback |
| **SPI MISO** | `GPIO 19` | Jumpered from `GPIO 23` (`SPI MOSI`) for loopback |
| **SPI CS** | `GPIO 4` | Left unconnected (avoids strapping pin `GPIO 5`) |

* **I²C Module Power:** `HW-61` backpack `VCC` connected to `3V3` (upper-left terminal, Black wire) and `GND` connected to `GND` (lower-left terminal, White wire).

---

## Wiring Diagram

```text
             ESP32-WROOM-32 (ESP-32D on Breakout Board)
                 +----------------------------------+
   (Black) <-----| 3V3  [o]                [o] GND  | (Unconnected)
                 | EN   [o]                [o] 23   |---[MOSI]---+ (SPI Loopback)
                 | 36   [o]                [o] 22   |---[SCL]-----> (Orange)
                 | 39   [o]                [o] 1    |            |
                 | 34   [o]                [o] 3    |            |
                 | 35   [o]                [o] 21   |---[SDA]-----> (Yellow)
                 | 32   [o]                [o] GND  |            |
                 | 33   [o]                [o] 19   |<--[MISO]---+
                 | 25   [o]                [o] 18   |---[SCK] (Open)
                 | 26   [o]                [o] 5    |
                 | 27   [o]                [o] 17   |---[TX2]----+ (UART Loopback)
                 | 14   [o]                [o] 16   |<--[RX2]----+
                 | 12   [o]                [o] 4    |---[CS]  (Open)
   (White) <-----| GND  [o]                [o] 2    |
                 | 13   [o]                [o] 15   |
                 +----------------------------------+

               2004A 20x4 LCD + HW-61 I2C Backpack
               +-----------------------------------+
               |  [SCL]   [SDA]   [VCC]   [GND]    |
               +-----------------------------------+
                    ^       ^       ^       ^
                 Orange  Yellow   Black   White
                (GPIO22)(GPIO21)  (3V3)   (GND)

```
## Expected vs. Observed Results Table

| Test | Expected | Observed |
| :--- | :--- | :--- |
| **UART with jumper** | Serial Monitor prints `PING` once per second as `TX2` (`GPIO 17`) loops directly into `RX2` (`GPIO 16`). | `PING` echoed cleanly once per second in the Serial Monitor. |
| **UART without jumper** | `PING` echoes stop because `RX2` (`GPIO 16`) receives no incoming signal. | `PING` output stopped immediately when the `GPIO 17`–`GPIO 16` jumper was removed. |
| **I²C with module** | Serial Monitor prints `Found device at 0x27` (or `0x3F`), matching the `HW-61` PCF8574 I²C backpack. | Printed `Found device at 0x27` immediately upon startup scan. |
| **I²C without module** | Serial Monitor prints `No I2C devices found` after scanning `0x01` through `0x7E`. | Printed `No I2C devices found` after scanning `0x01` through `0x7E`. |
| **SPI with jumper** | Serial Monitor prints `Sent 0xA5, received 0xA5` once per second as `MOSI` (`GPIO 23`) loops into `MISO` (`GPIO 19`). | Printed `Sent 0xA5, received 0xA5` once per second. |
| **SPI without jumper** | Serial Monitor prints `Sent 0xA5, received 0x00` (or `0xFF`), differing from `0xA5` when `MISO` is open. | Immediately switched to `Sent 0xA5, received 0x00` once the `GPIO 23`–`GPIO 19` jumper was disconnected. |
| **Sketch at 9600, monitor at 115200** | Serial Monitor displays garbled characters/symbols due to the baud-rate clock mismatch between `9600` and `115200`. | No readable characters appeared—only timestamps followed by `->` and blank lines, and the Serial Monitor app became laggy/unresponsive due to continuous framing errors. |
| **Sketch at 9600, monitor at 9600** | Serial Monitor prints clean, readable `PING` messages once per second once both baud rates match at `9600`. | Clean `PING` messages resumed once per second and the Serial Monitor immediately became smooth and responsive again. |

---
## Serial Monitor Outputs

### 1. UART Loopback (`uart_loopback`)

**With `GPIO 17` (`TX`) ↔ `GPIO 16` (`RX`) Jumper Connected (`115200` baud):**
```text
[UART_LOOPBACK] Started at 9600 baud (8N1).
PING
PING
PING
```

**With Jumper Removed (`115200` baud):**
No `PING` messages are received or printed once the `GPIO 17`–`GPIO 16` loopback jumper is disconnected.
```text
[UART_LOOPBACK] Started at 9600 baud (8N1).
```

**Baud-Rate Mismatch Test (`Serial.begin(9600)` in Sketch, `115200` baud in Monitor):**
No readable characters are displayed—only timestamp prefixes (`HH:MM:SS.mmm -> `) with blank payloads appear, accompanied by Serial Monitor lag caused by continuous framing errors.
```text
22:25:10.104 -> 
22:25:11.104 -> 
22:25:12.105 -> 
```

**Baud-Rate Matched Test (`Serial.begin(9600)` in Sketch, `9600` baud in Monitor):**
Readable `PING` output resumes at one-second intervals and Serial Monitor responsiveness returns to normal once both baud rates match.
```text
22:26:01.210 -> PING
22:26:02.210 -> PING
22:26:03.211 -> PING
```

---

### 2. I²C Scanner (`i2c_scanner`)

**With `2004A` + `HW-61` Module Connected:**
```text
22:30:45.224 -> [I2C_SCANNER] Scanning I2C bus (0x01 to 0x7E)...
22:30:45.224 -> Found device at 0x27
```

**Without I²C Module:**
```text
22:31:30.462 -> [I2C_SCANNER] Scanning I2C bus (0x01 to 0x7E)...
22:31:36.698 -> No I2C devices found
```

---

### 3. SPI Loopback (`spi_loopback`)

**With `GPIO 23` (`MOSI`) ↔ `GPIO 19` (`MISO`) Jumper Connected:**
```text
22:36:19.916 -> Sent 0xA5, received 0xA5
22:36:20.911 -> Sent 0xA5, received 0xA5
22:36:21.900 -> Sent 0xA5, received 0xA5
22:36:22.900 -> Sent 0xA5, received 0xA5
```

**With Jumper Disconnected:**
```text
22:36:23.900 -> Sent 0xA5, received 0x00
22:36:24.901 -> Sent 0xA5, received 0x00
22:36:25.902 -> Sent 0xA5, received 0x00
22:36:26.900 -> Sent 0xA5, received 0x00
```

---

## Questions

1. **Why does UART need both sides to use the same baud rate, while SPI uses a clock line?**  
   UART is asynchronous and has no shared clock wire, so both the transmitter and receiver rely on independent internal timers running at the exact same agreed baud rate to sample each incoming bit at the right moment. SPI is synchronous and includes a dedicated clock line (`SCK`) driven by the master, which explicitly tells the slave when to sample and shift every bit regardless of speed variations.

2. **Why can two devices with the same address not share one I²C bus?**  
   When the master broadcasts a 7-bit address on the shared I²C bus, both devices with that address respond and pull the open-drain `SDA` line low simultaneously during acknowledgment and data reads. This causes bus contention and corrupted data because the master cannot distinguish or isolate which device is transmitting.

3. **Why is CS set HIGH between SPI transfers?**  
   Chip Select (`CS`) is active-low, so pulling it `HIGH` deselects the peripheral device, puts its `MISO` output into a high-impedance state so other devices can share the bus, and signals the end of a transaction frame so the slave resets its internal bit counter for the next transfer.

