import numpy as np
import matplotlib.pyplot as plt
from collections import defaultdict

FNAME = "timings.txt"

# --------- load ----------
# Expected whitespace-separated columns:
# runtime  N  version  n_timesteps
raw = np.genfromtxt(FNAME, dtype=None, encoding=None)
raw = np.atleast_1d(raw)

if raw.dtype.names is not None:
    rt = raw[raw.dtype.names[0]].astype(float)
    N  = raw[raw.dtype.names[1]].astype(int)
    v  = raw[raw.dtype.names[2]].astype(str)
    ts = raw[raw.dtype.names[3]].astype(int)
else:
    rt = raw[:, 0].astype(float)
    N  = raw[:, 1].astype(int)
    v  = raw[:, 2].astype(str)
    ts = raw[:, 3].astype(int)

versions = sorted(set(v))
Ns_all   = sorted(set(N))
ts_all   = sorted(set(ts))

N_max  = max(Ns_all)
ts_max = max(ts_all)

print(f"Found versions: {versions}")
print(f"N values: {Ns_all[:5]} ... {Ns_all[-5:]}")
print(f"timesteps values: {ts_all}")
print(f"largest N = {N_max}, largest timesteps = {ts_max}")

# --------- group runtimes by (version, N, timesteps) ----------
groups = defaultdict(list)
for r, n, ver, t in zip(rt, N, v, ts):
    groups[(ver, int(n), int(t))].append(float(r))

# --------- stats: mean/std/count for each key ----------
stats = {}  # key -> (mean, std, count)
for key, arr in groups.items():
    arr = np.asarray(arr, dtype=float)
    mean = arr.mean()
    std = arr.std(ddof=1) if arr.size > 1 else 0.0
    stats[key] = (mean, std, arr.size)

# --------- helper: build a table for a fixed timesteps or fixed N ----------
def get_series_vs_N(fixed_ts):
    out = {ver: {"N": [], "mean": [], "std": [], "count": []} for ver in versions}
    for ver in versions:
        for n in sorted(set(N)):
            key = (ver, int(n), int(fixed_ts))
            if key in stats:
                m, s, c = stats[key]
                out[ver]["N"].append(n)
                out[ver]["mean"].append(m)
                out[ver]["std"].append(s)
                out[ver]["count"].append(c)
    for ver in versions:
        for k in out[ver]:
            out[ver][k] = np.asarray(out[ver][k])
    return out

def get_series_vs_ts(fixed_N):
    out = {ver: {"ts": [], "mean": [], "std": [], "count": []} for ver in versions}
    for ver in versions:
        for t in sorted(set(ts)):
            key = (ver, int(fixed_N), int(t))
            if key in stats:
                m, s, c = stats[key]
                out[ver]["ts"].append(t)
                out[ver]["mean"].append(m)
                out[ver]["std"].append(s)
                out[ver]["count"].append(c)
    for ver in versions:
        for k in out[ver]:
            out[ver][k] = np.asarray(out[ver][k])
    return out

# Choose what to hold fixed for plots:
# - For runtime vs N: pick the largest timestep (common)
TS_FOR_N_PLOT = ts_max
# - For runtime vs timesteps: pick the largest N (common)
N_FOR_TS_PLOT = N_max

# --------- Plot 1: runtime vs N at fixed timesteps ----------
seriesN = get_series_vs_N(TS_FOR_N_PLOT)

fig = plt.figure()
for ver in versions:
    if seriesN[ver]["N"].size == 0:
        continue
    plt.errorbar(seriesN[ver]["N"], seriesN[ver]["mean"],
                 yerr=seriesN[ver]["std"],
                 marker="o", capsize=3, label=ver)
    
# Add O(N^2) reference line
N_range = np.array(Ns_all)
# Scale to match the fastest version at the largest N
best_ver = min(versions, key=lambda ver: stats.get((ver, N_max, ts_max), (float('inf'),))[0])
ref_runtime = stats[(best_ver, N_max, TS_FOR_N_PLOT)][0]
n2_line = 0.65*ref_runtime * (N_range / N_max) ** 2
plt.plot(N_range, n2_line, 'k--', alpha=0.5, label='O(N²) reference')

