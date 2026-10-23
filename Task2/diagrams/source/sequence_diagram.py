"""Sequence diagram: a pedestrian presses the button (Task 2).

Shows one complete pass of loop() of traffic_light_pedestrian.ino, including the
switching of all lights. The coloured state markers on the TrafficLightSystem
lifeline are the states of state_machine.png.

Render:  python3 sequence_diagram.py        (writes ../sequence_diagram.png)
Needs:   matplotlib
"""
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyArrowPatch, FancyBboxPatch, Polygon, Rectangle

plt.rcParams["font.family"] = "DejaVu Sans"

W = 13.4
INK = "#1B2433"
LINE = "#2D3A4F"
GREY = "#8A93A3"

# key: (title, subtitle, x of lifeline, box width)
PARTS = {
    "P": ("Pedestrian", "«actor»", 1.3, 1.7),
    "B": ("PushButton", "pin 13", 3.8, 1.8),
    "S": ("TrafficLightSystem", "loop()", 6.7, 2.8),
    "C": ("CarLight", "pins 2, 3, 4", 9.4, 1.9),
    "L": ("PedestrianLight", "pins 5, 6", 11.8, 2.1),
}
X = {k: v[2] for k, v in PARTS.items()}

# same colours as the state machine diagram: fill, border
STATES = {
    "CarsGo": ("#E3F5E6", "#2E7D32"),
    "GreenBlink": ("#EEF8EF", "#2E7D32"),
    "ShortYellow": ("#FFF6CC", "#B8860B"),
    "NormalYellow": ("#FFF6CC", "#B8860B"),
    "PedestriansCross": ("#FDE4E4", "#C62828"),
    "PedestrianWarning": ("#FDE4E4", "#C62828"),
    "CarsGetReady": ("#FFE9D6", "#E65100"),
}

ops = []      # drawing operations, executed after the height is known
y = 2.55      # layout cursor (downwards)


def add(fn, *args):
    ops.append((fn, args))


# ---------------------------------------------------------------- drawing
def d_msg(ax, src, dst, yy, label, ret):
    x1, x2 = X[src], X[dst]
    d = 1 if x2 > x1 else -1
    start, end = x1 + d * 0.03, x2 - d * 0.03
    ax.add_patch(FancyArrowPatch((start, yy), (end, yy), arrowstyle="->" if ret else "-|>",
                                 mutation_scale=14, color=LINE, lw=1.4, ls=(0, (5, 3)) if ret else "-",
                                 shrinkA=0, shrinkB=0, zorder=5))
    ax.text((start + end) / 2, yy - 0.08, label, ha="center", va="bottom", fontsize=10, color=INK,
            zorder=6, bbox=dict(fc="white", ec="none", pad=1.0))


def d_self(ax, who, yy, label):
    x = X[who] + 0.03
    ax.plot([x, x + 0.5, x + 0.5], [yy, yy, yy + 0.38], color=LINE, lw=1.4, zorder=5)
    ax.add_patch(FancyArrowPatch((x + 0.5, yy + 0.38), (x, yy + 0.38), arrowstyle="-|>", mutation_scale=14,
                                 color=LINE, lw=1.4, shrinkA=0, shrinkB=0, zorder=5))
    ax.text(x + 0.65, yy + 0.19, label, ha="left", va="center", fontsize=10, color=INK, zorder=6,
            linespacing=1.25)


def d_state(ax, name, yy):
    fc, ec = STATES[name]
    cx, w, h = X["S"], 2.3, 0.42
    ax.add_patch(FancyBboxPatch((cx - w / 2, yy), w, h, boxstyle="round,pad=0,rounding_size=0.08",
                                fc=fc, ec=ec, lw=1.8, zorder=7))
    ax.text(cx, yy + h / 2, name, ha="center", va="center", fontsize=10, fontweight="bold", color=INK, zorder=8)


def d_note(ax, who, yy, text, w=1.9):
    ax.add_patch(FancyBboxPatch((X[who] - w / 2, yy), w, 0.42, boxstyle="round,pad=0,rounding_size=0.06",
                                fc="#F4F6FA", ec=LINE, lw=1.3, zorder=7))
    ax.text(X[who], yy + 0.21, text, ha="center", va="center", fontsize=9.5, color=INK, zorder=8)


def d_frag(ax, kind, cond, x1, x2, top, bot, elses):
    ax.add_patch(Rectangle((x1, top), x2 - x1, bot - top, fc="none", ec=LINE, lw=1.3, zorder=1.6))
    ax.add_patch(Polygon([(x1, top), (x1 + 0.75, top), (x1 + 0.75, top + 0.2), (x1 + 0.62, top + 0.33),
                          (x1, top + 0.33)], closed=True, fc="#E6EBF5", ec=LINE, lw=1.3, zorder=1.7))
    ax.text(x1 + 0.37, top + 0.16, kind, ha="center", va="center", fontsize=9.5, fontweight="bold",
            color=INK, zorder=1.8)
    label_box = dict(fc="white", ec="none", pad=1.5)  # keeps the lifeline from running through the text
    ax.text(x1 + 0.9, top + 0.16, f"[{cond}]", ha="left", va="center", fontsize=9.5, color=INK, zorder=1.8,
            bbox=label_box)
    for ye, econd in elses:
        ax.plot([x1, x2], [ye, ye], color=LINE, lw=1.2, ls=(0, (6, 4)), zorder=1.6)
        ax.text(x1 + 0.15, ye + 0.16, f"[{econd}]", ha="left", va="center", fontsize=9.5, color=INK, zorder=1.8,
                bbox=label_box)


