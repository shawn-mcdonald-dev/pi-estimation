import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import math
from pathlib import Path

# config
RESULTS_DIR = Path("results")
TRUE_PI = math.pi

# load csv files
csv_files = sorted(RESULTS_DIR.glob("*.out"))

if not csv_files:
    raise FileNotFoundError("No CSV files found in results/ directory")

df = pd.concat((pd.read_csv(f) for f in csv_files), ignore_index=True)


df["pi_error"] = (df["pi_estimate"] - TRUE_PI).abs()

summary = (
    df.groupby("n")
      .agg(
          mean_time=("time_seconds", "mean"),
          std_time=("time_seconds", "std"),
          mean_error=("pi_error", "mean")
      )
      .reset_index()
)

# -------------------------------
# 1. Mean Runtime vs. n (with variability)
# -------------------------------
plt.figure()
plt.errorbar(
    summary["n"],
    summary["mean_time"],
    yerr=summary["std_time"],
    fmt='o-',
    capsize=4
)
plt.xlabel("Number of Terms (n)")
plt.ylabel("Mean Runtime (seconds)")
plt.title("Mean Runtime vs. n (with Standard Deviation)")
plt.grid(True)
plt.tight_layout()
plt.savefig("mean_runtime_vs_n.png", dpi=300)
plt.close()

# -------------------------------
# 2. Individual Runs vs. n
# -------------------------------
plt.figure()
plt.scatter(df["n"], df["time_seconds"])
plt.xlabel("Number of Terms (n)")
plt.ylabel("Runtime (seconds)")
plt.title("Individual Runtime Measurements vs. n")
plt.grid(True)
plt.tight_layout()
plt.savefig("individual_runs_vs_n.png", dpi=300)
plt.close()

# -------------------------------
# 4. Standard Deviation vs. n
# -------------------------------
plt.figure()
plt.plot(summary["n"], summary["std_time"], marker='o')
plt.xlabel("Number of Terms (n)")
plt.ylabel("Runtime Standard Deviation (seconds)")
plt.title("Runtime Variability vs. n")
plt.grid(True)
plt.tight_layout()
plt.savefig("stddev_vs_n.png", dpi=300)
plt.close()

# -------------------------------
# 6. Runtime vs. π Error (tradeoff plot)
# -------------------------------
plt.figure()
plt.scatter(df["time_seconds"], df["pi_error"])
plt.xlabel("Runtime (seconds)")
plt.ylabel("Absolute π Error")
plt.title("Runtime vs. π Estimation Error")
plt.grid(True)
plt.tight_layout()
plt.savefig("runtime_vs_pi_error.png", dpi=300)
plt.close()

print("Plots generated:")
print(" - mean_runtime_vs_n.png")
print(" - individual_runs_vs_n.png")
print(" - stddev_vs_n.png")
print(" - runtime_vs_pi_error.png")
