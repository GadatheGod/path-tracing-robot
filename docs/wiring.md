# Wiring

Schematic: [`wiring_schematic.svg`](wiring_schematic.svg) (open in any browser).
Firmware: [`../firmware/path_tracing_robot.ino`](../firmware/path_tracing_robot.ino) — pin map below matches both.

## Pin map (Arduino Nano)

| Nano pin | Goes to | Wire |
|----------|---------|------|
| D4 | TB6612 AIN1 | blue |
| D5 | TB6612 PWMA | blue |
| D7 | TB6612 AIN2 | blue |
| D6 | TB6612 PWMB | blue |
| D8 | TB6612 BIN1 | blue |
| D12 | TB6612 BIN2 | blue |
| D13 | TB6612 STBY | blue |
| A0 | IR array OUT1 (left) | blue |
| A1 | IR array OUT2 | blue |
| A2 | IR array OUT3 | blue |
| A3 | IR array OUT4 | blue |
| A4 | IR array OUT5 (right) | blue |
| 5V | Buck OUT+ (5.1 V) | orange |
| GND | Buck OUT− / all grounds | black |

## Power tree

```
2S pack (7.4–8.4 V, holder switch ON)
  ├─▶ TB6612 VM          (red, 20–22 AWG — motor current)
  └─▶ Buck IN+           (red, 20–22 AWG)
        Buck OUT = 5.1 V ─▶ Nano 5V pin + TB6612 VCC + IR array VCC (orange)
GND: pack −, buck IN−/OUT−, TB6612 GND, Nano GND, IR GND — one common bus (black)
Motors: TB6612 OUTA/OUTB ─▶ TT motor pigtails (purple, polarity free — swap to reverse a side)
```

## Rules

1. **Set the buck to 5.1 V before connecting anything** (trim pot with a multimeter on OUT). Never exceed 5.5 V into the Nano 5V pin.
2. **Never power motors from the Nano 5V pin** — motors run straight off the pack into TB6612 VM.
3. Common ground everywhere; star ground at the buck output cap.
4. STBY (D13) is driven HIGH by firmware; if you lose the pin, tie it to 5 V through 10 kΩ.
5. IR array OUT1–OUT5 must be the **analog** outputs (phototransistor side), not the LM393 digital pads.

## Net list

| Net | Nodes |
|-----|-------|
| BAT+ | holder + → switch → TB6612 VM, buck IN+ |
| BAT− | holder − → GND bus |
| 5V | buck OUT+ → Nano 5V, TB6612 VCC, IR VCC |
| GND | buck OUT−, TB6612 GND, Nano GND, IR GND, holder − |
| M+A/M+B | TB6612 OUTA/OUTB → left motor |
| M+B′/M+A′ | TB6612 OUTB/OUTA → right motor |
| PWM_A | Nano D5 → TB6612 PWMA |
| PWM_B | Nano D6 → TB6612 PWMB |
| A_DIR | Nano D4/D7 → TB6612 AIN1/AIN2 |
| B_DIR | Nano D8/D12 → TB6612 BIN1/BIN2 |
| STBY | Nano D13 → TB6612 STBY |
| SENS1–5 | Nano A0–A4 ← IR OUT1–5 |