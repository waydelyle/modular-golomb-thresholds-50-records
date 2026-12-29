# Fifty Unconditional Gap-Free Modular Golomb Ruler Threshold World Records E_c(k)

## Abstract

We report **50 strict improvements** to the published upper bounds on the cyclic existence threshold $E_c(k)$ for modular Golomb rulers (equivalently, cyclic symmetric configurations $v_k$) across orders $k \in \{30, 34, 35, 36\} \cup \{38, 39, \dots, 83\}$. These results improve all **46 / 46** rows of Table 3 and **4** rows of Table 2 in Davydov, Faina, Giulietti, Marcugini, and Pambianco (*Designs, Codes and Cryptography* 80(1):125-147, 2016, `doi:10.1007/s10623-015-0070-x`).

Every improved order is certified unconditionally and without gaps for all integers $v \ge \text{start}(k)$ by an explicit witness set of **25,587** modular Golomb rulers (`25,537` finite-interval witnesses plus `50` infinite-tail witnesses). All **50 / 50** tail witnesses are valid ordinary Golomb rulers in $\mathbb{Z}$ whose span $L$ satisfies $2L + 1 = \text{tail}(k)$ (`slack = 0`), proving existence for every integer modulus $v \ge \text{tail}(k)$ directly. Independent C++20 verification checks all `110,851,838` ordered nonzero differences and `57,088,756` unordered sums (including diagonal) with `0` collisions and `0` modulus gaps.

The largest absolute threshold reduction is **847** at $k = 81$ ($E_c(81) \le 10,549$, down from `11,396`). Relative to the pigeonhole lower bound $k^2 - k + 1$, the largest excess reduction is **20.45%** at $k = 57$ (excess `2,308` reduced to `1,836`), followed by `20.09%` at $k = 56$, `19.42%` at $k = 55$, and `17.23%` at $k = 81$. Across all 50 improved orders, the sum of threshold reductions is **15,571** `(k, v)` pairs below prior published bounds (median `249`, mean `311.42`).

![Modular Golomb ruler threshold world records E_c(k)](../figures/diagnostic.png)

## 1. Definitions and Scope

A **$(v, k)$ modular Golomb ruler** (also called a modular Sidon set in $\mathbb{Z}_v$) is a $k$-element subset $A = \{a_1, \dots, a_k\} \subset \mathbb{Z}_v$ such that all $k(k-1)$ ordered differences
$$a_i - a_j \pmod{v} \qquad (1 \le i \ne j \le k)$$
are nonzero and pairwise distinct. Equivalently, all $k(k+1)/2$ unordered sums $a_i + a_j \pmod{v}$ ($1 \le i \le j \le k$, including the diagonal $i = j$) are pairwise distinct. Including the diagonal is essential when $v$ is even, since an antipodal difference $a_i - a_j \equiv v/2 \pmod{v}$ satisfies $a_i - a_j \equiv a_j - a_i \pmod{v}$ and $2a_i \equiv 2a_j \pmod{v}$.

The translates $\{A + t : t \in \mathbb{Z}_v\}$ form the blocks of a **cyclic symmetric configuration** $v_k$: two distinct translates cannot share two points without repeating their nonzero translation difference, which also excludes any nontrivial stabilizer for $k \ge 2$. Conversely, any base block of a cyclic symmetric configuration $v_k$ is a $(v, k)$ modular Golomb ruler.

The **cyclic existence threshold** $E_c(k)$ is defined as the least integer $t$ such that a $(v, k)$ modular Golomb ruler exists for **every** integer $v \ge t$. Every comparison in this work is strictly against the cyclic column $E_c(k)$ in Tables 2 and 3 of Davydov et al. (2016) (confirmed against the companion tables in arXiv:1312.3837, Section 6).

