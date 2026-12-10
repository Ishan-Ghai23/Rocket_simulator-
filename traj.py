import tkinter as tk
from matplotlib.figure import Figure
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg

rocket_name = "Arjun"
results = []
filename = input("Enter the File name: ")

with open(filename) as f:
    for line in f:
        line = line.strip()
        if not line:
            continue
        parts = line.split()
        stage = int(parts[2])
        x = float(parts[4])
        y = float(parts[6])
        results.append((stage, x, y))

root = tk.Tk()
root.title("Rocket Trajectory GUI")
root.geometry("1200x900")

tk.Label(root, text="Rocket Trajectory GUI", font=("Arial", 14, "bold")).pack()
tk.Label(root, text=f"Rocket: {rocket_name}", font=("Arial", 11)).pack()

frame = tk.Frame(root)
frame.pack(fill="both", expand=True)

fig = Figure(figsize=(11, 9), dpi=100)

# Main plot - all stages
ax = fig.add_subplot(211)
# Zoomed plot - stages 1 & 2
ax2 = fig.add_subplot(212)

colors = {1: "blue", 2: "orange", 3: "green", 4: "red"}
labels_added = set()

for stage, x, y in results:
    color = colors.get(stage, "red")
    label = f"Stage {stage}" if stage not in labels_added else ""
    ax.plot(x, y, marker='o', color=color, markersize=2, label=label)
    labels_added.add(stage)
    if stage in [1, 2]:
        ax2.plot(x, y, marker='o', color=color, markersize=2)

xs = [x for _, x, _ in results]
ys = [y for _, _, y in results]

ax.set_xlim(0, max(xs) * 1.1)
ax.set_ylim(0, max(ys) * 1.1)
ax.set_xlabel("X (km)")
ax.set_ylabel("Y / Altitude (km)")
ax.set_title("Rocket Trajectory - All Stages")
ax.axhline(0, color='black', linewidth=0.8)
ax.axvline(0, color='black', linewidth=0.8)
ax.legend()
ax.grid(True, linestyle='--', alpha=0.5)

ax2.set_xlim(0, 700)
ax2.set_ylim(0, 120)
ax2.set_xlabel("X (km)")
ax2.set_ylabel("Y / Altitude (km)")
ax2.set_title("Stages 1 & 2 (Zoomed)")
ax2.axhline(0, color='black', linewidth=0.8)
ax2.axvline(0, color='black', linewidth=0.8)
ax2.grid(True, linestyle='--', alpha=0.5)

fig.tight_layout(pad=2.0)

canvas = FigureCanvasTkAgg(fig, master=frame)
canvas.draw()
canvas.get_tk_widget().pack(fill="both", expand=True)

root.mainloop()