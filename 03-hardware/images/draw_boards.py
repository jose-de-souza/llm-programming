"""Generate the perfboard layout diagrams for chapter 3.
Run:  python3 draw_boards.py   (needs matplotlib)"""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle, Wedge, FancyBboxPatch
from matplotlib.path import Path
import matplotlib.patches as mpatches
import matplotlib.transforms
import math, string

ROWS = string.ascii_uppercase

def hole(c, r):
    return (c, -(ROWS.index(r)))

def board(ax, ncols, nrows, title):
    ax.set_title(title, fontsize=13, pad=14)
    ax.add_patch(FancyBboxPatch((0.2, -(nrows-1)-0.8), ncols+0.6, nrows+0.6,
                 boxstyle="round,pad=0.1", fc="#c8a860", ec="#8a713c", zorder=0))
    for c in range(1, ncols+1):
        for r in range(nrows):
            x, y = hole(c, ROWS[r])
            ax.add_patch(Circle((x, y), 0.10, fc="#6b5a30", ec="#4a3e20", lw=.5, zorder=1))
    for c in range(1, ncols+1):
        ax.text(c, 0.75, str(c), ha="center", fontsize=8, color="#444")
    for r in range(nrows):
        ax.text(0.0, -r, ROWS[r], ha="center", va="center", fontsize=8, color="#444")
    ax.set_xlim(-0.8, ncols+1.2); ax.set_ylim(-(nrows-1)-1.6, 1.5)
    ax.set_aspect("equal"); ax.axis("off")

def pad(ax, c, r):
    x, y = hole(c, r)
    ax.add_patch(Circle((x, y), 0.14, fc="silver", ec="#333", lw=.8, zorder=4))

def jumper(ax, p1, p2, color, lift=0.9, lw=2.6, z=10):
    x1, y1 = hole(*p1); x2, y2 = hole(*p2)
    mx, my = (x1+x2)/2, (y1+y2)/2 + lift
    pp = Path([(x1,y1),(mx,my),(x2,y2)], [Path.MOVETO, Path.CURVE3, Path.CURVE3])
    ax.add_patch(mpatches.PathPatch(pp, fc="none", ec=color, lw=lw, zorder=z, capstyle="round"))
    pad(ax, *p1); pad(ax, *p2)

def resistor(ax, p1, p2, label, label_side="right", z=5):
    x1, y1 = hole(*p1); x2, y2 = hole(*p2)
    ax.plot([x1,x2],[y1,y2], color="#999", lw=2, zorder=z)
    mx, my = (x1+x2)/2, (y1+y2)/2
    ang = math.degrees(math.atan2(y2-y1, x2-x1))
    t = matplotlib.transforms.Affine2D().rotate_deg(ang).translate(mx, my) + ax.transData
    body = Rectangle((-0.55, -0.22), 1.1, 0.44, fc="#e8d8a8", ec="#333", lw=1, zorder=z+1)
    body.set_transform(t); ax.add_patch(body)
    for bx, bc in [(-0.3,"#b22"),(-0.1,"#222"),(0.1,"#f80"),(0.3,"#c90")]:
        band = Rectangle((bx-0.05, -0.22), 0.1, 0.44, fc=bc, ec="none", zorder=z+2)
        band.set_transform(t); ax.add_patch(band)
    dx = 0.55 if label_side == "right" else -0.55
    ha = "left" if label_side == "right" else "right"
    if abs(x2-x1) >= abs(y2-y1):
        ax.text(mx, my+0.45, label, ha="center", va="bottom", fontsize=9, zorder=z+3,
                bbox=dict(fc="white", ec="none", alpha=.7, pad=1))
    else:
        ax.text(mx+dx, my, label, ha=ha, va="center", fontsize=9, zorder=z+3,
                bbox=dict(fc="white", ec="none", alpha=.7, pad=1))
    pad(ax, *p1); pad(ax, *p2)

def led(ax, p_a, p_k, label, label_side="right", z=7):
    xa, ya = hole(*p_a); xk, yk = hole(*p_k)
    mx, my = (xa+xk)/2, (ya+yk)/2
    ax.plot([xa,xk],[ya,yk], color="#999", lw=2, zorder=z)
    ax.add_patch(Circle((mx, my), 0.42, fc="#e74c3c", ec="darkred", alpha=.85, zorder=z+1))
    ax.text(mx, my, "LED", ha="center", va="center", fontsize=7, color="white", zorder=z+2)
    ax.text(xa+0.40, ya+0.08, "+", fontsize=11, weight="bold", ha="left", va="center", zorder=z+2)
    if label:
        dx = 0.55 if label_side == "right" else -0.55
        ha = "left" if label_side == "right" else "right"
        ax.text(mx+dx, my, label, fontsize=9, ha=ha, va="center", zorder=z+2)
    pad(ax, *p_a); pad(ax, *p_k)

