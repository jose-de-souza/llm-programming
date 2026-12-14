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

### Project A — see a transistor switch: the NOT gate

The fundamental digital act: input 1 → output 0.

```
      9V
       |
      [1 kΩ]
       |
       +--------> output: LED (+ its 470 Ω to ground)
       |
   collector
 B ----base      NPN transistor (flat side facing you:
       |          legs are E - B - C for 2N2222)
   emitter
       |
      GND        B = button + 10 kΩ from 9V to base
```

- Button **not pressed**: no base current → transistor off → the LED
  (connected to the collector node) lights. Input 0, output 1.
- Button **pressed**: base current flows → transistor conducts and pulls
  the collector node to ground → LED goes dark. Input 1, output 0.

You soldered an inverter. Two of these with their collectors joined and
inputs separate make a **NOR**; two in series make a **NAND** — and
`nand_computer.py` proved NAND alone is enough for arithmetic. A CPU is
this solder joint, correct, small, and repeated tens of billions of times.

### Project B — the astable multivibrator: two transistors, blinking

The "hello world" of soldering: two cross-coupled transistor switches
that can't agree, so the two LEDs flash alternately forever.

```
 9V ──┬──────┬──────────┬──────┐
      |      |          |      |
   [470Ω] [47kΩ]     [47kΩ] [470Ω]
      |      |          |      |
    LED1     |          |     LED2
      |      |          |      |
      C1     |          |      C2
  Q1 ─┤ b────+── 10µF ──+───b ├─ Q2     (each 10 µF couples one side's
      E1     |          |     E2         collector to the other's base)
      |   10µF to Q1's collector        |
 GND ─┴─────────────────────────────────┘
```

Wiring in words: each transistor's collector goes through LED + 470 Ω to
9 V; each base goes through 47 kΩ to 9 V; each capacitor connects one
collector to the *other* base (mind electrolytic polarity: − to the
collector side). Emitters to ground.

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
