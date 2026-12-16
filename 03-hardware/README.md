[Index](../README.md) | Previous: [02 Theory of Computation](../02-computation/README.md) | Next: [04 The Stored-Program Computer](../04-computers/README.md)

# Chapter 3 — Logic made of matter

### The high-school bridge

Two facts carry this whole chapter. First: a **switch you flip with a
signal instead of a finger** can press the next switch, and switches
that press switches can be chained into anything chapter 1 wrote in
algebra. Second, for the soldering projects: electricity filling a
container takes *time* — a resistor (a narrow pipe) feeding a capacitor
(a bucket) fills it at a rate set by their product, and **R × C comes
out in seconds** (ohms × farads = seconds, honestly). A big resistor or
a big bucket means a slow fill; that one product is the entire theory
behind the blinker you'll build. Nothing else here needs more than
Ohm's-law-free common sense: current flows, LEDs light, hot things are
hot.

In December 1947, Bardeen and Brattain (in Shockley's group at Bell Labs)
made a crystal of germanium amplify a signal: the transistor. For this
chain what matters is the transistor as a **switch** — a current at the
*base* lets current flow from *collector* to *emitter*. Current = 1, no
current = 0, and suddenly Boole's algebra (chapter 1) and Shannon's
circuit recipes (chapter 2) are things you can hold. Kilby and Noyce put
many on one chip (1958-59); Moore observed the count doubling on schedule
(1965); everything since has been that curve.

## The transistor, explained

### The problem: a switch that switches switches

Chapter 2 ended with Shannon's recipe: logic gates plus memory give you
a computer. A gate needs a **switch controlled by a signal** — not by a
finger. A light switch won't do: something *electrical* must do the
pressing, so that the output of one switch can press the next, and
circuits can be chained indefinitely. Before 1947 there were two such
devices. The **relay** (an electromagnet pulling a metal contact
closed) is slow — mechanical, milliseconds — and wears out. The
**vacuum tube** is fast but is essentially a light bulb: hot, hungry,
and burning out constantly (ENIAC's 18,000 tubes failed every day or
two). The transistor is the same idea — a current controlling a current
— with **no moving parts and nothing hot**: just electrons steered
inside a solid crystal. That is the entire headline, and it is enough
to change everything, because a device with no moving parts can be made
small. Absurdly small. A relay is a centimeter; a modern transistor is
~50 atoms across; your laptop's CPU holds tens of billions of
transistors — within a small factor of the ~86 billion neurons in
your brain, and the biggest chips have already crossed that line —
switching billions of times a second.

### How it works, without the quantum mechanics

Silicon (and germanium, used in 1947) is a **semiconductor**: normally a
poor conductor, but *adjustably* so. Sprinkle in a few atoms of
phosphorus (which has one electron more than silicon) and the crystal
gains loose electrons that can carry current — that's **n-type**
("negative carriers"). Sprinkle in boron (one electron fewer) and the
crystal gains *holes* — electron vacancies that behave like mobile
positive charges — **p-type**. Dope a single crystal in a sandwich,
**n-p-n**, and you get the kind of transistor used in this chapter's
projects. Its three layers get three terminals:

- **collector** (C) — one slice of n-type bread,
- **base** (B) — the thin p-type filling,
- **emitter** (E) — the other slice of bread.

Where n meets p, electrons and holes near the border annihilate each
other, leaving thin **depletion zones** — insulating no-man's-lands — at
both junctions. So by default, **no current can pass from collector to
emitter**: the sandwich contains two back-to-back one-way barriers.
That's the switch, OFF.

Now feed a small current *into the base* (conventionally: current in at
B, out at E). This floods the thin p-layer with carriers, collapsing the
barrier, and because the base layer is deliberately made *very* thin,
the electrons pouring in from the emitter overwhelmingly shoot straight
through it into the collector. The barrier between C and E effectively
vanishes: the switch is ON. Remove the base current and the depletion
zones re-form within nanoseconds: OFF again.

The ratio is the magic. In a 2N2222, 1 unit of base current permits
roughly 100–300 units of collector current — a small signal commanding a
large one. Used proportionally, that's an **amplifier** (radio, hearing
aids — the application Bell Labs actually wanted). Used at the
extremes — base current either zero or plenty — it's a **switch**, and
the extremes have names: **cutoff** (no base current, C–E blocked, a 0)
and **saturation** (ample base current, C–E conducting almost like a
wire, a 1). Digital electronics is the discipline of never lingering in
between.

### From switch to gate: read the NOT circuit

Now you can read Project A's schematic below like a sentence. The
collector resistor (1 kΩ) connects the collector up to +9 V; the output
is taken at the collector; the input drives the base through 10 kΩ.
Two cases:

- **Input 0** (button open): no base current → transistor in cutoff →
  the path through the transistor is blocked. Nothing pulls the
  collector node down, so the 1 kΩ resistor holds it near **+9 V**.
  Output = 1 (and the LED hanging on that node lights).
- **Input 1** (button pressed): base current flows → saturation → the
  transistor is now a closed switch from collector to ground, yanking
  the collector node down to nearly **0 V**. Output = 0; LED dark.

Input 1 → output 0, input 0 → output 1: the circuit *computes* ¬x.
The two resistors are not decoration, and their values teach the two
practical rules of the trade: the **10 kΩ base resistor** limits the
base current (the base-emitter junction, left to itself, would gulp
current and burn out — 9 V across 10 kΩ gives a gentle ~0.9 mA, plenty
to saturate); the **1 kΩ collector resistor** limits the collector
current when the transistor is on (otherwise it would short the
battery through itself).