def cap(ax, p_pos, p_neg, label, z=7):
    xp, yp = hole(*p_pos); xn, yn = hole(*p_neg)
    mx, my = (xp+xn)/2, (yp+yn)/2
    ax.plot([xp,xn],[yp,yn], color="#999", lw=2, zorder=z)
    ax.add_patch(Circle((mx, my), 0.48, fc="#2c3e50", ec="black", zorder=z+1))
    if xn > xp:
        ax.add_patch(Wedge((mx, my), 0.48, -60, 60, fc="#ecf0f1", ec="black", zorder=z+2))
    else:
        ax.add_patch(Wedge((mx, my), 0.48, 120, 240, fc="#ecf0f1", ec="black", zorder=z+2))
    ax.text(xp + (0.35 if xp<xn else -0.35), yp-0.5, "+", fontsize=12, weight="bold",
            ha="center", zorder=z+3)
    ax.text(mx, my+0.72, label, fontsize=9, ha="center", zorder=z+3)
    pad(ax, *p_pos); pad(ax, *p_neg)

def transistor(ax, pE, pB, pC, label, z=7):
    """TO-92 seen from above, flat side toward the viewer (bottom of image).
    Body spans all three legs; legs run straight down to their pads."""
    (xe, ye), (xb, yb), (xc, yc) = hole(*pE), hole(*pB), hole(*pC)
    bottom = yb + 0.45          # flat front edge, just above the pads
    half_w = abs(xc - xe) / 2 + 0.35   # works for mirrored placement too
    # legs: straight vertical, pad up to the body
    for x, y in [(xe, ye), (xb, yb), (xc, yc)]:
        ax.plot([x, x], [y, bottom], color="#aaa", lw=2.4, zorder=z)
    # body: flat-front rectangle + curved back
    ax.add_patch(Rectangle((min(xe, xc)-0.35, bottom), 2*half_w, 0.42, fc="#333",
                           ec="black", zorder=z+1))
    ax.add_patch(Wedge((xb, bottom+0.42), half_w, 0, 180, fc="#333", ec="black", zorder=z+1))
    ax.text(xb, bottom+0.62, label, color="white", ha="center", fontsize=9, zorder=z+2)
    for x, t in [(xe,"E"),(xb,"B"),(xc,"C")]:
        ax.text(x, bottom+0.16, t, color="white", ha="center", va="center",
                fontsize=8, weight="bold", zorder=z+2)
    pad(ax, *pE); pad(ax, *pB); pad(ax, *pC)

def button(ax, p1, p2, z=7):
    (x1,y1),(x2,y2) = hole(*p1), hole(*p2)
    mx, my = (x1+x2)/2, (y1+y2)/2
    ax.plot([x1,x2],[y1,y2], color="#999", lw=2, zorder=z)
    ax.add_patch(Rectangle((mx-0.5, my-0.5), 1.0, 1.0, fc="#555", ec="black", zorder=z+1))
    ax.add_patch(Circle((mx, my), 0.28, fc="#c0392b", ec="black", zorder=z+2))
    ax.text(mx+0.62, my, "button", fontsize=9, ha="left", va="center", zorder=z+2)
    pad(ax, *p1); pad(ax, *p2)

def battery_wires(ax):
    xr, yr = hole(1, "A"); xb, yb = hole(1, "H")
    ax.plot([xr-1.3, xr], [yr, yr], color="red", lw=3, zorder=6)
    ax.plot([xb-1.3, xb], [yb, yb], color="black", lw=3, zorder=6)
    ax.text(xr-1.45, yr, "battery +", ha="right", va="center", fontsize=9, color="red")
    ax.text(xb-1.45, yb, "battery −", ha="right", va="center", fontsize=9)
    pad(ax, 1, "A"); pad(ax, 1, "H")

def bus(ax, row, ncols, color, label):
    x1, y = hole(1, row); x2, _ = hole(ncols, row)
    ax.plot([x1, x2], [y, y], color=color, lw=3, zorder=3, solid_capstyle="round")
    ax.text(x2+0.3, y, label, fontsize=9, color=color, va="center")