**Scope note:** These upper bounds apply strictly to the cyclic existence threshold $E_c(k)$. They are distinct from the unrestricted symmetric configuration threshold $E(k)$, the least feasible modulus $v$ for a given $k$, and the optimal ordinary Golomb ruler length $G(k)$. Furthermore, the aggregate sum of `15,571` counts `(k, v)` pairs lying strictly below the prior published cyclic thresholds; some individual moduli in those intervals were already known to admit modular rulers prior to filling the remaining gaps. This figure therefore measures total threshold shift across the 50 orders rather than 15,571 isolated discoveries.

## 2. Self-Contained Certificate Structure

For each of the 50 improved orders $k$, `data/bounds.txt` records a triple `(k, start, tail)` defining the closed integer interval $[\text{start}, \text{tail}]$:

1. **Gap-free finite interval:** For every integer $v \in [\text{start}, \text{tail}]$, `witnesses/witnesses.txt.gz` contains a unique canonical witness line `k v a_1 ... a_k` with $0 = a_1 < a_2 < \dots < a_k < v$.
2. **Unconditional infinite tail:** At $v = \text{tail}$, the witness marks form a valid **ordinary Golomb ruler** in $\mathbb{Z}$ with span $L = a_k - a_1$ satisfying $2L + 1 = \text{tail}$ (`slack = 0`, matching the ordinary lengths $G(k)$ tabulated by Davydov et al. (2016) and Rokicki-Dogon Cube20). For every integer $v \ge 2L + 1$, all positive differences $a_j - a_i$ ($j > i$) lie strictly in $[1, L] \subset (0, v/2)$ and their negatives lie strictly in $[v - L, v - 1] \subset (v/2, v)$. Both halves are injective and disjoint modulo $v$, certifying existence for all $v \ge \text{tail}$ with no extrapolation.

Together, (1) and (2) give an unconditional, self-contained proof that $E_c(k) \le \text{start}(k)$ for all 50 orders.

## 3. Complete Table of 50 World Records

In the table below, `Old E_c(k)` is the published upper bound from Davydov et al. (2016) Tables 2 and 3, `New E_c(k)` is the newly certified start, `Drop` is `Old - New`, `Excess %` is the percentage reduction in excess over the pigeonhole lower bound $k^2 - k + 1$, and `Tail (2L+1)` is the exact ordinary Golomb tail modulus.

