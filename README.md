# TRM-01 Television Remote Mocker

A simple Arduino-based device that **captures** an IR remote signal and **replays** it on button press.

---

## Hardware

| Component | Part | Pin |
|---|---|---|
| Microcontroller | Arduino Nano (ATmega328) | — |
| IR Receiver | TSOP1738 | D2 |
| IR LED | Any 940nm IR LED | D3 (via NPN transistor) |
| Transistor | 2N2222 or BC547 | — |
| Button | Tactile push button | D4 |
| Capacitor | 100µF electrolytic | TSOP VCC/GND |
| Resistors | 100Ω x2 | LED + base |
| Power | 9V DC adapter or 3.7V LiPo + boost converter | — |

---

## Wiring

### TSOP1738 
```
LEFT  = OUT → D2
MID   = GND → GND
RIGHT = VCC → 5V
```
> Add a 100µF capacitor between VCC and GND at the TSOP legs to filter noise.

### IR LED + Transistor (2N2222)
```
E   B   C
|   |   |
GND D3  IR LED −
    │
  [100Ω]

IR LED + → [100Ω] → 5V
```

### Button
```
Leg 1 → D4
Leg 2 → GND
```
No resistor needed — uses `INPUT_PULLUP`.

> Optional: Add OLED display (e.g. SSD1306) for visual feedback — connect via I2C (A4=SDA, A5=SCL).
---

## Power Options

### Wall adapter
- 9V DC center-positive barrel jack (5.5x2.1mm) → Arduino VIN

### Battery (portable)
- Flat 3.7V LiPo (15000mAh)
- TP4056 (Type-C) module for charging
- MT3608 boost converter → steps up 3.7V to 5V
- Chain: `USB-C → TP4056 → LiPo → MT3608 → Arduino 5V`

> Adjust MT3608 trimmer to exactly 5.0V before connecting Arduino. You can check voltage with multimeter.

---

## Libraries

```bash
arduino-cli lib install "IRremote"
arduino-cli lib install "Adafruit SSD1306"   # optional, for OLED
arduino-cli lib install "Adafruit GFX Library" # optional, for OLED
```

---

## Compile & Upload

```bash
# Compile
arduino-cli compile --fqbn arduino:avr:uno your_sketch

# Upload
arduino-cli upload -p /dev/ttyUSB0 --fqbn arduino:avr:uno your_sketch

# Monitor serial output
arduino-cli monitor -p /dev/ttyUSB0 --config baudrate=9600
```

---

## How It Works

1. Point any IR remote at the TSOP1738 and press a button
2. The signal is decoded and stored in memory
3. Press the button on the device to retransmit the stored signal
4. The IR LED fires through the transistor at full power toward the target device

---

## Range

| Setup | Range |
|---|---|
| 1x IR LED, no transistor | ~3–5m |
| 1x IR LED + transistor | ~6–10m |
| 3x IR LEDs + transistor | ~10–15m |

> Keep the front of the 3D printed enclosure open — opaque plastic blocks IR significantly.
