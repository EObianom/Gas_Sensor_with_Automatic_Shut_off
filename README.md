# Gas Sensor with Automatic Shut-Off (MQ5)

A gas-leak monitoring and automatic shut-off system built around an **ATmega328P** microcontroller (16 MHz) and **two MQ5 gas sensors** for indoor (`I:`) and outdoor (`O:`) or multi-zone coverage. When either sensor reading exceeds an adjustable voltage threshold set via a potentiometer, the system sounds a buzzer alarm, displays a `DANGER` warning on a 16x2 LCD, and actuates a solenoid gas valve shut-off.

> **Safety Warning:** This project deals with **combustible/flammable gases** and **solenoid valve / mains-level power circuitry**. DIY gas sensors are not a substitute for certified commercial gas detectors, and source leaks (such as directly from a cylinder valve or regulator) may still escape before reaching a remote sensor. Always test safely in a well-ventilated area, keep gas cylinders outdoors away from occupied spaces, and verify proper electrical isolation and fuse protection.

---

## Project Status
- **Build Type:** Prototype
- **Author:** Dr. Ekenedirichukwu Obianom
- **Target Audience:** Hardware learners, students, and DIY electronics builders

---

## How It Works

### 1. Power Supply (`5V – 12V`)
- Powered via a rectifier and voltage regulator stage supporting either a **step-down transformer** or **batteries** (selected one at a time, not simultaneously).
- Supplies the regulated `5V` logic rail for the **ATmega328P**, **MQ5** sensors, and **16x2 LCD**, alongside the supply rail for the **solenoid valve** driver stage.

### 2. Dual MQ5 Gas Sensing & Threshold Comparison
- Uses the ATmega328P 10-bit ADC (5V reference, scaled by `4.88 mV` per step) to read three analog channels:
  - **`ADC0`:** Threshold potentiometer (`Set:`)
  - **`ADC2`:** Indoor MQ5 sensor (`I:`)
  - **`ADC3`:** Outdoor MQ5 sensor (`O:`)
- Displays live millivolt (`mV`) readings for the setpoint and both sensors continuously on the 16x2 character LCD (`PORTD` 8-bit data bus, `PC4`/`PC5` control lines).
- Note that MQ5 sensors require heater warm-up time to stabilize baseline readings before reliable threshold comparisons.

### 3. Control Logic & Alarm Behavior
- **Startup & Normal / Safe State:** On boot, the LCD briefly displays `"GAS SENSOR"` before entering monitoring mode. While both sensor voltages remain at or below the `Set:` threshold, the LCD shows `SAFE`, the buzzer remains off (`PB2` low), and the valve control output stays low (`PB3` low).
- **Alarm & Shut-Off State:** If **either** MQ5 sensor exceeds the set threshold (`vGas1 > rvGas` or `vGas2 > rvGas`), the LCD switches to `DANGER`, `PB2` drives the **buzzer** high, and `PB3` drives the **solenoid valve** control stage high to cut off gas flow.
- **Hold & Recovery Behavior:** Once triggered, the alarm and shut-off remain active for a minimum 2-second hold period and continue until both sensor readings fall back below the threshold, at which point the system automatically resets to `SAFE`.
- **Manual Override:** Includes a hardware switch allowing independent manual control of the solenoid valve when needed.

---

## Known Limitations & Setup Notes
- **Source leaks:** Cannot prevent leaks occurring directly at the gas cylinder or supply fitting before gas reaches the sensors; place cylinders in open air away from people.
- **Sensor warm-up & calibration:** Allow MQ5 sensors to warm up and tune the threshold potentiometer against known baseline conditions rather than relying on raw uncalibrated voltages alone.
- **Automatic reset behavior:** Because the firmware automatically clears the alarm once sensor readings drop below the threshold, future revisions could implement a manual push-button reset latch so the valve stays closed until acknowledged by a user.
- **Future PCB iteration:** Separate noisy high-current/inductive solenoid switching from analog MQ5/potentiometer lines and add clear connector labels for sensors, valve, and power input.
