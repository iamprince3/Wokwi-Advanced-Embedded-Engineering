# Intelligent Event Data Logger

## Purpose
Industrial event records are useful only if their order, count and integrity are trustworthy. This educational ESP32 application models a local journal with a bounded input queue and native SPI storage rather than claiming a deployed industrial historian.

## Physical scope
Wokwi virtual hardware only; no physical equipment, real event sensor, external network or mains connection. The default timeline uses a persistent sequence number, boot generation and controller uptime. It has no calendar-time claim; a DS1307 is an optional learning extension, not an implemented dependency.

## Setup and pin allocation
Use a new private ESP32 project. Copy **sketch.ino** and **diagram.json** exactly, then start simulation. The WiFi network is unused. Arduino-ESP32 supplies SPI and SD libraries; no third-party libraries are required.

| Signal | ESP32 | Device pin | Role |
|---|---:|---|---|
| SCK | 18 | microSD SCK | SPI clock |
| MISO | 19 | microSD DO | card → controller |
| MOSI | 23 | microSD DI | controller → card |
| CS | 5 | microSD CS | select card |
| VCC/GND | 3V3/GND | microSD VCC/GND | virtual supply |
| Event button | 25 | active-low contact | debounced button |
| Commit LED | 26 | 330 Ω → anode | brief confirmed commit |
| Fault LED | 27 | 330 Ω → anode | latched integrity/storage fault |
| UART | TX/RX | serial monitor | 115200 bps |

The simulator starts with a virtual FAT16 SD card. On real hardware use a suitable 3.3V card interface, verified voltage compatibility and proper electrical design; this is not a hardware commissioning guide.

## Architecture and evidence model
    Event button / serial fixture
                 │ 35 ms debounce, finite queue
                 ▼
         8-entry FIFO (drop newest)
                 │ 150 ms periodic drain
                 ▼
        Record encoding + CRC32
                 │ SPI, 4 MHz
                 ▼
       /events.csv append/flush/close
                 │ reopen, parse and verify whole chain
                 ▼
     Confirmed count, generation, fault LED + serial

Record schema:
`seq,boot,uptime_ms,code,signed_value,CRC32` plus LF. CRC32 is IEEE reflected polynomial 0xEDB88320, computed over exact prefix bytes, hexadecimal uppercase eight digits. This detects corruption, not malicious tampering. A candidate record must meet all chronology rules: sequence increments by one; each new boot record increases generation by one; same-generation uptime never decreases; event codes and value constraints are checked. Partial lines or corrupt records latch a fault and remain untouched. Records stop at 512, so no automatic erase or unbounded growth.

| Code | Meaning |
|---:|---|
| 1 | Boot generation marker |
| 2 | Debounced rising button press |
| 3 | Controlled synthetic fixture |
| 4 | Overflow summary; number of dropped newest events |

## Operator commands
Serial Monitor newline setting is LF. Enter E, B, V, S or R (case insensitive).
- **E:** enqueue synthetic value 42.
- **B:** enqueue twelve events without draining inside the burst; with empty queue, first eight retained, four dropped, followed by one overflow aggregate after retained events are stored.
- **V:** drain, reopen, parse CRC and chronology, print all records and count.
- **S:** display queue, drops, health and committed count.
- **R:** drain and close storage, then ESP.restart(); next boot scans existing card and writes a new generation. This is a controlled firmware reset, not power-loss recovery.

## Persistence boundaries
A successful close/reopen verifies data while the simulated card exists. Wokwi web creates a card filesystem when a new simulation starts; cross-session preservation is **not guaranteed**. Wokwi CLI/VS Code supports explicit SD writeback when properly configured; this packet does not require a paid binary card upload, nor claim writeback testing. An abrupt reset, actual media wear, power interruption, filesystem corruption and long-term uptime rollover are outside the qualified scope. The logger stops on detected corruption rather than automatically deleting or truncating evidence.

## Test plan
| ID | Scenario | Expected | Native evidence |
|---|---|---|---|
| L01 | Start clean virtual card | READY, BOOT commit sequence1 generation1 | PASS — commit 1, generation 1 |
| L02 | E then V | value42 record and VERIFY PASS | PASS — TEST_EVENT value 42 and verified chain |
| L03 | Held physical event button | one code2 record per press, wait release | PASS — one code 2 in observed held press |
| L04 | B with empty FIFO, V | eight test records values 0–7, four drops, one overflow code4 value4, contiguous seq | PARTIAL — occupied FIFO: seven burst retained, five drops, overflow 5; empty FIFO host only |
| L05 | S | queue0 after drain, cumulative session drop count | Not run as standalone S command |
| L06 | R | controlled reboot; if virtual card preserved, prior records remain, boot increases and seq continues | PASS — SW_CPU_RESET, sequence12 boot2 |
| L07 | V after reset | CRC and chronology pass; explicitly record actual card behavior | PASS — 12 records, 2 boot generations, independent CRC verified |
| L08 | corrupt canonical record | host decoder rejects; virtual card injection requires separate controlled fixture | Host core checked |
| L09 | reach 512 records | host chain rejects additional accepted record; actual full SD run not performed | Host core checked |

Host reference checks are **not** Wokwi runtime: run `g++ -std=c++11 -Wall -Wextra -Werror -DHOST_TEST -x c++ sketch.ino -o logger_test && ./logger_test`. The supplied host execution log records the actual run, not firmware compile.

## Learning exercise
1. Explain why flush + close differs from memory queue retention.
2. Calculate the checksum of the published prefix and flip a byte; inspect rejection.
3. Compare drop-newest vs drop-oldest for chronological event integrity.
4. Introduce a known virtual SD fixture in a supported writeback environment and demonstrate recovery without overwriting original files.
5. Add DS1307 separately via I2C SDA 21/SCL 22 using the official RTC model; distinguish calendar UTC from controller uptime. Actual hardware voltage-level compatibility must be designed separately.

## Official references
- [Wokwi microSD reference](https://docs.wokwi.com/parts/wokwi-microsd-card)
- [ESP32 simulation](https://docs.wokwi.com/guides/esp32)
- [Diagram schema](https://docs.wokwi.com/diagram-format)
- [Pushbutton](https://docs.wokwi.com/parts/wokwi-pushbutton)
- [DS1307 optional extension](https://docs.wokwi.com/parts/wokwi-ds1307)
- [SD writeback configuration](https://docs.wokwi.com/vscode/project-config)

## Verified native run
Actual Wokwi SD session: initial compile failed Arduino auto-prototyping Chain; added forward declarations, then successful native compile and run. Verified 11 rows before soft restart and 12 after restart with prior history intact. The button was queued at burst arrival, so 5 drops rather than the 4 expected for an empty FIFO. Transcript and independent verification supplied. New simulation/power-loss persistence remains untested.