plt.xlabel("N")
plt.ylabel("Runtime (s)")
plt.title(f"Runtime vs N (mean ± std), timesteps={TS_FOR_N_PLOT}")
plt.grid(True, linestyle="--", linewidth=0.5)
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.tight_layout()

fig.savefig("runtime_vs_N.png", dpi=300)
plt.close(fig)

# --------- Plot 2: runtime vs timesteps at fixed N ----------
seriest = get_series_vs_ts(N_FOR_TS_PLOT)

fig = plt.figure()
for ver in versions:
    if seriest[ver]["ts"].size == 0:
        continue
    plt.errorbar(seriest[ver]["ts"], seriest[ver]["mean"],
                 yerr=seriest[ver]["std"],
                 marker="o", capsize=3, label=ver)

plt.xlabel("n_timesteps")
plt.ylabel("Runtime (s)")
plt.title(f"Runtime vs n_timesteps (mean ± std), N={N_FOR_TS_PLOT}")
plt.grid(True, linestyle="--", linewidth=0.5)
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.tight_layout()

fig.savefig("runtime_vs_timesteps.png", dpi=300)
plt.close(fig)


# --------- Optional: check linearity by plotting runtime per timestep ----------
fig = plt.figure()
for ver in versions:
    if seriest[ver]["ts"].size == 0:
        continue
    mean_per_step = seriest[ver]["mean"] / seriest[ver]["ts"]
    std_per_step  = seriest[ver]["std"]  / seriest[ver]["ts"]
    plt.errorbar(seriest[ver]["ts"], mean_per_step,
                 yerr=std_per_step,
                 marker="o", capsize=3, label=ver)

plt.xlabel("n_timesteps")
plt.ylabel("Runtime / timestep (s)")
plt.title(f"Runtime per timestep vs n_timesteps, N={N_FOR_TS_PLOT}")
plt.grid(True, linestyle="--", linewidth=0.5)
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.tight_layout()

fig.savefig("runtime_per_timestep.png", dpi=300)
plt.close(fig)

# --------- Print summaries ----------

# Find the fastest version at largest N, largest timesteps
best_ver = min(versions, key=lambda ver: stats.get((ver, N_max, ts_max), (float('inf'),))[0])
print(f"\nBest version: {best_ver}")

# Fit log(runtime) vs log(N) to get exponent
data = seriesN[best_ver]
if len(data["N"]) >= 2:
    log_N = np.log(data["N"])
    log_t = np.log(data["mean"])
    slope, intercept = np.polyfit(log_N, log_t, 1)
    print(f"Complexity: O(N^{slope:.2f})")

summary_file = "summary_stats.txt"

with open(summary_file, "w") as f:
    f.write("Benchmark summary\n")
    f.write("=================\n\n")

    f.write(f"Largest N = {N_max} (timesteps={TS_FOR_N_PLOT})\n")
    for ver in versions:
        key = (ver, int(N_max), int(TS_FOR_N_PLOT))
        if key in stats:
            m, s, c = stats[key]
            line = f"{ver}: mean={m:.6g} s, std={s:.6g} s, runs={c}\n"
        else:
            line = f"{ver}: no data\n"

        print("  " + line.strip())
        f.write("  " + line)

    f.write("\n")

    f.write(f"Largest timesteps = {ts_max} (N={N_FOR_TS_PLOT})\n")
    for ver in versions:
        key = (ver, int(N_FOR_TS_PLOT), int(ts_max))
        if key in stats:
            m, s, c = stats[key]
            line = f"{ver}: mean={m:.6g} s, std={s:.6g} s, runs={c}\n"
        else:
            line = f"{ver}: no data\n"

        print("  " + line.strip())
        f.write("  " + line)