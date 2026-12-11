# Assembly Guide

Print settings: **PLA, 0.2 mm layers, 3 perimeters, 20 % infill.** All 6 STLs are already oriented flat on the bed (`lay_on_print_faces`). No supports needed except the sensor bracket arm (print it shelf-down as supplied — the arm is vertical, fine without supports).

## Parts

| STL | Qty | Notes |
|-----|-----|-------|
| `chassis_bottom.stl` | 1 | 200×80×3, zip-tie slots, all pilots |
| `chassis_deck.stl` | 1 | 120×72×3, module slots + switch cutout |
| `motor_mount.stl` | 2 | mirrored pair (left = mirror of right) |
| `battery_cap_rear.stl` | 1 | 9 mm thick — fits the 9.5 mm gap |
| `battery_cap_front.stl` | 1 | |
| `sensor_bracket.stl` | 1 | prints shelf-down, arm up |

## Steps

1. **Chassis bottom** — fit the 4 M3×25 brass standoffs into the Ø2.7 pilots at (−5, ±32) and (90, ±32) from below (screw in from the top face). Self-tap the remaining Ø2.7 pilots only if you skip a screw.
2. **Motor brackets** — drop each TT motor into its U-bracket (shaft pointing outward), place the bracket on the chassis so the 2 ear holes line up with the pilots at x = −80/−30, y = ±7.5. M3×16 screws from below into the ears (nuts on top of the ears, inside the bracket — reachable before the motor goes in). Then **zip-tie**: one tie per bracket, through the pair of slots at x = −75 and x = −35 (inboard slot → over the motor → outboard slot), cinch snug. The wheels must spin free — check before cinching hard.
3. **Wheels** — press the Ø65 wheels onto the double-D shafts (D-bore, no adapter). Set each wheel so its inner face is ~1 mm clear of the chassis edge (y = ±41). Tape or a drop of CA on the shaft flat if it slips.
4. **Castor** — from underneath: M3×30 screws + nuts through the castor plate into the two Ø3.4 holes at x = 51 and 89 (38 mm pitch). The ball must hang free and the chassis must sit level: wheel bottoms and castor ball both ~0–0.5 mm above the desk when empty.
5. **Battery** — insert 2× 18650 (mind polarity, series = 7.4 V). Slide the holder (with cover + switch) between the two printed caps; caps butt the holder ends with 0.5 mm play. M3×16 screws through each cap into the pilots at x = −11.5 / 92, y = ±15. The holder's rocker switch must poke through the deck cutout (step 7) — if your holder's switch is on the other end, mirror the caps.
6. **Sensor bracket** — screw the flange to the deck front (2× M3×10 into the Ø2.7 pilots at x = 92, y = ±18). Bolt the IR array to the shelf with 2× M3 through the shelf holes (y = ±45) into the array's mounting holes; sensors point **down** through the slot. Sensor faces should sit ~12 mm above the floor — adjust by bending the shelf slightly or re-printing; the slot gives ±3 mm fore-aft.
7. **Deck** — lay the Nano on its 4 M1.6 screws (hole pattern 40.64 × 15.24 — measure your clone, CH340 boards shift <1 mm). TB6612 and buck slide onto the obround slots (spacing is adjustable ±6 mm — fit whatever board you receive). Then mount the deck on the 4 standoffs with M3×10 screws from above.
8. **Wiring** — follow [`wiring.md`](wiring.md). Set the buck to **5.1 V first**, alone, before connecting the Nano.
9. **Firmware** — flash `firmware/path_tracing_robot.ino`. On first power the robot beeps… no beeper — it just sits still for 4 s while it calibrates black/white levels **over the line**, then runs. Place it on the line, switch on, push gently.
10. **Tune** — start `Kp 0.06, Ki 0.0004, Kd 0.35`. If it wobbles: lower Kd. If it overshoots the line: raise Kp slowly. If it drifts to one side forever: raise Ki.

## Fit notes (verified in CAD, 0 interference)

- Wheel inner face y = ±41 vs chassis edge ±40 → 1 mm clear; wheel bottom 0.5 mm above floor at rest (castor carries the nose, wheels carry the tail — normal for this geometry).
- Motor body 0.5 mm clearance each side inside the bracket walls; 1 mm at the ends.
- Battery holder 0.5 mm end play between caps; 2 mm under the deck; switch passes the 22×14 cutout with 0.5 mm side play.
- IR sensors hang 5 mm below the PCB through the 5 mm slot; sensor faces 12 mm off the floor (spec window 10–15 mm).
- Deck standoffs: M3×25 (deck_h = 28 = plate 3 + 25).