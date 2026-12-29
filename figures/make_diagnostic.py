#!/usr/bin/env python3
"""Generate publication-grade diagnostic figure for the 50-order E_c(k) world-record sweep."""

from pathlib import Path
import csv
import io

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter
from PIL import Image


def main() -> None:
    repo_root = Path(__file__).resolve().parent.parent
    comp_path = repo_root / "data" / "comparison.csv"
    out_path = repo_root / "figures" / "diagnostic.png"

    with comp_path.open("r", encoding="utf-8", newline="") as fh:
        rows = list(csv.DictReader(fh))

    sweep = [r for r in rows if int(r["k"]) >= 30]
    strict = [r for r in sweep if r["status"] == "strict"]

    k_all = [int(r["k"]) for r in sweep]
    old_ex_all = [int(r["published_Ec_upper"]) - (int(r["k"]) ** 2 - int(r["k"]) + 1) for r in sweep]
    new_ex_all = [int(r["local_start"]) - (int(r["k"]) ** 2 - int(r["k"]) + 1) for r in sweep]

    k_str = [int(r["k"]) for r in strict]
    pct_str = [
        100.0 * int(r["reduction"]) / (int(r["published_Ec_upper"]) - (int(r["k"]) ** 2 - int(r["k"]) + 1))
        for r in strict
    ]

    navy = "#142c46"
    blue = "#146382"
    teal = "#007b70"
    amber = "#c44d1a"
    slate = "#5b6d80"
    grid = "#e1e8ef"
    shade = "#cde7e4"

    plt.rcParams.update({
        "font.family": "DejaVu Sans",
        "font.size": 9.5,
        "text.color": navy,
        "axes.labelcolor": navy,
        "xtick.color": slate,
        "ytick.color": slate,
        "axes.spines.top": False,
        "axes.spines.right": False,
        "axes.edgecolor": "#c5d2de",
        "xtick.major.size": 3,
        "ytick.major.size": 0,
    })

    fig = plt.figure(figsize=(11.2, 6.5), facecolor="white")

    # Header
    fig.text(
        0.055, 0.945,
        "Modular Golomb Ruler Threshold World Records $E_c(k)$",
        fontsize=16.5, fontweight="bold", color=navy,
    )
    fig.text(
        0.055, 0.903,
        "50 unconditional gap-free improvements over Davydov et al. (2016) (k = 30, 34-36, 38-83: 46/46 Table 3 + 4 Table 2)",
        fontsize=10.2, color=slate,
    )

    # Panel A (Left): Threshold excess over k^2 - k + 1 (Davydov 2016 vs New E_c(k))
    ax1 = fig.add_axes([0.068, 0.355, 0.415, 0.475])
    ax1.set_axisbelow(True)
    ax1.grid(axis="y", color=grid, lw=0.8)
    ax1.spines["left"].set_visible(False)

    ax1.fill_between(k_all, new_ex_all, old_ex_all, color=shade, alpha=0.85, label="Certified reduction band")
    ax1.plot(
        k_all, old_ex_all, color=slate, lw=1.6, ls="--",
        marker="o", ms=2.6, label="Davydov et al. (2016) $E_c(k)$",
    )
    ax1.plot(
        k_all, new_ex_all, color=teal, lw=2.0,
        marker="o", ms=2.8, label="New certified $E_c(k)$",
    )

    # Highlight peak absolute drop at k = 81
    idx81 = k_all.index(81)
    y81_old, y81_new = old_ex_all[idx81], new_ex_all[idx81]
    ax1.plot([81, 81], [y81_new, y81_old], color=amber, lw=2.6, zorder=5)
    ax1.scatter([81, 81], [y81_new, y81_old], color=amber, s=26, zorder=6)
    ax1.annotate(
        "Peak drop: -847 at k = 81\n(11,396 -> 10,549)",
        xy=(81, (y81_old + y81_new) / 2),
        xytext=(56.5, 4350),
        fontsize=8.4, fontweight="bold", color=amber,
        arrowprops={"arrowstyle": "->", "color": amber, "lw": 1.2, "connectionstyle": "arc3,rad=-0.12"},
        bbox={"boxstyle": "round,pad=0.3", "fc": "#fff6f2", "ec": amber, "lw": 0.9},
    )

    ax1.set_title("A. Threshold Excess Above $k^2 - k + 1$ (k = 30..83)", loc="left", fontsize=10.5, fontweight="bold", pad=10)
    ax1.set_xlabel("Order (number of marks), k", labelpad=5)
    ax1.set_ylabel("Excess $E_c(k) - (k^2 - k + 1)$", labelpad=6)
    ax1.set_xlim(28.5, 84.8)
    ax1.set_ylim(0, 5400)
    ax1.set_xticks([30, 40, 50, 60, 70, 81])
    ax1.yaxis.set_major_formatter(FuncFormatter(lambda x, _: f"{int(x):,}"))
    ax1.legend(loc="upper left", frameon=True, facecolor="white", edgecolor=grid, fontsize=8.4)

    # Panel B (Right): Relative % excess reduction over k^2 - k + 1
    ax2 = fig.add_axes([0.555, 0.355, 0.41, 0.475])
    ax2.set_axisbelow(True)
    ax2.grid(axis="y", color=grid, lw=0.8)
    ax2.spines["left"].set_visible(False)

    bar_colors = []
    for k in k_str:
        if k == 57:
            bar_colors.append(amber)
        elif k in (55, 56, 81):
            bar_colors.append(teal)
        else:
            bar_colors.append(blue)

    ax2.bar(k_str, pct_str, color=bar_colors, width=0.78, edgecolor="none")

    ax2.annotate(
        "Peak: 20.45% at k = 57\n(excess 2,308 -> 1,836)",
        xy=(57, 20.45),
        xytext=(31.2, 20.6),
        fontsize=8.6, fontweight="bold", color=amber,
        arrowprops={"arrowstyle": "->", "color": amber, "lw": 1.2, "connectionstyle": "arc3,rad=-0.08"},
        bbox={"boxstyle": "round,pad=0.3", "fc": "#fff6f2", "ec": amber, "lw": 0.9},
    )
    ax2.annotate(
        "k = 56: 20.09%\nk = 55: 19.42%",
        xy=(55.5, 19.7),
        xytext=(31.2, 15.6),
        fontsize=8.1, color=teal, fontweight="bold",
        arrowprops={"arrowstyle": "->", "color": teal, "lw": 1.0, "connectionstyle": "arc3,rad=0.08"},
    )
    ax2.annotate(
        "k = 81: 17.23%\n(-847 drop)",
        xy=(81, 17.23),
        xytext=(66.5, 20.6),
        fontsize=8.2, color=teal, fontweight="bold",
        arrowprops={"arrowstyle": "->", "color": teal, "lw": 1.0, "connectionstyle": "arc3,rad=-0.12"},
    )

    ax2.set_title("B. Relative Reduction of Excess Over $k^2 - k + 1$", loc="left", fontsize=10.5, fontweight="bold", pad=10)
    ax2.set_xlabel("Order (number of marks), k", labelpad=5)
    ax2.set_ylabel("Excess reduction (%)", labelpad=5)
    ax2.set_xlim(28.5, 84.8)
    ax2.set_ylim(0, 24.5)
    ax2.set_xticks([30, 40, 50, 57, 70, 81])
    ax2.yaxis.set_major_formatter(FuncFormatter(lambda y, _: f"{int(y)}%"))

    # Panel C (Bottom strip): Self-contained gap-free certificate architecture for k = 81 + global verification receipts
    ax3 = fig.add_axes([0.055, 0.105, 0.91, 0.15])
    ax3.set_xlim(10480, 11700)
    ax3.set_ylim(0, 1.45)
    ax3.axis("off")

    ax3.text(
        10480, 1.24,
        "C. Self-Contained Gap-Free Certificate Architecture (Example: k = 81, Peak Reduction -847)",
        fontsize=10.2, fontweight="bold", color=navy,
    )

    # Bar segments
    ax3.barh(0.62, 11396 - 10549, left=10549, height=0.42, color=teal, edgecolor="none")
    ax3.barh(0.62, 11435 - 11396, left=11396, height=0.42, color=blue, edgecolor="none")
    ax3.annotate(
        "", xy=(11690, 0.62), xytext=(11435, 0.62),
        arrowprops={"arrowstyle": "->", "color": navy, "lw": 2.0},
    )

    ax3.text(
        (10549 + 11396) / 2, 0.62,
        "847 newly certified moduli below Davydov et al. (2016)",
        color="white", ha="center", va="center", fontsize=9.1, fontweight="bold",
    )
    ax3.text(11562, 0.92, "All integer v >= 11,435", color=navy, ha="center", va="bottom", fontsize=8.8, fontweight="bold")
    ax3.text(11562, 0.72, "(ordinary Golomb L = 5,717)", color=slate, ha="center", va="bottom", fontsize=7.9)

    ax3.text(10549, 0.25, "10,549\nNew E_c(81)", ha="center", va="top", fontsize=8.4, fontweight="bold", color=teal)
    ax3.text(11391, 0.25, "11,396\nPrior bound", ha="right", va="top", fontsize=8.4, fontweight="bold", color=blue)
    ax3.text(11440, 0.25, "11,435 = 2L+1\nExact tail (slack=0)", ha="left", va="top", fontsize=8.4, fontweight="bold", color=navy)

    # Footer verification summary strip
    fig.text(
        0.055, 0.032,
        "Verification: 25,587/25,587 witnesses (25,537 finite + 50 exact 2L+1 tails, slack = 0)  |  110,851,838 diffs & 57,088,756 sums (0 collisions, 0 gaps)  |  Sum: 15,571 (k, v) pairs, median: 249",
        fontsize=7.6, color=slate,
    )

    # Render to PNG buffer and optimize cleanly to keep well under 150 KB while staying razor-sharp
    buf = io.BytesIO()
    fig.savefig(buf, format="png", dpi=175, facecolor="white")
    plt.close(fig)
    buf.seek(0)

    img = Image.open(buf).convert("RGB")
    quantized = img.quantize(colors=96, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    quantized.save(out_path, format="PNG", optimize=True, compress_level=9)
    size_bytes = out_path.stat().st_size
    print(f"Wrote {out_path} ({size_bytes:,} bytes, {img.width}x{img.height})")


if __name__ == "__main__":
    main()
