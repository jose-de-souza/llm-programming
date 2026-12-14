[Index](../README.md) | Previous: [02 Theory of Computation](../02-computation/README.md) | Next: [04 The Stored-Program Computer](../04-computers/README.md)

# Chapter 3 — Logic made of matter

In December 1947, Bardeen and Brattain (in Shockley's group at Bell Labs)
made a crystal of germanium amplify a signal: the transistor. For this
chain what matters is the transistor as a **switch** — a current at the
*base* lets current flow from *collector* to *emitter*. Current = 1, no
current = 0, and suddenly Boole's algebra (chapter 1) and Shannon's
circuit recipes (chapter 2) are things you can hold. Kilby and Noyce put
many on one chip (1958-59); Moore observed the count doubling on schedule
(1965); everything since has been that curve.

## Play (software): arithmetic out of a single gate

```bash
python3 play/nand_computer.py
```

The only primitive in that file is `nand()` — two transistors in real
life. Everything else (NOT, AND, OR, XOR, adders) is wiring. It prints
how many NANDs it took to add two numbers: that count × 2 is transistors.

- Build a **multiplier** out of the adders. Watch the gate count explode —
  now Moore's law has a *feel*.
- Then do it with real chips: [Nand2Tetris](https://www.nand2tetris.org/)
  (free) takes this file's idea all the way to Tetris.

## Play (hardware): the soldering projects

Both projects run on a 9 V battery, cost a few dollars, and are classic
first solders. Parts for both: perfboard, 2× NPN transistor (2N2222 or
BC547), 2× LED, resistors (2× 470 Ω, 2× 47 kΩ, 1× 1 kΩ, 1× 10 kΩ), 2×
10 µF electrolytic capacitor, a 9 V battery clip, and a tactile button.
Any "electronics starter kit" contains all of it.

> Safety: a 9 V battery can't hurt you, but a soldering iron is 350 °C.
> Solder in a ventilated space, use a stand, and wash hands afterwards.
> If you've never soldered, watch a 10-minute tutorial first (links below).

### First: learn to identify the three polarized parts

Resistors and buttons don't care which way around they go. These three do —
getting them backwards is the #1 beginner failure:

![Transistor pinout, LED polarity, capacitor polarity](images/component-id.png)

### Project A — see a transistor switch: the NOT gate

The fundamental digital act: input 1 → output 0.

![NOT gate schematic](images/not-gate-schematic.png)

Every connection, one row at a time (solder in this order):

| # | from | to |
|---|------|-----|
| 1 | battery clip **red** (+9 V) | one leg of the **1 kΩ** and one leg of the **button** (same solder pad / bus wire) |
| 2 | battery clip **black** (GND) | a bare "ground" bus wire across the board |
| 3 | button, other leg | **10 kΩ**, leg 1 |
| 4 | 10 kΩ, leg 2 | transistor **B** (middle leg) |
| 5 | 1 kΩ, other leg | transistor **C** — this joint is the **output node** |
| 6 | output node (same joint) | LED **long leg (+)** |
| 7 | LED short leg (−) | **470 Ω**, leg 1 |
| 8 | 470 Ω, leg 2 | ground bus |
| 9 | transistor **E** | ground bus |

And here is that same table placed on a matrix board, hole by hole —
rows A-H, columns 1-12, jumpers color-coded (two leads may share a pad;
solder them together):

![NOT gate perfboard layout](images/not-gate-perfboard.png)

- Button **not pressed**: no base current → transistor off → the LED
  (connected to the collector node) lights. Input 0, output 1.
- Button **pressed**: base current flows → transistor conducts and pulls
  the collector node to ground → LED goes dark. Input 1, output 0.

If the LED never lights: check the LED polarity (long leg toward the 1 kΩ)
and your transistor's pinout (2N2222 is E-B-C with the flat side facing
you, but BC547 is C-B-E — see the figure above).

You soldered an inverter. Two of these with their collectors joined and
inputs separate make a **NOR**; two in series make a **NAND** — and
`nand_computer.py` proved NAND alone is enough for arithmetic. A CPU is
this solder joint, correct, small, and repeated tens of billions of times.

### Project B — the astable multivibrator: two transistors, blinking

The "hello world" of soldering: two cross-coupled transistor switches
that can't agree, so the two LEDs flash alternately forever.

![Astable multivibrator schematic](images/multivibrator-schematic.png)

The circuit is perfectly symmetric: build the left half, then the right
half, then add the two crossing capacitors. Every connection:

| # | from | to |
|---|------|-----|
| 1 | battery **red** (+9 V) | a +9 V bus wire; battery **black** to a GND bus wire |
| 2 | +9 V bus | LED1 **long leg (+)** |
| 3 | LED1 short leg | **470 Ω** #1, then its other leg to **Q1 collector** |
| 4 | +9 V bus | **47 kΩ** #1, other leg to **Q1 base** |
| 5 | Q1 **emitter** | GND bus |
| 6-9 | — | repeat rows 2-5 mirror-image for LED2, 470 Ω #2, 47 kΩ #2, Q2 |
| 10 | **C1 + leg** to Q1 collector | **C1 − leg** to **Q2 base** (crosses the board) |
| 11 | **C2 + leg** to Q2 collector | **C2 − leg** to **Q1 base** (crosses the other way) |

Note the capacitors' job and orientation: each one couples a **collector**
(its **+** leg) to the *other* transistor's **base** (its **−** leg). The
two capacitors are the only parts that cross the middle.

On the matrix board the symmetry is plain — left half, right half, and
the two capacitors bridging them (white wedge on a capacitor = its
stripe, the − side). The LED + 470 Ω column drops straight onto each
collector pad and the 47 kΩ column onto each base pad, so apart from
power, emitters and the two capacitor paths there are no jumpers at all:

![Astable multivibrator perfboard layout](images/multivibrator-perfboard.png)

One physical detail: Q2 is mounted **rotated 180°** so its collector
faces the capacitors — that is why its legs read C-B-E in the diagram.
For a 2N2222 that simply means its flat side faces *away* from you.
Follow the E/B/C letters in the diagram, not the package orientation.

(Both layout diagrams are generated by
[images/draw_boards.py](images/draw_boards.py) — change the layout and
re-render if your board is a different size.)

Checkpoints while building: after row 5, LED1 lights **steadily** — the
47 kΩ switches Q1 on, which is exactly Project A's lesson in reverse. If
it doesn't light, check LED1's polarity and Q1's pinout before going on.
Same test after row 9 for the right half. After rows 10-11, it blinks the
moment the battery connects. If it doesn't: both electrolytics the right
way around? Both emitters to ground?

Why it blinks: when Q1 switches on, its falling collector voltage yanks
Q2's base low through the capacitor, forcing Q2 off; the capacitor then
recharges through the 47 kΩ until Q2 flips on and does the same to Q1.
Flip, flop, ~1.4 s per cycle with these values. Swap the 10 µF for 1 µF
and it blinks 10× faster — you are *hearing* RC time constants, the
clock-speed knob of every computer.

This circuit is also the ancestor of the **flip-flop**: cross-coupled
switches = 1 bit of memory. LEDs flashing on your desk and the RAM in
your laptop are close cousins.

## The groundbreaking works

- **Moore, "Cramming More Components onto Integrated Circuits" (1965)** —
  [moore/moore-1965-cramming-more-components.pdf](moore/moore-1965-cramming-more-components.pdf).
  Four pages, one legendary extrapolation from five data points.
- **The transistor (1947)** — announced in papers by Bardeen & Brattain;
  the [1956 Nobel Prize](https://www.nobelprize.org/prizes/physics/1956/summary/)
  tells the story, and the Computer History Museum's
  [Silicon Engine](https://www.computerhistory.org/siliconengine/) traces
  every step to the integrated circuit.

## Going deeper

- 🎬 [Ben Eater](https://www.youtube.com/@BenEater) — builds a complete
  8-bit computer on breadboards, no soldering required; the natural next
  project after the ones above ([eater.net](https://eater.net)).
- 🎬 [Branch Education](https://www.youtube.com/@BranchEducation) — how a
  transistor physically works, in gorgeous 3D.
- 🎬 Adafruit's [Guide to Excellent Soldering](https://learn.adafruit.com/adafruit-guide-excellent-soldering)
  — read before your first joint.
- 📖 Gertner, *The Idea Factory* — Bell Labs, the place itself.
- 📖 Petzold, *Code* (2nd ed.) — relays to CPUs, the best companion to
  chapters 1-4.

**Next:** [Chapter 4 — The stored-program computer](../04-computers/),
where billions of these switches get organized by one idea from 1945 —
and you write raw machine code for the CPU you're sitting in front of.