And here is the payoff of chapter 1's NAND result: put **two** of these
transistors in series — collector-to-emitter stacked, each with its own
base input, one shared collector resistor — and the output is pulled
low only when *both* inputs are on. Output = ¬(a ∧ b) = **a NAND b**.
Two transistors per NAND, NAND builds everything, therefore two
transistors build everything. When this chapter's code reports that an
8-bit adder took N NAND gates, 2N is the transistor count; a few
hundred for addition, billions for a CPU, and every single one is the
same three-layer sandwich doing cutoff-or-saturation.

Worth seeing once at full magnification: what "NAND builds
everything" costs, gate by gate. Chapter 1 proved `NOT x = x NAND x`
(1 gate), `AND = NOT(NAND)` (2), `OR = (NOT a) NAND (NOT b)` (3).
XOR, the sum bit of addition, is `(a OR b) AND (a NAND b)` — trace
it for a=1, b=0, every NAND spelled out:

```
OR(1,0)   = NAND(NOT 1, NOT 0) = NAND(0,1) = 1     (3 NANDs)
NAND(1,0) =                                  1     (1 NAND)
AND(1,1)  = NOT(NAND(1,1))     = NOT(0)    = 1     (2 NANDs)
XOR(1,0)  =                                  1     (6 NANDs total)
```

Six NANDs — twelve transistors — to notice that two bits differ.
The full price list, which the code counts live, climbs fast: NOT 1,
AND 2, OR 3, XOR 6, a full adder 19, an 8-bit adder **152 NANDs**
(304 transistors). Logic has a price list, and chip design — like
chapter 7's algorithms — is the art of shopping wisely.

### Memory and time: the other two ingredients

A computer also needs to *store* bits and to *march in step*. Both fall
out of the same trick: **feedback** — wire two inverters so each one's
output feeds the other's input. The pair has exactly two stable
arrangements (A on & B off, or A off & B on): it *remembers which*,
indefinitely, and that is one bit of RAM (a **flip-flop**). Project B
below is this circuit's show-off cousin: two cross-coupled transistor
switches that are *prevented* from settling, by putting capacitors in
the cross-links.

A **capacitor** is two metal plates separated by an insulator: it
stores charge like a tiny rechargeable battery, filling and emptying
through whatever resistance feeds it. The product R·C (resistance ×
capacitance) has units of **seconds** and is called the *time
constant*: 47 kΩ × 10 µF ≈ 0.5 s. In Project B each capacitor, freshly
yanked low, must recharge through a 47 kΩ resistor before the
transistor it controls can switch back on — so the pair flips, flops,
flips, at a rate set entirely by R·C. Congratulations: that is a
**clock**, the metronome that sequences every step a CPU takes. When a
spec sheet says "3 GHz," it is bragging about a very fast descendant of
the blinker you are about to solder (the pendulum nowadays is a quartz
crystal — more stable — but the role is identical).

Switch (gate), feedback (memory), RC (clock): with these three ideas
the rest of the machine is quantity, and quantity is what Moore's 1965
paper is about.

## Play (software): arithmetic out of a single gate

```bash
python3 play/nand_computer.py
```

The only primitive in that file is `nand()` — two transistors in real
life. Everything else (NOT, AND, OR, XOR, adders) is wiring. Four acts:
the derived truth tables; the **price list** (every gate's NAND count,
measured live — the ladder from the prose: 1, 2, 3, 6, 19, 152); 99+58
added with the gates counted; and **255 + 1 = 0** — all eight bits
full, the longest possible carry chain, and the ninth bit doesn't
exist, so the sum wraps to zero. Overflow is not a software bug; it's
a fact of fixed-width hardware, and you'll meet it again in C.

Things to try:

- Predict before running: a full adder is two half adders (8 NANDs
  each) plus an OR (3) — so an 8-bit adder should cost 8 × 19 = ?
  Run and check against act 2.
- Add a 9th bit to `add8` (make it `add9`) and watch 255 + 1 come out
  right — then ask what happens at 511 + 1. The wall never vanishes;
  it just moves. (Chapter 0's Python ints escape by *renting more
  bits on demand* — from C code that glues adders like yours.)
- Beat the price list. The script builds XOR as `(a OR b) AND (a NAND b)`
  — six NANDs. The classic minimal recipe needs **four**:
  `n = NAND(a,b); XOR = NAND(NAND(a,n), NAND(b,n))`. Swap it in and
  watch the whole list reprice itself: the full adder should fall from
  19 to 15, and `add8` from 152 to 120. (Chapter 1's prover can certify
  your four-NAND XOR is really XOR before you trust it with sums.)
- Build a **multiplier** out of the adders. Watch the gate count
  explode — now Moore's law has a *feel*.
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
Flip, flop — the period is T ≈ 1.4 × RC (precisely 2·ln2·RC), so with
47 kΩ and 10 µF each full cycle takes ≈ 0.65 s, each LED on for about
a third of a second. Swap the 10 µF for 1 µF and it blinks 10×
faster — you are *hearing* RC time constants, the clock-speed knob of
every computer. (Swap in 100 nF and the blink hits ~150 Hz: both LEDs
appear dimly, steadily on, because your eye fuses above ~50 Hz —
you've built a clock too fast to see, which is what every CPU clock
is.)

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