| $k$ | Source Table | Old $E_c(k)$ | New $E_c(k)$ | Drop | Excess % | Tail ($2L+1$) |
| ---: | :---: | ---: | ---: | ---: | ---: | ---: |
| 30 | Table 2 | 1,226 | 1,219 | 7 | 1.97% | 1,361 |
| 34 | Table 2 | 1,754 | 1,709 | 45 | 7.13% | 1,877 |
| 35 | Table 2 | 1,817 | 1,787 | 30 | 4.79% | 1,975 |
| 36 | Table 2 | 1,886 | 1,866 | 20 | 3.20% | 2,011 |
| 38 | Table 3 | 2,172 | 2,082 | 90 | 11.76% | 2,293 |
| 39 | Table 3 | 2,330 | 2,255 | 75 | 8.85% | 2,505 |
| 40 | Table 3 | 2,438 | 2,341 | 97 | 11.06% | 2,565 |
| 41 | Table 3 | 2,544 | 2,455 | 89 | 9.86% | 2,611 |
| 42 | Table 3 | 2,628 | 2,575 | 53 | 5.86% | 2,795 |
| 43 | Table 3 | 2,860 | 2,719 | 141 | 13.39% | 3,015 |
| 44 | Table 3 | 2,916 | 2,860 | 56 | 5.47% | 3,193 |
| 45 | Table 3 | 3,165 | 3,047 | 118 | 9.97% | 3,375 |
| 46 | Table 3 | 3,280 | 3,155 | 125 | 10.34% | 3,407 |
| 47 | Table 3 | 3,429 | 3,268 | 161 | 12.72% | 3,609 |
| 48 | Table 3 | 3,642 | 3,426 | 216 | 15.60% | 3,775 |
| 49 | Table 3 | 3,839 | 3,630 | 209 | 14.06% | 3,917 |
| 50 | Table 3 | 3,871 | 3,801 | 70 | 4.93% | 4,189 |
| 51 | Table 3 | 4,233 | 3,974 | 259 | 15.40% | 4,381 |
| 52 | Table 3 | 4,359 | 4,089 | 270 | 15.83% | 4,541 |
| 53 | Table 3 | 4,463 | 4,242 | 221 | 12.95% | 4,695 |
| 54 | Table 3 | 4,513 | 4,437 | 76 | 4.61% | 4,747 |
| 55 | Table 3 | 5,195 | 4,763 | 432 | 19.42% | 5,197 |
| 56 | Table 3 | 5,341 | 4,887 | 454 | 20.09% | 5,451 |
| 57 | Table 3 | 5,501 | 5,029 | 472 | **20.45%** | 5,547 |
| 58 | Table 3 | 5,551 | 5,183 | 368 | 16.40% | 5,703 |
| 59 | Table 3 | 5,612 | 5,367 | 245 | 11.19% | 5,823 |
| 60 | Table 3 | 5,687 | 5,544 | 143 | 6.66% | 6,039 |
| 61 | Table 3 | 5,994 | 5,741 | 253 | 10.84% | 6,269 |
| 62 | Table 3 | 6,150 | 5,968 | 182 | 7.69% | 6,431 |
| 63 | Table 3 | 6,611 | 6,285 | 326 | 12.06% | 6,783 |
| 64 | Table 3 | 6,796 | 6,459 | 337 | 12.20% | 7,055 |
| 65 | Table 3 | 6,853 | 6,659 | 194 | 7.21% | 7,187 |
| 66 | Table 3 | 7,279 | 6,849 | 430 | 14.39% | 7,515 |
| 67 | Table 3 | 7,359 | 7,035 | 324 | 11.03% | 7,639 |
| 68 | Table 3 | 7,463 | 7,282 | 181 | 6.23% | 7,913 |
| 69 | Table 3 | 8,111 | 7,554 | 557 | 16.30% | 8,291 |
| 70 | Table 3 | 8,125 | 7,712 | 413 | 12.54% | 8,435 |
| 71 | Table 3 | 8,288 | 7,924 | 364 | 10.97% | 8,661 |
| 72 | Table 3 | 8,694 | 8,159 | 535 | 14.94% | 8,947 |
| 73 | Table 3 | 8,813 | 8,480 | 333 | 9.36% | 9,027 |
| 74 | Table 3 | 8,965 | 8,745 | 220 | 6.18% | 9,507 |
| 75 | Table 3 | 9,883 | 9,175 | 708 | 16.34% | 9,965 |
| 76 | Table 3 | 10,023 | 9,297 | 726 | 16.80% | 10,179 |
| 77 | Table 3 | 10,229 | 9,513 | 716 | 16.36% | 10,409 |
| 78 | Table 3 | 10,395 | 9,711 | 684 | 15.59% | 10,599 |
| 79 | Table 3 | 10,800 | 10,009 | 791 | 17.06% | 10,817 |
| 80 | Table 3 | 10,977 | 10,251 | 726 | 15.60% | 11,127 |
| 81 | Table 3 | 11,396 | 10,549 | **847** | 17.23% | 11,435 |
| 82 | Table 3 | 11,443 | 10,811 | 632 | 13.17% | 11,629 |
| 83 | Table 3 | 11,593 | 11,043 | 550 | 11.49% | 12,041 |

### Concrete Example: $k = 30$, $v = 1,225$

For $k = 30$, Davydov et al. (2016) Table 2 already noted modular rulers at $v \in \{1219, \dots, 1224\}$ with a gap at $v = 1225$ setting the prior bound $E_c(30) \le 1226$. The witness below supplies $v = 1225$ (with `870` distinct ordered differences and `465` distinct unordered sums including diagonal), lowering $E_c(30)$ to `1219`:

```text
0 5 18 116 140 147 183 195 222 248 254 300 308 310 345
374 402 511 520 541 545 560 561 583 630 641 644 717 734 862
```