# ---------------------------------------------------------------- layout
def msg(src, dst, label, ret=False):
    global y
    add(d_msg, src, dst, y, label, ret)
    y += 0.52


def self_msg(who, label):
    global y
    add(d_self, who, y, label)
    y += 0.9


def state(name):
    global y
    add(d_state, name, y)
    y += 0.8


def note(who, text, at=None):
    add(d_note, who, y - 0.8 if at is None else at, text)


def frag_begin(kind, cond, x1, x2):
    global y
    rec = {"kind": kind, "cond": cond, "x1": x1, "x2": x2, "top": y, "elses": []}
    y += 0.5
    return rec


def frag_else(rec, cond):
    global y
    rec["elses"].append((y - 0.2, cond))
    y += 0.3


def frag_end(rec):
    global y
    add(d_frag, rec["kind"], rec["cond"], rec["x1"], rec["x2"], rec["top"], y - 0.12, rec["elses"])
    y += 0.1


# ---------------------------------------------------------------- the interaction
state("CarsGo")
msg("S", "C", "green ON, yellow OFF, red OFF")
msg("S", "L", "red ON, green OFF")

poll = frag_begin("loop", "while (millis() - startTime < 10000)", 0.45, 9.0)
msg("S", "B", "digitalRead(13)")
msg("B", "S", "LOW", ret=True)
msg("P", "B", "presses the button")
msg("S", "B", "digitalRead(13)")
msg("B", "S", "HIGH", ret=True)
self_msg("S", "buttonPressed =\ntrue; break")
frag_end(poll)

alt = frag_begin("alt", "buttonPressed", 5.1, 10.55)
state("GreenBlink")
blink = frag_begin("loop", "2 times", 5.4, 10.25)
msg("S", "C", "green OFF (500 ms)")
msg("S", "C", "green ON (500 ms)")
frag_end(blink)
state("ShortYellow")
msg("S", "C", "green OFF, yellow ON (2 s)")
frag_else(alt, "no press for 10 s")
state("NormalYellow")
msg("S", "C", "green OFF, yellow ON (5 s)")
frag_end(alt)

state("PedestriansCross")
msg("S", "C", "yellow OFF, red ON")
msg("S", "L", "red OFF, green ON (10 s)")
note("P", "crosses the road", at=y - 0.52 - 0.3)

state("PedestrianWarning")
warn = frag_begin("loop", "3 times", 5.4, 12.95)
msg("S", "L", "green OFF (500 ms)")
msg("S", "L", "green ON (500 ms)")
frag_end(warn)

state("CarsGetReady")
msg("S", "L", "green OFF, red ON")
msg("S", "C", "red OFF, yellow ON (2 s)")
msg("S", "C", "yellow OFF")

state("CarsGo")
add(lambda ax, yy: ax.text(X["S"] + 1.3, yy + 0.21, "loop() starts again", ha="left", va="center",
                           fontsize=9.5, color=INK, style="italic"), y - 0.8)
bottom = y + 0.1

# ---------------------------------------------------------------- draw
fig, ax = plt.subplots(figsize=(W, bottom + 0.4))
ax.set_xlim(0, W)
ax.set_ylim(bottom + 0.4, 0)
ax.axis("off")

ax.text(W / 2, 0.5, "Sequence diagram: pedestrian presses the button", ha="center", va="center",
        fontsize=18, fontweight="bold", color="black")

TOP = 1.1
for key, (title, sub, x, w) in PARTS.items():
    ax.plot([x, x], [TOP + 0.8, bottom], color=GREY, lw=1.1, ls=(0, (5, 4)), zorder=1)
    ax.add_patch(FancyBboxPatch((x - w / 2, TOP), w, 0.8, boxstyle="round,pad=0,rounding_size=0.06",
                                fc="#EAF0FF", ec=LINE, lw=1.8, zorder=3))
    ax.text(x, TOP + 0.29, title, ha="center", va="center", fontsize=11, fontweight="bold", color=INK, zorder=4)
    ax.text(x, TOP + 0.58, sub, ha="center", va="center", fontsize=9.5, color=INK, zorder=4)

for fn, args in ops:
    fn(ax, *args)

out = Path(__file__).resolve().parent.parent / "sequence_diagram.png"
fig.savefig(out, dpi=125, bbox_inches="tight", facecolor="white")
print("wrote", out)
