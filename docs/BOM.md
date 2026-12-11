# Bill of Materials & Cost Estimate

All prices verified **Dec 2026**, India, incl. GST. Robu.in blocks bots (403) — their prices were confirmed from live search-indexed product pages; KTRON/Humynex/Amazon pages fetched directly. **Re-check stock before ordering** — Robu stock churns fast.

## Standard build — ≈ ₹1,580

| # | Item | Recommendation | ₹/unit | Qty | Subtotal | Link |
|---|------|----------------|--------|-----|----------|------|
| 1 | Controller | Arduino Nano V3.0 CH340 (unsoldered) | 169 | 1 | 169 | [Robu](https://oldwp.robu.in/product/unsoldered-nano-v3-0-atmega328p-5v-16mhz/) · [soldered + cable alt ₹255](https://robu.in/product/arduino-nano-board-r3-ch340-chip-with-usb-cable-solderedarduino-nano-r3-usb-cable/) · [Type-C alt ₹194](https://oldwp.robu.in/product/atmega328p-5v-nano-v3-0-development-board-16mhz-ch340-type-c/) |
| 2 | Motor driver | TB6612FNG breakout (Robu's ₹145 OOS → KTRON, **verified in stock**) | 141.60 | 1 | 141.60 | [KTRON](https://www.ktron.in/product/tb6612fng-motor-driver-module/) · [Robocraze alt ₹154](https://robocraze.com/products/tb6612fng-dual-dc-motor-driver) |
| 3 | Drive | TT gear motor 1:48 + 65 mm wheels, matched pair (**verified in stock**) | 159 | 1 | 159 | [Humynex](https://www.humynexrobotics.in/shop/tt-gear-motor-pair) · [per-pc alt ₹89×2](https://techtronicss.in/product/plastic-robot-wheel-tyre-with-dc-3-6v-gear-motor-for-smart-car/) |
| 4 | Castor | Metal ball castor, ball Ø15.9 mm, 38 mm hole pitch | 56 | 1 | 56 | [Robu](https://oldwp.robu.in/product/wheel-of-metal/) · [TekBud alt ₹65](https://www.amazon.in/TekBud-Caster-Arduino-Robotics-Chassis/dp/B0GKZ4HZ49) |
| 5 | Line sensors | 5-ch TCRT5000 array, **analog out** (100×20 mm, 15 mm pitch) | 201 | 1 | 201 | [Robu](https://robu.in/product/tcrt5000l-5-channel-tracking-sensor-tracking-module-infrared-sensor/) · [Geekobot ₹194, explicitly 5× analog](https://geekobot.in/in/products/tcrt5000l-5-channel-line-tracking-sensor-module-infrared-reflection-sensor) |
| 6 | Battery cells | 18650 protected 2600 mAh, wired, BIS | 225.99 | 2 | 451.98 | [ThinkRobotics](https://thinkrobotics.com/products/wired-18650-li-ion-battery-with-protection-3-7v-bis-certified) |
| 7 | Battery holder | 2-slot series holder **with cover + built-in ON/OFF switch** (93×43×23) | 40 | 1 | 40 | [Robu](https://oldwp.robu.in/product/18650-x-2-battery-holder-with-cover-and-on-off-switch/) |
| 8 | 5 V supply | LM2596 buck module (43×21 mm), set to 5.1 V | 59 | 1 | 59 | [ComponentsTree](https://componentstree.com/product/lm2596-dc-to-dc-buck-converter-adjustable-step-down-power-supply-module/) · [KTRON alt ₹52](https://www.ktron.in/product/lm2596-step-down-module/) |
| 9 | Switch | KCD1 rocker — *skip if you take item 7 (holder has one)* | 9 | 1 | 9 | [Robu](https://robu.in/product/kcd1-101-spst-mini-rocker-switch-2pinon-off/) |
| 10 | Standoffs | M3×25 brass F-F, 12 pcs (4 used for deck) | 181 | 1 | 181 | [Robu](https://oldwp.robu.in/product/m3-x-25mm-female-to-female-brass-hex-threaded-pillar-standoff-spacer-12-pcs/) · [Geekobot nylon kit ₹30](https://geekobot.in/in/products/standoff-screw-and-nut-kit) |
| 11 | Wires | Dupont M-F 20 cm, 40 pcs | 41 | 2 | 82 | [Robu](https://oldwp.robu.in/product/male-to-female-jumper-wires/) |
| 12 | Hardware | M3 screws/nuts + zip ties (from kits) | 30 | 1 | 30 | [Geekobot M3 kit](https://geekobot.in/in/products/standoff-screw-and-nut-kit) |
| | **TOTAL** | | | | **≈ ₹1,580** | |

Plus 3D-printed parts (6 STLs in `cad/stl/`): ~85 g PLA ≈ **₹120** at home, or ₹170–250 outsourced.

**All-in ≈ ₹1,700 (home print) / ₹1,830 (outsourced).**

## Budget variant — ≈ ₹1,200

- L298N instead of TB6612 (₹131, [Robu](https://robu.in/product/l298n-2a-based-motor-driver-module-good-quality/)) — saves ₹11 but ~2 V driver drop and more heat
- ComponentsTree 2500 mAh protected cells (₹119×2) — saves ₹214
- Skip rocker switch (holder has one) — saves ₹9
- Nylon M3 kit instead of brass standoffs — saves ₹151

## Premium variant — ≈ ₹2,350

- Genuine Samsung INR18650-30Q 3000 mAh (₹579×2, [Robu](https://robu.in/product/samsung-18650-30q-li-ion-battery/)) — 15 A capability, no sag
- SmartElex RLS05 array (₹437, analog+digital+calib) — [Robu](https://oldwp.robu.in/product/smartelex-rls05-line-follower-sensor-module/)
- XL4015 buck with voltmeter (₹272) — [Robu](https://oldwp.robu.in/product/xl4015-5a-dc-dc-step-adjustable-power-supply-buck-module-led-w-voltmeter/)

## Consumables / tools

- 2 zip-tie strips per motor (100 mm, to strap motors into chassis slots)
- M1.6×6 screws ×4 (Nano mounting — the Nano takes **M1.6**, not M3!)
- M3×16 screws ×8 (bracket ears, caps, sensor flange) + M3 nuts
- M3×30 screws ×4 + nuts (castor, from below)
- Soldering iron + dupont crimp pins for module pigtails

## Power budget (verified)

| Load | Current |
|------|---------|
| TT motor no-load / running | 150 mA / 200–300 mA each |
| TT motor stall @ 6 V | **1.3–1.8 A each** |
| Both motors worst case | ~3.0–3.6 A |
| Nano + IR array + buck losses | ~120–150 mA @ 5 V |

TB6612FNG: 1.2 A continuous / 3.2 A pulse per channel — stall is within pulse rating; add a small heatsink if you drive hard. **Runtime ≈ 1.2–1.5 h** on 2×2600 mAh.