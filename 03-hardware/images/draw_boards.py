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

def jumper(ax, p1, p2, color, lift=0.9, lw=2.6, z=6):
    x1, y1 = hole(*p1); x2, y2 = hole(*p2)
    mx, my = (x1+x2)/2, (y1+y2)/2 + lift
    pp = Path([(x1,y1),(mx,my),(x2,y2)], [Path.MOVETO, Path.CURVE3, Path.CURVE3])
    ax.add_patch(mpatches.PathPatch(pp, fc="none", ec=color, lw=lw, zorder=z, capstyle="round"))
    pad(ax, *p1); pad(ax, *p2)

def resistor(ax, p1, p2, label, z=5):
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
    if abs(x2-x1) >= abs(y2-y1):
        ax.text(mx, my+0.45, label, ha="center", va="bottom", fontsize=9, zorder=z+3,
                bbox=dict(fc="white", ec="none", alpha=.7, pad=1))
    else:
        ax.text(mx+0.55, my, label, ha="left", va="center", fontsize=9, zorder=z+3,
                bbox=dict(fc="white", ec="none", alpha=.7, pad=1))
    pad(ax, *p1); pad(ax, *p2)

def led(ax, p_a, p_k, label, z=7):
    xa, ya = hole(*p_a); xk, yk = hole(*p_k)
    mx, my = (xa+xk)/2, (ya+yk)/2
    ax.plot([xa,xk],[ya,yk], color="#999", lw=2, zorder=z)
    ax.add_patch(Circle((mx, my), 0.42, fc="#e74c3c", ec="darkred", alpha=.85, zorder=z+1))
    ax.text(mx, my, "LED", ha="center", va="center", fontsize=7, color="white", zorder=z+2)
    ax.text(xa+0.42, ya, "+", fontsize=11, weight="bold", ha="left", va="center", zorder=z+2)
    if label:
        ax.text(mx+0.52, my-0.3, label, fontsize=9, ha="left", va="center", zorder=z+2)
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
    (xe, ye), (xb, yb), (xc, yc) = hole(*pE), hole(*pB), hole(*pC)
    mx = (xe+xc)/2
    top = yb + 1.05
    for x, y in [(xe,ye),(xb,yb),(xc,yc)]:
        ax.plot([x,x],[y,top-0.35], color="#999", lw=2, zorder=z)
    ax.add_patch(Wedge((mx, top-0.35), 0.75, 0, 180, fc="#333", ec="black", zorder=z+1))
    ax.text(mx, top-0.05, label, color="white", ha="center", fontsize=8, zorder=z+2)
    for x, t in [(xe,"E"),(xb,"B"),(xc,"C")]:
        ax.text(x, top-0.56, t, color="white", ha="center", fontsize=7, weight="bold", zorder=z+2)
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
fig, ax = plt.subplots(figsize=(11, 8))
N = 12
board(ax, N, 8, "NOT gate on perfboard — seen from the component side")
bus(ax, "A", N, "red", "+9 V bus (bare wire)")
bus(ax, "H", N, "black", "GND bus")
battery_wires(ax)
button(ax, (3,"B"), (3,"C"))
jumper(ax, (3,"B"), (3,"A"), "red", lift=0.45)
resistor(ax, (3,"D"), (3,"F"), "10 kΩ")
jumper(ax, (3,"C"), (3,"D"), "#2980b9", lift=0.4)
transistor(ax, (5,"G"), (6,"G"), (7,"G"), "2N2222")
jumper(ax, (3,"F"), (6,"G"), "#2980b9", lift=0.5)
jumper(ax, (5,"G"), (5,"H"), "black", lift=0.35)
resistor(ax, (9,"B"), (9,"E"), "1 kΩ")
jumper(ax, (9,"B"), (9,"A"), "red", lift=0.4)
jumper(ax, (9,"E"), (7,"G"), "#27ae60", lift=0.5)
led(ax, (11,"D"), (11,"E"), "")
jumper(ax, (9,"E"), (11,"D"), "#27ae60", lift=0.6)
resistor(ax, (11,"F"), (11,"G"), "470 Ω")
jumper(ax, (11,"E"), (11,"F"), "#2980b9", lift=0.35)
jumper(ax, (11,"G"), (11,"H"), "black", lift=0.35)
ax.text(N/2+0.5, -8.3,
    "green = output node (collector) · blue = signal hops · red/black = power buses\n"
    "idle: LED on · button pressed: LED off",
    ha="center", fontsize=10)
fig.savefig("not-gate-perfboard.png", dpi=140, bbox_inches="tight")

# ================= MULTIVIBRATOR =================
fig, ax = plt.subplots(figsize=(14, 8.5))
N = 16
board(ax, N, 8, "Astable multivibrator on perfboard — seen from the component side")
bus(ax, "A", N, "red", "+9 V bus")
bus(ax, "H", N, "black", "GND bus")
battery_wires(ax)
# left half: Q1 E=(2,G) B=(3,G) C=(4,G)
led(ax, (3,"B"), (3,"C"), "LED1")
jumper(ax, (3,"B"), (3,"A"), "red", lift=0.4)
resistor(ax, (3,"D"), (3,"F"), "470 Ω")
jumper(ax, (3,"C"), (3,"D"), "#2980b9", lift=0.35)
transistor(ax, (2,"G"), (3,"G"), (4,"G"), "Q1")
jumper(ax, (3,"F"), (4,"G"), "#27ae60", lift=0.4)
jumper(ax, (2,"G"), (2,"H"), "black", lift=0.35)
resistor(ax, (5,"B"), (5,"E"), "47 kΩ")
jumper(ax, (5,"B"), (5,"A"), "red", lift=0.4)
jumper(ax, (5,"E"), (3,"G"), "#8e44ad", lift=0.45)
# right half: Q2 E=(13,G) B=(14,G) C=(15,G)
led(ax, (14,"B"), (14,"C"), "LED2")
jumper(ax, (14,"B"), (14,"A"), "red", lift=0.4)
resistor(ax, (14,"D"), (14,"F"), "470 Ω")
jumper(ax, (14,"C"), (14,"D"), "#2980b9", lift=0.35)
transistor(ax, (13,"G"), (14,"G"), (15,"G"), "Q2")
jumper(ax, (14,"F"), (15,"G"), "#e67e22", lift=0.4)
jumper(ax, (13,"G"), (13,"H"), "black", lift=0.35)
resistor(ax, (12,"B"), (12,"E"), "47 kΩ")
jumper(ax, (12,"B"), (12,"A"), "red", lift=0.4)
jumper(ax, (12,"E"), (14,"G"), "#8e44ad", lift=0.45)
# capacitors crossing the middle
cap(ax, (6,"F"), (8,"F"), "C1 10 µF")
jumper(ax, (4,"G"), (6,"F"), "#27ae60", lift=0.5)
jumper(ax, (8,"F"), (14,"G"), "#27ae60", lift=1.3)
cap(ax, (10,"E"), (8,"E"), "C2 10 µF")
jumper(ax, (15,"G"), (10,"E"), "#e67e22", lift=1.3)
jumper(ax, (8,"E"), (3,"G"), "#e67e22", lift=1.3)
ax.text(N/2+0.5, -8.3,
    "green = Q1's collector signal · orange = Q2's collector signal · purple = base bias\n"
    "the two capacitors are the only parts that cross the middle",
    ha="center", fontsize=10)
fig.savefig("multivibrator-perfboard.png", dpi=140, bbox_inches="tight")
print("boards drawn")
