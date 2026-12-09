import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

def read(path):
    with open(path) as f:
        return list(csv.DictReader(f))

build = read("benchmarks/results_build.csv")
query = read("benchmarks/results_query.csv")
sorted_rows = read("benchmarks/results_sorted.csv")

COLORS = {"list": "tab:red", "bst": "tab:blue", "avl": "tab:green"}

def series(rows, structure, xkey, ykey, **filt):
    pts = []
    for r in rows:
        if r["structure"] != structure:
            continue
        if any(r[k] != str(v) for k, v in filt.items()):
            continue
        pts.append((float(r[xkey]), float(r[ykey])))
    pts.sort()
    return [p[0] for p in pts], [p[1] for p in pts]

def plot(ax, rows, xkey, ykey, title, ylabel, structures=("list", "bst", "avl"),
         log=False, **filt):
    for s in structures:
        x, y = series(rows, s, xkey, ykey, **filt)
        ax.plot(x, y, marker="o", label=s.upper(), color=COLORS[s])
    ax.set_title(title)
    ax.set_xlabel("N (records)")
    ax.set_ylabel(ylabel)
    if log:
        ax.set_yscale("log")
    ax.grid(True, alpha=0.3)
    ax.legend()

# 1. Query time vs N (log scale)
fig, axes = plt.subplots(1, 2, figsize=(11, 4))
plot(axes[0], query, "n", "avg_query_ms", "Query time, vowel-swap, k=2",
     "ms per query (log)", log=True, qset="vowel", k=2)
plot(axes[1], query, "n", "avg_query_ms", "Query time, typos, k=2",
     "ms per query (log)", log=True, qset="typo", k=2)
fig.tight_layout()
fig.savefig("benchmarks/plot_query_time.png", dpi=150)

# 2. Build time and memory vs N
fig, axes = plt.subplots(1, 2, figsize=(11, 4))
plot(axes[0], build, "n", "build_ms", "Build time (random order)", "ms")
plot(axes[1], build, "n", "mem_mb", "Memory (counted in our classes)", "MB")
fig.tight_layout()
fig.savefig("benchmarks/plot_build_memory.png", dpi=150)

# 3. BST vs AVL on ascending input
fig, axes = plt.subplots(1, 2, figsize=(11, 4))
plot(axes[0], sorted_rows, "n", "build_ms", "Ascending-key build time", "ms",
     structures=("bst", "avl"))
plot(axes[1], sorted_rows, "n", "height", "Ascending-key tree height", "height",
     structures=("bst", "avl"))
fig.tight_layout()
fig.savefig("benchmarks/plot_sorted.png", dpi=150)

# 4. Recall vs k (N = 100000)
fig, ax = plt.subplots(figsize=(6, 4))
for qset, style in (("vowel", "-"), ("typo", "--")):
    x, y = series(query, "avl", "k", "recall", qset=qset, n=100000)
    ax.plot(x, y, style, marker="o", label="AVL/BST, " + qset)
ax.set_title("Recall vs k (N = 100,000)")
ax.set_xlabel("k")
ax.set_ylabel("recall (list = 1.0)")
ax.set_xticks([1, 2, 3])
ax.grid(True, alpha=0.3)
ax.legend()
fig.tight_layout()
fig.savefig("benchmarks/plot_recall.png", dpi=150)

print("saved 4 plots in benchmarks/")