For the peak absolute improvement at $k = 81$, explicit finite witnesses cover every integer modulus from `10,549` through `11,434` inclusive (`886` finite witnesses), and the ordinary Golomb ruler of span $L = 5,717$ takes over at $2L + 1 = 11,435$, certifying all $v \ge 10,549$.

## 4. Construction Method and Limitations

Witnesses were found via a deterministic C++20 bounded construction search seeded from affine-plane and projective-plane modular Golomb rulers (Cube20 `modrules-pp-00` and `modrules-ap-00` through $q = 127$), ordinary Golomb rulers (`rulers-all-00`, orders $15 \le k \le 83$), and the Ruzsa construction (Davydov et al., 2016 / arXiv:1312.3837, Section 6, eq. (6.1)).

For each seed family, marks are scaled by multiplicative units up to sign, sorted, sliced into circular windows of sizes $k$ through $k + 8$ with span strictly smaller than the target modulus $v$, and shifted to start at $0$. Because window spans are strictly below $v$, modular difference collisions occur exclusively between complementary positive distances $d$ and $v - d$ (including $d = v/2$ when $v$ is even). A bounded branch-and-delete search resolves all such conflicts while preserving window endpoints until $k$ conflict-free marks remain.

**Limitations:** The search is constructive and bounded; only witness validation and interval coverage are exhaustive. Across all 69 orders $15 \le k \le 83$ in Davydov et al. (2016) Tables 2 and 3 (recorded in `data/comparison.csv`), 50 orders improved strictly, 17 matched the published threshold, and 2 ($k = 15, 21$) did not reproduce the full published interval within the search budget. Non-hits below a certified start provide no proof of nonexistence and establish no lower bound on $E_c(k)$.

## 5. Independent Verification

The standalone verifier `verification/clean_verifier.cpp` imports no search code, no seed tables, and no precomputed masks. For every `(k, v)` in every interval of `data/bounds.txt`, it independently verifies:

1. Exact cardinality $k$, canonical residue domain $[0, v-1]$, and distinct marks.
2. All $k(k-1)$ ordered nonzero differences $(a_i - a_j) \bmod v$ are nonzero and pairwise distinct (`110,851,838` total, `0` collisions).
3. All $k(k+1)/2$ unordered sums $(a_i + a_j) \bmod v$ ($i \le j$, diagonal included) are pairwise distinct (`57,088,756` total, `0` collisions).
4. Exact one-to-one interval coverage across all 50 intervals with `0` gaps and `0` duplicate keys (`25,587` total witnesses).
5. At every tail modulus $v = \text{tail}(k)$, all $\binom{k}{2}$ ordinary integer distances in $\mathbb{Z}$ are distinct and $2L + 1 \le v$ (`50 / 50` satisfy $2L + 1 = \text{tail}$ with `slack = 0`).
6. **8 / 8 hostile negative controls** are rejected prior to dataset verification (duplicate mark, pure wrap-around collision, pure antipodal $v/2$ self-collision, off-by-one modulus gap, wrong cardinality $k-1$, out-of-range mark $\ge v$, valid modular ruler failing the ordinary tail condition $2L < v$, and duplicate ordinary difference paired with a tight $2L + 1 = v$ boundary check).

## References

1. Davydov, A. A., Faina, G., Giulietti, M., Marcugini, S., & Pambianco, F. (2016). On constructions and parameters of symmetric configurations $v_k$. *Designs, Codes and Cryptography*, 80(1), 125-147. `doi:10.1007/s10623-015-0070-x`. Companion tables: `arXiv:1312.3837`.
2. Buratti, M., & Stinson, D. R. (2020). New results on modular Golomb rulers, optical orthogonal codes and related structures. `arXiv:2007.01908`.
3. Rokicki, T., & Dogon, G. Cube20 Golomb ruler tables (`modrules-pp-00`, `modrules-ap-00`, `rulers-all-00`). `https://cube20.org/golomb/`.
