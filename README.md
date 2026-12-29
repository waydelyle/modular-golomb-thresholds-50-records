# Modular Golomb Ruler Threshold World Records E_c(k): 50 Unconditional Gap-Free Improvements

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Constructive, self-contained dataset establishing **50 strict improvements** to the published upper bounds on the cyclic existence threshold $E_c(k)$ for modular Golomb rulers (equivalently, cyclic symmetric configurations $v_k$) across orders $k = 30, 34\text{-}36, 38\text{-}83$.

These 50 world records improve **100% (46 / 46)** of Table 3 plus **4** rows of Table 2 in:

> A. A. Davydov, G. Faina, M. Giulietti, S. Marcugini, and F. Pambianco, "On constructions and parameters of symmetric configurations $v_k$," *Designs, Codes and Cryptography* **80**(1):125-147, 2016. DOI: [`10.1007/s10623-015-0070-x`](https://doi.org/10.1007/s10623-015-0070-x) (companion tables: [`arXiv:1312.3837`](https://arxiv.org/abs/1312.3837)).

![Modular Golomb ruler threshold world records E_c(k)](figures/diagnostic.png)

## Headline Verified Results

| Metric | Verified Value |
| :--- | :--- |
| **Strict $E_c(k)$ world records** | **50 / 50** orders (`k = 30, 34-36, 38-83`: 46/46 of Table 3 + 4 rows of Table 2) |
| **Explicit gap-free witnesses** | **25,587 / 25,587** (`25,537` finite-interval + `50` infinite-tail witnesses) |
| **Ordered nonzero differences verified** | **110,851,838** (`0` collisions, `0` modulus gaps) |
| **Unordered sums (with diagonal) verified** | **57,088,756** (`0` collisions) |
| **Exact ordinary Golomb tails ($2L + 1 = \text{tail}$)** | **50 / 50** (`slack = 0`, proving existence for all $v \ge \text{start}(k)$) |
| **Sum of threshold reductions** | **15,571** `(k, v)` pairs below prior published bounds (median `249`, mean `311.42`) |
| **Peak absolute threshold drop** | **847** at `k = 81` (`E_c(81): 11,396 -> 10,549`) |
| **Peak excess reduction over $k^2 - k + 1$** | **20.45%** at `k = 57` (excess `2,308 -> 1,836`; `k = 56`: `20.09%`; `k = 55`: `19.42%`; `k = 81`: `17.23%`) |
| **Hostile negative controls rejected** | **8 / 8** in standalone C++20 verifier |

### Scope and Candid Notes

- **Cyclic threshold $E_c(k)$ only:** All 50 bounds apply strictly to the cyclic existence threshold $E_c(k)$ (the least $t$ such that a $(v, k)$ modular Golomb ruler exists for every integer $v \ge t$), matching the cyclic $E_c(k)$ column in Davydov et al. (2016) Tables 2 and 3. They do not claim bounds on the unrestricted configuration threshold $E(k)$, least feasible moduli, or optimal ordinary Golomb ruler lengths $G(k)$.
- **Meaning of the 15,571 aggregate reduction:** The sum `15,571` counts `(k, v)` order-modulus pairs strictly below the prior published cyclic thresholds across all 50 improved orders. Individual pairs in some intervals were already known prior to closing the remaining gaps (for example, at $k = 30$, moduli `1219-1224` were already known and supplying `v = 1225` lowers $E_c(30)$ from `1226` to `1219`), so `15,571` measures total threshold reduction rather than 15,571 independent discoveries.
- **Constructive upper bounds:** Non-hits below a certified start establish no lower bound on $E_c(k)$. Full comparison across all 69 orders $k = 15\text{-}83$ (50 strict improvements, 17 matches, 2 incomplete) is preserved in [`data/comparison.csv`](data/comparison.csv).

## Repository Layout

```text
.
├── README.md                       # Overview, verification commands, and checksums
├── LICENSE                         # MIT License
├── SHA256SUMS                      # SHA-256 manifest for all tracked files + uncompressed witnesses.txt
├── .zenodo.json                    # Zenodo dataset metadata
├── paper/
│   └── summary.md                  # Full technical report and complete 50-row record table
├── data/
│   ├── bounds.txt                  # 50 certified intervals: "k start tail"
│   └── comparison.csv              # All 69 orders (k = 15..83) vs Davydov et al. (2016) Tables 2 & 3
├── witnesses/
│   └── witnesses.txt.gz            # All 25,587 canonical witnesses (gzip -9 -n, 1.0 MB compressed / 7.6 MB raw)
├── verification/
│   └── clean_verifier.cpp          # Standalone zero-dependency C++20 verifier + 8 hostile negative controls
└── figures/
    ├── diagnostic.png              # Publication figure of the 50-order sweep
    └── make_diagnostic.py          # Reproducible Matplotlib script to regenerate figures/diagnostic.png
```

## Independent C++20 Verification

No external libraries are required. Any C++20 compiler (`clang++` or `g++`) and `gzip` verify all 25,587 witnesses, all 50 exact `2L + 1` ordinary Golomb tails, and all 8 hostile negative controls in under two seconds:

```sh
# 1. Verify repository checksums
shasum -a 256 -c SHA256SUMS

# 2. Decompress witnesses to a temporary location and verify uncompressed SHA-256
gzip -dkc witnesses/witnesses.txt.gz > /tmp/witnesses_verify.txt
shasum -a 256 /tmp/witnesses_verify.txt
# Expected: 35dba839352266c50df5aa0917301e74a877e952cc3e1cf728264381e70a4ea2

# 3. Compile and run the standalone C++20 verifier (0 warnings)
clang++ -std=c++20 -O3 -Wall -Wextra verification/clean_verifier.cpp -o /tmp/clean_verifier
/tmp/clean_verifier data/bounds.txt /tmp/witnesses_verify.txt

# 4. Clean up temporary verification files
rm -f /tmp/clean_verifier /tmp/witnesses_verify.txt
```

To regenerate the figure from `data/comparison.csv` and `data/bounds.txt`:

```sh
python3 figures/make_diagnostic.py
```

## Witness Integrity Checksums

| Artifact | Size | SHA-256 |
| :--- | ---: | :--- |
| `data/bounds.txt` | 663 B | `6f36bb02eda37a2927b72d2c89cba5c557801d32b69f8945edf407309c51ae2a` |
| `data/comparison.csv` | 1,981 B | `a2ecbf2b7338c740de4ea80d2edb6c719d208300d5b46804acf596512f58bcc9` |
| `witnesses/witnesses.txt.gz` | 1,032,782 B | `3c0d28462c89f9f994520ff5d95fac5f2bab3650d831974e1774d2029ee7be4c` |
| `witnesses.txt` (uncompressed stream) | 7,991,374 B | `35dba839352266c50df5aa0917301e74a877e952cc3e1cf728264381e70a4ea2` |

(Exact byte sizes and hashes of all tracked files are recorded in [`SHA256SUMS`](SHA256SUMS).)

## Selected Highlights (Full 50-Row Table in [`paper/summary.md`](paper/summary.md))

| Order $k$ | Davydov et al. (2016) $E_c(k)$ | New Certified $E_c(k)$ | Drop | Excess Reduction | Exact Tail ($2L+1$) |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 30 | 1,226 | 1,219 | 7 | 1.97% | 1,361 |
| 55 | 5,195 | 4,763 | 432 | 19.42% | 5,197 |
| 56 | 5,341 | 4,887 | 454 | 20.09% | 5,451 |
| 57 | 5,501 | 5,029 | 472 | **20.45%** | 5,547 |
| 79 | 10,800 | 10,009 | 791 | 17.06% | 10,817 |
| 81 | 11,396 | 10,549 | **847** | 17.23% | 11,435 |
| 83 | 11,593 | 11,043 | 550 | 11.49% | 12,041 |

## Citation

If you use this dataset or verifier, please cite both this repository and the baseline tables of Davydov et al. (2016):

```bibtex
@dataset{lyle2026_modular_golomb_thresholds,
  author       = {Lyle, Wayde},
  title        = {Fifty Unconditional Gap-Free Modular Golomb Ruler Threshold World Records E\_c(k) Across 25,587 Exhaustively Verified Witnesses},
  year         = {2026},
  publisher    = {GitHub},
  url          = {https://github.com/waydelyle/modular-golomb-thresholds-50-records}
}

@article{davydov2016symmetric,
  author       = {Davydov, Alexander A. and Faina, Giorgio and Giulietti, Massimo and Marcugini, Stefano and Pambianco, Fernanda},
  title        = {On constructions and parameters of symmetric configurations $v_k$},
  journal      = {Designs, Codes and Cryptography},
  volume       = {80},
  number       = {1},
  pages        = {125--147},
  year         = {2016},
  doi          = {10.1007/s10623-015-0070-x}
}
```
