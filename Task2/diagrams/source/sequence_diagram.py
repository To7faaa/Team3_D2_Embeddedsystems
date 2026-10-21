"""UML sequence diagram: pedestrian presses the button (Task 2).

Render:  python3 sequence_diagram.py      (writes ../sequence_diagram.png)
Needs:   matplotlib
"""
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyArrowPatch, FancyBboxPatch, Rectangle

plt.rcParams["font.family"] = "DejaVu Sans"

W, H = 13.0, 16.9
INK = "#1B2433"
LINE = "#2D3A4F"

# lifeline x positions and box widths
PARTS = {
    "Pedestrian": (1.4, 1.7),
    "PushButton": (4.0, 1.8),
    "TrafficLightController": (6.9, 2.7),
    "CarLight": (9.5, 1.5),
    "PedestrianLight": (11.8, 2.0),
}
X = {name: v[0] for name, v in PARTS.items()}

STATE_STYLE = {  # fill, border  (same colours as the state machine diagram)
    "CAR_GREEN": ("#E3F5E6", "#2E7D32"),
    "CAR_YELLOW": ("#FFF6CC", "#B8860B"),
    "PED_GREEN": ("#FDE4E4", "#C62828"),
    "PED_BLINK": ("#FDE4E4", "#C62828"),
    "CAR_PREPARE": ("#FFE9D6", "#E65100"),
}

fig, ax = plt.subplots(figsize=(W, H))
ax.set_xlim(0, W)
ax.set_ylim(H, 0)
ax.axis("off")

ax.text(W / 2, 0.55, "Sequence diagram: pedestrian presses the button",
        ha="center", va="center", fontsize=18, fontweight="bold", color="black")

# ---------- participants and lifelines ----------
TOP, BOTTOM = 1.35, H - 0.4
for name, (x, w) in PARTS.items():
    ax.plot([x, x], [TOP + 0.55, BOTTOM], color="#8A93A3", lw=1.1, ls=(0, (5, 4)), zorder=1)
    ax.add_patch(FancyBboxPatch((x - w / 2, TOP), w, 0.55, boxstyle="round,pad=0,rounding_size=0.06",
                                fc="#EAF0FF", ec=LINE, lw=1.8, zorder=3))
    ax.text(x, TOP + 0.275, name, ha="center", va="center", fontsize=11, fontweight="bold", color=INK, zorder=4)

# controller runs loop() for the whole time -> long activation bar
ax.add_patch(Rectangle((X["TrafficLightController"] - 0.09, 2.2), 0.18, BOTTOM - 2.2 - 0.3,
                       fc="white", ec=LINE, lw=1.3, zorder=2))


def activation(name, y, h=0.38):
    ax.add_patch(Rectangle((X[name] - 0.08, y - h / 2), 0.16, h, fc="white", ec=LINE, lw=1.3, zorder=2))


def message(src, dst, y, label, ret=False, label_dx=0.0):
    x1, x2 = X[src], X[dst]
    d = 1 if x2 > x1 else -1
    start = x1 + d * 0.09
    end = x2 - d * 0.08
    arrow = FancyArrowPatch((start, y), (end, y), arrowstyle="->" if ret else "-|>", mutation_scale=15,
                            color=LINE, lw=1.5, ls=(0, (5, 3)) if ret else "-", shrinkA=0, shrinkB=0, zorder=5)
    ax.add_patch(arrow)
    if not ret:
        activation(dst, y) if dst != "TrafficLightController" else None
    ax.text((start + end) / 2 + label_dx, y - 0.1, label, ha="center", va="bottom", fontsize=10.5, color=INK, zorder=6)


def self_message(name, y, label):
    x = X[name] + 0.09
    ax.plot([x, x + 0.55, x + 0.55], [y, y, y + 0.38], color=LINE, lw=1.5, zorder=5)
    ax.add_patch(FancyArrowPatch((x + 0.55, y + 0.38), (x + 0.0, y + 0.38), arrowstyle="-|>", mutation_scale=15,
                                 color=LINE, lw=1.5, shrinkA=0, shrinkB=0, zorder=5))
    ax.text(x + 0.7, y + 0.19, label, ha="left", va="center", fontsize=10.5, color=INK, zorder=6)


def state_note(y, state, line2, width=3.5):
    fc, ec = STATE_STYLE[state]
    cx = X["TrafficLightController"]
    ax.add_patch(FancyBboxPatch((cx - width / 2, y), width, 0.78, boxstyle="round,pad=0,rounding_size=0.08",
                                fc=fc, ec=ec, lw=2.0, zorder=7))
    ax.text(cx, y + 0.24, f"state {state}", ha="center", va="center", fontsize=10.5, fontweight="bold",
            color=INK, zorder=8)
    ax.text(cx, y + 0.55, line2, ha="center", va="center", fontsize=9.5, color=INK, zorder=8)


# ---------- the interaction ----------
message("Pedestrian", "PushButton", 2.7, "press")
message("TrafficLightController", "PushButton", 3.45, "isPressed()")
message("PushButton", "TrafficLightController", 3.9, "HIGH (pressed)", ret=True)
self_message("TrafficLightController", 4.4, "pedRequested = true")

state_note(5.35, "CAR_GREEN", "green lasts at least 10 s (R3)")

message("TrafficLightController", "CarLight", 6.6, "show(yellow)")
message("TrafficLightController", "PedestrianLight", 7.2, "show(red)")
state_note(7.75, "CAR_YELLOW", "after(5 s)")

message("TrafficLightController", "CarLight", 9.0, "show(red)")
message("TrafficLightController", "PedestrianLight", 9.55, "show(green)")

# pedestrian crosses
ax.add_patch(FancyBboxPatch((X["Pedestrian"] - 0.85, 9.35), 1.7, 0.5, boxstyle="round,pad=0,rounding_size=0.06",
                            fc="#F4F6FA", ec=LINE, lw=1.4, zorder=7))
ax.text(X["Pedestrian"], 9.6, "crosses the road", ha="center", va="center", fontsize=10, color=INK, zorder=8)
state_note(10.0, "PED_GREEN", "after(10 s)")

message("TrafficLightController", "PedestrianLight", 11.35, "blink green (500 ms)")
state_note(11.8, "PED_BLINK", "after(3 s)")

message("TrafficLightController", "PedestrianLight", 13.15, "show(red)")
message("TrafficLightController", "CarLight", 13.7, "show(red + yellow)")
state_note(14.15, "CAR_PREPARE", "after(2 s)")

message("TrafficLightController", "CarLight", 15.45, "show(green)")
state_note(15.9, "CAR_GREEN", "cycle complete")

out = Path(__file__).resolve().parent.parent / "sequence_diagram.png"
fig.savefig(out, dpi=130, bbox_inches="tight", facecolor="white")
print("wrote", out)