# ================= NOT GATE =================
# Layout idea: input column (button+10k) on the left, transistor in the
# middle, the 1 kOhm drops STRAIGHT onto the collector pad (shared pad),
# LED column immediately right. Only 6 jumpers.
fig, ax = plt.subplots(figsize=(10.5, 8))
N = 11
board(ax, N, 8, "NOT gate on perfboard — seen from the component side")
bus(ax, "A", N, "red", "+9 V bus (bare wire)")
bus(ax, "H", N, "black", "GND bus")
battery_wires(ax)
button(ax, (3,"B"), (3,"C"))
jumper(ax, (3,"B"), (3,"A"), "red", lift=0.45)
resistor(ax, (3,"C"), (3,"F"), "10 kΩ")                 # top leg shares the button pad
transistor(ax, (4,"G"), (5,"G"), (6,"G"), "2N2222")
jumper(ax, (3,"F"), (5,"G"), "#2980b9", lift=0.45)      # 10k -> Base
jumper(ax, (4,"G"), (4,"H"), "black", lift=0.35)        # Emitter -> GND
resistor(ax, (6,"B"), (6,"G"), "1 kΩ")                  # bottom leg shares the Collector pad
jumper(ax, (6,"B"), (6,"A"), "red", lift=0.45)
led(ax, (8,"D"), (8,"E"), "")
jumper(ax, (6,"G"), (8,"D"), "#27ae60", lift=0.8)       # output -> LED anode
resistor(ax, (8,"E"), (8,"G"), "470 Ω")                 # top leg shares the LED cathode pad
jumper(ax, (8,"G"), (8,"H"), "black", lift=0.35)
ax.text(N/2+0.5, -8.3,
    "where two parts meet on one silver pad, solder both leads into it\n"
    "green = output (collector) · blue = base drive · idle: LED on · pressed: LED off",
    ha="center", fontsize=10)
fig.savefig("not-gate-perfboard.png", dpi=140, bbox_inches="tight")

# ================= MULTIVIBRATOR =================
# Layout idea: each transistor's working parts sit ON its own pads:
# LED+470 column lands on the Collector pad, 47k column lands on the Base
# pad. Only the two capacitors (plus power/emitter) need jumpers.
fig, ax = plt.subplots(figsize=(13, 8.5))
N = 15
board(ax, N, 8, "Astable multivibrator on perfboard — seen from the component side")
bus(ax, "A", N, "red", "+9 V bus")
bus(ax, "H", N, "black", "GND bus")
battery_wires(ax)
# left half: Q1 E=(3,G) B=(4,G) C=(5,G)
transistor(ax, (3,"G"), (4,"G"), (5,"G"), "Q1")
jumper(ax, (3,"G"), (3,"H"), "black", lift=0.35)
resistor(ax, (4,"B"), (4,"G"), "47 kΩ", label_side="left")   # straight onto the Base pad
jumper(ax, (4,"B"), (4,"A"), "red", lift=0.45)
led(ax, (5,"B"), (5,"C"), "LED1")
jumper(ax, (5,"B"), (5,"A"), "red", lift=0.45)
resistor(ax, (5,"C"), (5,"G"), "470 Ω")                      # straight onto the Collector pad
# right half, mirrored: Q2 E=(13,G) B=(12,G) C=(11,G)  (flat side still
# toward you; the whole transistor is simply placed the other way round)
transistor(ax, (13,"G"), (12,"G"), (11,"G"), "Q2")
jumper(ax, (13,"G"), (13,"H"), "black", lift=0.35)
resistor(ax, (12,"B"), (12,"G"), "47 kΩ")
jumper(ax, (12,"B"), (12,"A"), "red", lift=0.45)
led(ax, (11,"B"), (11,"C"), "LED2")
jumper(ax, (11,"B"), (11,"A"), "red", lift=0.45)
resistor(ax, (11,"C"), (11,"G"), "470 Ω", label_side="left")
# capacitors in the middle; each + leg to a collector, − leg to the other base
cap(ax, (6,"E"), (8,"E"), "C1 10 µF")
jumper(ax, (5,"G"), (6,"E"), "#27ae60", lift=0.5)        # Q1 C -> C1 +
jumper(ax, (8,"E"), (12,"G"), "#27ae60", lift=0.7)       # C1 - -> Q2 B
cap(ax, (10,"F"), (8,"F"), "C2 10 µF")
jumper(ax, (11,"G"), (10,"F"), "#e67e22", lift=0.5)      # Q2 C -> C2 +
jumper(ax, (8,"F"), (4,"G"), "#e67e22", lift=0.7)        # C2 - -> Q1 B
ax.text(N/2+0.5, -8.3,
    "mirror-symmetric: LED+470 Ω sit on each collector pad, 47 kΩ on each base pad\n"
    "green = C1 path (Q1 collector → Q2 base) · orange = C2 path (Q2 collector → Q1 base)",
    ha="center", fontsize=10)
fig.savefig("multivibrator-perfboard.png", dpi=140, bbox_inches="tight")
print("boards drawn")
