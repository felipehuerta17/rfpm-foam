#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Make two publication-quality figures from UzA_inlet_outlet_X.csv:
1) X (conversion) vs time
2) c_avg (average outlet concentration) vs time

Usage:
    python plot_X_and_cavg.py path/to/UzA_inlet_outlet_X.csv

Notes:
- Only requires matplotlib.
- CSV must contain columns "time", "X", and "c_avg" (case-insensitive).
- If there are duplicate time rows, the last one is kept.
- Output figures are saved next to the CSV:
    <basename>_X_vs_time.(png|svg)
    <basename>_cavg_vs_time.(png|svg)
- Figure size is 9 cm x 9 cm (Elsevier-friendly), tick/label size 10.
"""

import sys, os, csv
import math
import matplotlib.pyplot as plt

def read_csv_minimal(path):
    """Read CSV with only stdlib; return dict with arrays for time, X, c_avg.
       Keeps last occurrence per time.
    """
    if not os.path.exists(path):
        raise FileNotFoundError(path)

    with open(path, 'r', newline='') as f:
        reader = csv.reader(f)
        try:
            header = next(reader)
        except StopIteration:
            raise RuntimeError("CSV is empty.")

        # Map headers (case-insensitive) to indices
        hmap = {h.strip().lower(): i for i, h in enumerate(header)}
        required = ["time", "x", "c_avg"]
        missing = [r for r in required if r not in hmap]
        if missing:
            raise RuntimeError(f"CSV must contain headers {required} (case-insensitive). Found: {header}")

        t_idx, x_idx, c_idx = hmap["time"], hmap["x"], hmap["c_avg"]

        # Keep last value per time
        by_time = {}
        for row in reader:
            if not row or len(row) <= max(t_idx, x_idx, c_idx):
                continue
            try:
                t = float(row[t_idx])
                X = float(row[x_idx])
                C = float(row[c_idx])
            except ValueError:
                # skip non-numeric rows (e.g., stray headers)
                continue
            by_time[t] = (X, C)

        times = sorted(by_time.keys())
        Xs = [by_time[t][0] for t in times]
        Cs = [by_time[t][1] for t in times]
        return times, Xs, Cs

def set_pub_style():
    """Dark-blue → gray, publication defaults."""
    deep_blue = "#0b3c6d"  # main curve
    mid_gray  = "#6e6e73"  # ticks/spines
    light_gray= "#d0d0d0"  # grid

    plt.rcParams.update({
        "font.size": 10,
        "axes.labelsize": 10,
        "xtick.labelsize": 10,
        "ytick.labelsize": 10,
        "axes.linewidth": 0.8,
        "axes.edgecolor": mid_gray,
        "grid.color": light_gray,
        "grid.linewidth": 0.6,
        "grid.alpha": 1.0,
        "xtick.color": mid_gray,
        "ytick.color": mid_gray,
        "lines.linewidth": 2.0,
        "legend.frameon": False,
        "savefig.bbox": "tight",
        "savefig.pad_inches": 0.02,
    })
    return deep_blue, mid_gray

def make_square_fig():
    """Return (fig, ax) for a 9cm x 9cm figure."""
    cm = 1/2.54
    fig, ax = plt.subplots(figsize=(9*cm, 9*cm), dpi=300)
    return fig, ax

def plot_series(times, values, ylabel, color, outfile_base):
    """Generic single-line plot with styling and saving."""
    fig, ax = make_square_fig()
    ax.plot(times, values, color=color, label=ylabel)

    ax.set_xlabel("Time / s")
    ax.set_ylabel(ylabel)

    ax.minorticks_on()
    ax.grid(True, which="major")
    ax.grid(True, which="minor", alpha=0.35)

    # y-range padding for aesthetics
    if values:
        vmin = min(values)
        vmax = max(values)
        if math.isfinite(vmin) and math.isfinite(vmax) and (vmax - vmin) > 0:
            pad = 0.05 * (vmax - vmin)
            ax.set_ylim(vmin - pad, vmax + pad)

    # Keep the single-line legend for clarity (optional)
    # ax.legend(loc="best")

    fig.tight_layout()
    fig.savefig(outfile_base + ".png", dpi=300)
    fig.savefig(outfile_base + ".svg")
    plt.close(fig)

def main():
    if len(sys.argv) < 2:
        print("Usage: python plot_X_and_cavg.py <path_to_csv>")
        sys.exit(1)

    csv_path = sys.argv[1]
    times, Xs, Cs = read_csv_minimal(csv_path)

    deep_blue, mid_gray = set_pub_style()

    # Base output names next to the CSV
    base_dir = os.path.dirname(os.path.abspath(csv_path))
    base_name = os.path.splitext(os.path.basename(csv_path))[0]

    # 1) X (conversion) vs time
    #    Show label as LaTeX r"$X$ (conversion)"
    out1 = os.path.join(base_dir, base_name + "_X_vs_time")
    plot_series(times, Xs, r"$X$ (conversion)", deep_blue, out1)

    # 2) c_avg (average concentration at outlet) vs time
    out2 = os.path.join(base_dir, base_name + "_cavg_vs_time")
    plot_series(times, Cs, r"$\bar{c}_{\mathrm{out}}$ / mol m$^{-3}$", "#7a7a7a", out2)

    print("Saved:")
    print(" ", out1 + ".png")
    print(" ", out1 + ".svg")
    print(" ", out2 + ".png")
    print(" ", out2 + ".svg")

if __name__ == "__main__":
    main()
