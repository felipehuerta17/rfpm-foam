# Case 1 — Square channel (base parameters)

This case simulates transport in a square channel with baseline operating conditions. It is set up to (a) run robustly in **serial or parallel**, and (b) generate clean **CSV outputs** and **publication-quality plots** for conversion and outlet concentration.

---

## What’s included

* **Solver:** `brinkmanPisoFoam`
* **Geometry:** square channel (extruded in *z*), steady inlet, outlet at the opposite side
* **Primary fields:** `U` (velocity), `A` (scalar concentration)
* **Key outputs (CSV):** time series of

  * `avg_inlet`  = ⟨Uz·A⟩ at the inlet (area-weighted)
  * `avg_outlet` = ⟨Uz·A⟩ at the outlet (area-weighted)
  * `X`          = conversion = $1 - \frac{\text{avg\_outlet}}{\text{avg\_inlet}}$
  * `c_avg`      = area-weighted average of concentration $A$ at the outlet

CSV is written to:

```
postProcessing/UzA_inlet_outlet_X/UzA_inlet_outlet_X.csv
```

(one file only, even in MPI runs)

---

## Running the case

### Serial

```bash
blockMesh
# (decomposePar not needed)
brinkmanPisoFoam | tee log
```

### Parallel (example: 8 ranks)

```bash
blockMesh
decomposePar -copyZero
mpirun -np 8 brinkmanPisoFoam -parallel | tee log
reconstructPar -latestTime
```

**Notes**

* Time stepping and solver write frequency are configured in `system/controlDict`.
* Dynamic `coded` functionObjects compile the first time they trigger; you’ll see a `dynamicCode/...so` build message at startup.

---

## Function objects

Two ready-to-use functionObjects are provided and enabled:

### 1) Outlet conversion & concentration (CSV writer)

**Where:** `system/controlDict/functions/outlet_UzA_avg`

**What it does**

* Computes ⟨Uz·A⟩ at **inlet** and **outlet**, conversion $X$, and outlet $\bar{c}$.
* **Write schedule** (independent of solver writes):

  ```text
  writeControl adjustableRunTime;
  writeInterval 0.01;   // writes every 0.01 s of simulated time
  ```
* **Parallel-safe:** reductions via `gSum`, file writing on **master rank only**.
* **Output:** `postProcessing/UzA_inlet_outlet_X/UzA_inlet_outlet_X.csv` (appends across restarts; header written once).

**Patch/field assumptions**

* Patch names: `inlet`, `outlet`
* Fields: `U` (vector), `A` (scalar)
* “Uz” = **global z-component**. If your outlet normal is not aligned with *z*, ask us to switch to **normal velocity** $U\cdot \hat{n}$.


---

## Plotting (publication quality)

### Quick start (two figures)

Requires only Python + `matplotlib`.

```bash
python3 plot_X_and_cavg.py postProcessing/UzA_inlet_outlet_X/UzA_inlet_outlet_X.csv
```

This generates **two square figures** (Elsevier-friendly **9 cm × 9 cm**, ticks/labels size **10**):

* `..._X_vs_time.(png|svg)` → Conversion $X$ vs time (dark navy line)
* `..._cavg_vs_time.(png|svg)` → $\bar{c}_{\mathrm{out}}$ vs time (neutral gray line)

The script:

* Sorts by time and **keeps the last** row on duplicates (common after restarts).
* Uses a dark-blue → gray style, light grid, minor ticks on.
* Saves PNG (**300 dpi**) and scalable SVG.

---

## Typical workflow

1. **Mesh & run**

   ```bash
   blockMesh
   mpirun -np 8 brinkmanPisoFoam -parallel | tee log
   ```
2. **Check CSV**

   ```
   postProcessing/UzA_inlet_outlet_X/UzA_inlet_outlet_X.csv
   ```
3. **Make figures**

   ```bash
   python3 plot_X_and_cavg.py postProcessing/UzA_inlet_outlet_X/UzA_inlet_outlet_X.csv
   ```

---

## Troubleshooting

* **No CSV file?**
  Ensure you’ve reached at least the first functionObject **write time** (0.01 s). The object runs only on its own schedule (`adjustableRunTime`, `writeInterval 0.01`).

* **Duplicate CSV lines in parallel?**
  The provided objects already gate I/O to the **master rank**. If you modified them, restore the `if (!Pstream::master()) return true;` guard.

* **CSV at `/postProcessing` (root)?**
  You likely built an absolute path accidentally. The included code “walks up” to the **base case** (dir that contains `system/`) before writing.

* **Different patch names / directions?**
  Update `patchName_i`, `patchName_o`, or switch from `Uz` to normal velocity $U\cdot \hat{n}$.

---

## Reproducibility tips

* Keep `system/controlDict` under version control; the dynamic `coded` blocks live in `system/controlDict/functions/…`.
* To force recompile of coded functionObjects, delete the `dynamicCode/` folder in the case root before re-running.
* CSV files **append** across runs; delete the old CSV if you want a fresh series.

---

## File map (key items)

```
system/
  controlDict
  controlDict/functions/
    outlet_UzA_avg            # coded: conversion + c_avg CSV
    lineInterfacialFlux       # coded: line flux sampling CSV
postProcessing/
  UzA_inlet_outlet_X/
    UzA_inlet_outlet_X.csv
  lineInterfacialFlux/
    lineInterfacialFlux.csv
plot_X_and_cavg.py            # two publication plots (X and c_avg)
plot_simple_X_vs_time.py      # minimal X-only plotter
```

---

Declaration of usage of AI: This document has been made following a series of prompts with ChatGPT 5 - Thinking (20/09/2025)