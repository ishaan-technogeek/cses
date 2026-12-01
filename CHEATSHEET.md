# Integer size cheat sheet

Every number below was computed on this machine with `g++-16`, not recalled. CSES and this Mac are
both LP64, so the limits match the judge.

## The three numbers worth memorising

| | Exactly | Roughly | Power of 2 |
|---|---|---|---|
| `int` max | `2 147 483 647` | **2.1 × 10⁹** | 2³¹ − 1 |
| `long long` max | `9 223 372 036 854 775 807` | **9.2 × 10¹⁸** | 2⁶³ − 1 |
| `unsigned long long` max | `18 446 744 073 709 551 615` | 1.8 × 10¹⁹ | 2⁶⁴ − 1 |

So: **`int` dies just past 2×10⁹. `long long` dies just past 9×10¹⁸.**

## 10ⁿ as a power of 2

The anchor: **2¹⁰ = 1024 ≈ 10³**, so `2^(10k) ≈ 10^(3k)` — drifting ~2.4% high per 10 bits.

| | as 2^k | bits needed (signed) | smallest type |
|---|---|---|---|
| 10³ | 2^9.97 | 11 | `int` |
| 10⁶ | 2^19.93 | 21 | `int` |
| 10⁹ | 2^29.90 | 31 | `int` — **barely**, 2.1×10⁹ is the cliff |
| 10¹⁰ | 2^33.22 | 35 | `long long` |
| 10¹² | 2^39.86 | 41 | `long long` |
| 10¹⁵ | 2^49.83 | 51 | `long long` |
| 10¹⁸ | 2^59.79 | 61 | `long long` |
| 10¹⁹ | 2^63.12 | 65 | `__int128` |

Handy landmarks: 2²⁰ ≈ 10⁶ · 2³⁰ ≈ 10⁹ · 2⁴⁰ ≈ 10¹² · 2⁵⁰ ≈ 10¹⁵ · 2⁶⁰ ≈ 10¹⁸.

## Types

| Type | Bits | Signed max | Use it? |
|---|---|---|---|
| `int` | 32 | 2.1 × 10⁹ | Default for indices, loop counters, array sizes |
| `unsigned int` | 32 | 4.3 × 10⁹ | Rarely — underflow below 0 wraps silently |
| `long` | **32 or 64** | platform dependent | **Never.** 64-bit here and on CSES, but 32-bit on Windows/MSVC. Pointless risk |
| `long long` | 64 | 9.2 × 10¹⁸ | Any sum, product, count, or distance |
| `unsigned long long` | 64 | 1.8 × 10¹⁹ | Hashing, bitmasks over 64 items |
| `__int128` | 128 | 1.7 × 10³⁸ | GCC-only, works on CSES. For products of two `long long`s. No `cin`/`cout` — write your own I/O |

**Use `long long`, never `long`.** They're identical here, so the bug only appears when you move
code to a Windows judge — the worst time to discover it.

## What actually overflows: constraint → answer size

This is the table that prevents wrong answers. `int` is fine for `n`; it's what you *compute* from
`n` that breaks.

| Given | Expression | Reaches | Type |
|---|---|---|---|
| n ≤ 10⁵ | `n²` | 10¹⁰ | **long long** |
| n ≤ 10⁵ | `n(n+1)/2` | 5 × 10⁹ | **long long** |
| n ≤ 2 × 10⁵ | `n²` | 4 × 10¹⁰ | **long long** |
| n ≤ 2 × 10⁵, values ≤ 10⁹ | array sum | 2 × 10¹⁴ | **long long** |
| n ≤ 10⁶ | `n²` | 10¹² | **long long** |
| n ≤ 10⁹ | `n` itself | 10⁹ | int (just) |
| n ≤ 10⁹ | `n²` | 10¹⁸ | **long long** (just) |
| n ≤ 10⁹ | `n³` | 10²⁷ | **`__int128`** or mod |
| a, b ≤ 10⁹ | `a * b` | 10¹⁸ | **long long** |
| a, b, c ≤ 10⁹ | `a * b * c` | 10²⁷ | **`__int128`** or mod |
| n ≤ 10⁴ | `C(n², 2)` | 5 × 10¹⁵ | **long long** |

Rule of thumb: **two things each ≤ 10⁹ multiplied is the last safe product.** Three is not.

### Modular arithmetic

`MOD = 1e9 + 7`. Two residues are each < 10⁹, so their product is < 10¹⁸ — **fits `long long`**.
That's exactly why the idiom works:

```cpp
const ll MOD = 1'000'000'007;
res = res * base % MOD;      // ll * ll stays under 9.2e18
```

But `res * base * other % MOD` does **not** fit. Reduce after every multiplication.

### Graph-specific traps

The ones waiting in `graph_algorithms/`:

- **Dijkstra / Shortest Routes I** — n ≤ 10⁵ nodes, weights ≤ 10⁹, so a path reaches
  **10¹⁴**. Distances must be `long long`. An `int` dist array is the single most common WA here.
- **`INF` sentinel** — if `INF + INF` can ever happen, `INF` must be at most
  `LLONG_MAX / 2 = 4 611 686 018 427 387 903` ≈ **4.61 × 10¹⁸**. So `1e18`, `2e18` and `4e18` all
  double safely; **`5e18` overflows.** The popular magic constant
  `0x3f3f3f3f3f3f3f3f` ≈ 4.56 × 10¹⁸ sits deliberately just under that ceiling — it doubles to
  9.11 × 10¹⁸, a hair below the max. `2e18` is a fine readable default.
- **Floyd–Warshall / Shortest Routes II** — the inner update adds two distances, so `INF + INF`
  overflows unless you guard it:
  ```cpp
  if (d[i][k] < INF && d[k][j] < INF)
      d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
  ```
- **Counting paths** (Game Routes) — path counts explode; take them mod 1e9+7.

## Catch it locally instead of guessing

CSES reports `WRONG ANSWER` with no hint. UBSan reports the file and line:

```bash
./run graph/8 -d        # sanitizers, sample input
./run graph/8 -d -i     # sanitizers, your own input
```

Signed overflow is undefined behaviour, so UBSan aborts on the first one with a message like
`runtime error: signed integer overflow: 2000000000 + 2000000000 cannot be represented in type 'int'`.

## The other half of reading constraints: time

`n` also tells you the intended complexity. Assume ~10⁸ simple operations per second.

| n up to | Allowed | Typically |
|---|---|---|
| 10–12 | O(n!) | permutations |
| 20–25 | O(2ⁿ) | bitmask subsets |
| 100 | O(n³) | Floyd–Warshall |
| 1 000 | O(n²) | DP over pairs |
| 5 000 | O(n²) | still fine |
| 10⁵ – 2×10⁵ | O(n log n) | sort, set, heap, Dijkstra |
| 10⁶ | O(n) | single pass, sieve |
| 10⁹+ | O(log n) or O(1) | binary search, closed form, fast power |
