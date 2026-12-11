# Path-Tracing Robot

A simple **IR line-following robot** built the pragmatic way: every electronic part is an off-the-shelf module you buy and fix in place — the only custom-designed things are the **3D-printable structural parts**, modelled parametrically in [SolidCraft](https://github.com/tangency-labs/solidcraft) and verified clash-free against dimensionally-accurate reference models of every purchased module.

![Path-tracing robot assembly](docs/robot_hero.png)

![Top view](docs/robot_top.png)

## What you build

A 200 × 80 mm two-wheel-drive robot that traces a black line on a white floor:

- **Arduino Nano** + **TB6612FNG** dual driver + 2× **TT gear motors** (Ø65 wheels) + ball castor
- **5-channel TCRT5000** analog line array on a printed boom, 12 mm off the floor
- **2S 18650** pack (holder with built-in switch) → **LM2596 buck** at 5.1 V → Nano/driver/sensors
- **PID line-follower firmware** with auto-calibration (no beeper, no OLED, no fuss)
- 6 printed parts, ~85 g PLA, zero supports, all STLs bed-oriented

## Documents

| Doc | What's inside |
|-----|---------------|
| [`docs/BOM.md`](docs/BOM.md) | Buy list with ₹ prices + links (Robu/KTRON/Humynex/Amazon.in, verified Dec 2026), cost estimate **≈ ₹1,580 standard / ₹1,200 budget / ₹2,350 premium**, power budget |
| [`docs/wiring_schematic.svg`](docs/wiring_schematic.svg) | Full wiring schematic (open in a browser) |
| [`docs/wiring.md`](docs/wiring.md) | Pin map, power tree, net list, wiring rules |
| [`docs/assembly.md`](docs/assembly.md) | Step-by-step build + print settings + tuning guide |
| [`firmware/path_tracing_robot.ino`](firmware/path_tracing_robot.ino) | Arduino PID line follower, 5-ch analog, auto-calibration |
| [`cad/path_tracing_robot.sc`](cad/path_tracing_robot.sc) | Parametric SolidCraft design (7 printed bodies + 8 module reference bodies) |
| [`cad/stl/`](cad/stl/) | 6 print-ready STLs, oriented for the bed |

## The CAD

Fully parametric — every printed feature is driven by named parameters (`L`, `W`, `deck_h`, `motor_cc`, `motor_x`, `sensor_gap`, …), so a different motor, wheel or battery just means changing a number:

| Body | Volume mm³ | Verified against |
|------|-----------|------------------|
| chassis_bottom | 46,457 | analytic (plate − 12 holes − 8 slots) exact |
| chassis_deck | 23,087 | analytic exact |
| motor_mount ×2 | 12,528 | analytic (union − overlaps − holes) exact |
| battery_caps ×2 | 5,422 | analytic exact |
| sensor_bracket | 20,573 | analytic exact |

Purchased modules are modelled as **dimensionally-accurate reference bodies** (Nano 43.2×18, TB6612 24×21, TT motor 70×22×18 + Ø5.4 D-shaft + Ø65×27 wheel with knurled tread, castor 49×32×21 ball Ø15.9, IR array 100×20 @ 15 mm pitch, holder 93×43×23, LM2596 43×21) — so the assembly check is real: every printed-part-vs-part contact is a designed clearance (0.5–1 mm) or a butt joint; the only remaining "intersections" are intentional: screws threading into self-tap pilots, wire ends landing on their pads, zip-tie bands around the motors.

The model is self-documenting: printed parts are **engraved** with their names (PATH-TRACER v1, DECK, MOTOR, CAP, SENSOR), modules are colour-coded (blue Nano, red TB6612, blue buck, green IR array, grey steel motors/castor), and **every fastener is modelled** — M3×25 deck standoffs, M3×8 PCB screws on standoffs, M3×10 ear/cap/flange screws, M1.6×6 Nano screws, M3 castor screws + nuts, and the zip-tie bands — plus **every wire is a swept 3D run** (power red, 5 V orange, signal blue, motor purple, GND black) routed through the deck slot and checked for clashes.

![Front view — wheel, castor, sensor boom](docs/robot_front.png)

## Design decisions worth knowing

- **Chassis is 80 mm wide on purpose**: the Ø65 wheel's inner face sits at y = ±41, so the plate must end at ±40 or the wheels sweep through it.
- **Motors are zip-tied, not screw-mounted**: the wheel side of a TT motor must stay 100 % clear (the wheel disc passes right beside the body). The printed U-bracket locates; two zip ties through the plate slots retain. This is how every commercial TT-motor chassis does it.
- **Battery switch pokes through the deck**: the chosen holder has a built-in rocker; the deck has a 22×14 cutout above it so you can switch on without lifting the deck.
- **Sensor boom hangs off the deck front**: array faces 12 mm off the floor (spec window 10–15 mm), sensors pass through a slot in the shelf.
- **Nano takes M1.6 screws**, not M3 — hole pattern 40.64 × 15.24 mm (measure your CH340 clone; they shift <1 mm).

## AI-made

**This entire project was made by AI.** The CAD design, every parameter, the wiring schematic, the BOM and cost research, the assembly guide, the firmware and this README were all produced by AI agents (OpenCode workflow) with no hand-modelling: a research subagent gathered live prices, stock and module dimensions from vendor sites, and the main agent modelled, verified and documented everything in SolidCraft. No human drew a single line — the human only specified what to build.

## Credits

- **SolidCraft** — parametric CAD + MCP tooling used to model, verify and export (Tangency Labs)
- **Parts research** — live price/stock/dimension verification across Robu.in, KTRON, Humynex, Geekobot, ThinkRobotics, Amazon.in (Dec 2026)
- **TT motor / TCRT5000 / TB6612FNG** — standard hobby modules; dimensions from vendor datasheets and the Arduino Nano mechanical drawing
- Built entirely with an AI agent workflow (OpenCode): research subagent for the industry spec, main agent for CAD, docs and firmware

## License

MIT — see [LICENSE](LICENSE).