# 🚀 Arjun Rocket Simulator

A 2D multi-stage rocket simulator written in C++ with a Python trajectory visualizer. You configure your rocket's stages, pick a target orbit, and the simulator calculates delta-V, burnout velocities, and the full flight path — which you can then visualize as an interactive plot.

![Rocket Trajectory](Screenshot.png)

---

## What It Does

- Build a multi-stage rocket (up to 4 stages) with custom structure mass, fuel mass, payload, and engine selection
- Choose a target orbit: LEO (300 km), MEO (20,000 km), or GEO (35,786 km)
- Select a real-world launch site — Kennedy Space Center, Baikonur, Xichang, Satish Dhawan, or Kourou — each with accurate latitude and Earth radius for orbital boost calculations
- Validates fuel ratio per stage and warns if there's too much dead weight
- Calculates required delta-V and checks thrust-to-weight ratio before allowing launch
- Simulates the full 2D trajectory with stage separation and ballistic arcs
- Deploys a satellite at apogee and adds it to a live satellite tracking list
- Comes pre-loaded with 3 real-world reference satellites (IRNSS-1A, Starlink-42, INSAT-4B)
- Saves trajectory to a `.txt` file and automatically launches the Python visualizer

---

## Project Structure

```
├── part2.c++         # C++ rocket simulator (main program)
├── traj.py           # Python trajectory visualizer (GUI)
├── test13.txt        # Sample trajectory output for testing the visualizer
└── README.md
```
## 💥 Example: Failed Simulation (4-Stage Crash)

Not every configuration makes it to orbit. Below is a trajectory from a 4-stage test (`Rocket: Arjun`) where insufficient upper-stage acceleration and inter-stage coasting caused the vehicle to lose altitude and crash at ~500 km downrange:

![Failed 4-Stage Trajectory](fail_case.jpg)

### Why It Crashed
- **Heavy 4-Stage Stack:** Carrying the extra dry mass of 4 stages reduced Stage 1 & 2 acceleration, causing Stage 1 burnout at ~25 km and Stage 2 apogee at only 61 km.
- **200s Inter-Stage Coast:** Between stage separations, the simulator models a 200-second ballistic coast under gravity (`-9.81 m/s²`) before the next stage ignites—draining vertical velocity before Stages 3 & 4 could circularize.
- **Result:** The vehicle re-entered the atmosphere and impacted at `X ≈ 500 km` instead of reaching orbital velocity.
---

## Menu Options

| Option | Description |
|--------|-------------|
| 1 | Add a rocket stage |
| 2 | Inspect or edit a stage |
| 3 | Select target orbit and launch site |
| 4 | Calculate delta-V and launch |
| 5 | View deployed satellites |
| 6 | Save rocket config to file |
| 7 | Exit |

---

## Requirements

### C++ Simulator
- A C++ compiler with C++11 support
- **macOS / Linux:** `g++` (comes with Xcode Command Line Tools or `build-essential`)
- **Windows:** MinGW or WSL recommended

### Python Visualizer
- Python 3.x
- `matplotlib` — install with:
```bash
pip install matplotlib
```
- `tkinter` — usually included with Python. If not:
```bash
# Ubuntu/Debian
sudo apt-get install python3-tk

# macOS (if using Homebrew Python)
brew install python-tk
```

---

## How to Run

### Step 1 — Compile
```bash
g++ -std=c++11 part2.c++ -o part2
```

### Step 2 — Run
```bash
./part2
```

Follow the menu:
1. Enter number of stages and rocket name
2. **Option 1** — add each stage (structure mass, fuel mass, engine)
3. **Option 3** — select orbit and launch site
4. **Option 4** — calculate delta-V, then launch if it reaches the target
5. When prompted, save the trajectory — the Python visualizer launches automatically

### Step 3 — Visualizer (manual)
If you want to load a saved trajectory separately:
```bash
python3 traj.py
# Enter your saved filename when prompted
```

The GUI shows:
- **Top plot:** Full trajectory across all stages
- **Bottom plot:** Zoomed view of Stages 1 & 2 (lower atmosphere)

---

## Quick Test (No Compilation Needed)

Try the visualizer instantly with the included sample file:

```bash
python3 traj.py
# Enter: test13.txt
```

This is a real 3-stage trajectory — Stages 1 and 2 boost through the lower atmosphere (~60 km and ~100 km), and Stage 3 follows a ballistic arc peaking at ~1,472 km altitude over ~8,700 km downrange.

---

## Engines Available

| Engine | ISP | Thrust |
|--------|-----|--------|
| Merlin 1D | 348s | 845,000 N |
| Raptor 2 | 350s | 2,300,000 N |
| RS-25 | 450s | 2,300,000 N |
| RD-180 | 452s | 4,150,000 N |
| F-1 (Saturn V) | 304s | 6,770,000 N |

---

## Data File Format

```
Stage Number: 1 X: 0.52 Y: 0.26 X vel: 100.5 Y vel: 50.2
```

Positions in **km**, velocities in **m/s**.

---

## 🚧 In Progress
- Satellite tracking (Option 5) — orbital position simulation coming soon

---

## Notes

- 2D flat-plane model (no Earth curvature)
- Gravity and drag losses included in delta-V calculation
- Launch site latitude affects orbital velocity boost from Earth's rotation
- Built because existing free simulators were either too expensive or required writing code just to use them
