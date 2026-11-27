# How to work through this problem set

Written for a specific situation: DSA built thoroughly once (≈60% of Striver's A2Z, plus LeetCode and
GfG), then left alone for ~2 years. That is **rust, not ignorance**, and it changes the method.

## The one idea this whole file rests on

**Relearning is not learning, and it inverts the usual advice.** Knowledge built properly and then
left is *inaccessible*, not erased — recognition comes back far faster than it was earned. So long
struggle is the wrong tool. Grinding 90 minutes is how you acquire genuinely *new* material; on rusty
material it mostly burns time that re-exposure would spend better.

**Look things up sooner than your instincts say.** Then re-derive, and queue a re-solve.

The corollary matters just as much: on the handful of problems here that are genuinely new (never
covered by A2Z at all), escalating fast robs you of the thing you came for. So before you start,
know which kind of problem you're on — the `kind` column in the README says.

## Why CSES, and where it falls short

**What it gives you that LeetCode and GfG structurally cannot:**

- **Judge discipline.** LeetCode hands you a parsed function signature and *shows you the failing
  test case*. CSES gives you stdin/stdout, hidden tests, a 1-second limit, and a binary verdict.
  Diagnosing a wrong answer with zero feedback is a separate skill, and it's the one your previous
  practice insulated you from.
- **Constraints that bind.** `long long` discipline and O(n log n) vs O(n²) are live decisions here,
  not formalities.
- **A curriculum, not a searchable pile.** Each section sweeps one technique exhaustively, so you
  can't quietly skip the topic you dislike.

**Where it's weak, and the mitigation:** CSES has **no editorials, no hints, and no attached theory,
by design** — it tests, it doesn't teach. It also has no spaced repetition, which is the mechanism
rust actually responds to. So:

- When a topic turns out to be *gone* rather than rusty, go read the A2Z entry or the matching
  [CP Handbook](https://cses.fi/book/book.pdf) chapter. Don't grind a problem whose technique isn't
  in memory any more.
- The README's `re-solve?` column is the spaced-repetition layer CSES lacks. Use it.

---

## The six habits

### 1. Read the constraints before the statement body

Constraints pin the intended complexity, which usually names the algorithm before you've had an idea.

| Constraint | Target | Means |
|---|---|---|
| `n ≤ 20` | `2^n` / `n!` | bitmask subsets or backtracking |
| `n ≤ 5000` | `O(n²)` | nested loops are fine |
| `n ≤ 2·10⁵` | `O(n log n)` | sort / set / prefix sums |
| `n ≤ 10⁹`, or up to `10⁵` queries | `O(1)` or `O(log n)` | closed form, fast power |

### 2. Decide `int` vs `long long` before writing a line

The highest-yield habit here, and the one an experienced LeetCoder gets wrong first. Compute the
**maximum possible answer** and compare against `2³¹ ≈ 2.1·10⁹`. At least six of these 24 overflow
`int` into a **silent wrong answer** — and unlike LeetCode, the judge tells you nothing.

Default to `long long` for any sum, product, or count. Then let `./run <n> -d` catch what's left:
UBSan prints the exact file and line, and aborts.

### 3. Name the family before coding

If you can name the family you're usually most of the way there. If you can't after ~10 minutes,
that's the signal to escalate — not to start typing.

Simulation / single pass · closed-form math & combinatorics · modular arithmetic + fast power ·
frequency counting · constructive ("print any valid answer") · bit tricks · recursion & backtracking
· BFS on a grid.

### 4. Time-box, then climb the ladder one rung at a time

- **~20 minutes** on a `recall` problem before escalating — and escalate **without guilt**. If you
  once knew the technique, re-reading its name is a re-anchor, not a defeat.
- **~30 minutes** on a `new` problem. These were never learned, so they deserve the struggle.

Re-derive after each rung rather than reading straight through:

1. Re-read the constraints; work the smallest case by hand on paper.
2. Look up only the **technique name**, not the solution.
3. Read the CP Handbook chapter or an editorial's *idea* — then close it and implement from memory.
4. Read code — then queue the problem for a from-scratch re-solve.

### 5. Test locally before submitting

This is the habit that replaces LeetCode's visible failing test. Four inputs, every time:

- the given sample (`./run <n>`)
- the **smallest** case — `n = 1`, `n = 0`, a single character
- an **impossible** case that must print `NO`
- the **maximum** case, to check you fit in 1 second

### 6. Keep a re-solve queue

Tick `re-solve?` in the README for every problem that needed rung 3 or 4, and come back to it from
scratch about a week later. Fill `family` and `notes` only where something was non-obvious — skip
them on clean one-shots. For recovered-but-shaky material, this habit beats solving more new problems.

---

## Recurring traps on this section

- `long long` for sums, counts, products.
- `'\n'`, never `endl`, inside a loop.
- Always `ios::sync_with_stdio(false); cin.tie(nullptr);`.
- Exact output format — `YES`/`NO` casing, and the construction lines that follow it.
- Special small cases: Permutations prints `1` for `n=1` but `NO` for `n=2,3`.
- Six problems accept any valid answer (#05, #08, #12, #13, #18, #21) — `run` won't diff those.

## Where the difficulty actually sits

The section is *roughly* difficulty-ordered, but five problems were inserted mid-list rather than
appended, so the ramp isn't uniform. Three spots to expect:

- **#08 Two Sets** — needs a parity insight before any code.
- **#22 Digit Queries** — a spike of careful 64-bit block arithmetic, not of insight. Off-by-ones
  everywhere.
- **#24 Grid Path Description** — the capstone. Brute force is `2⁴⁸`; it only passes with dead-end
  pruning. Budget real time.

The ad-hoc constructive problems (**#18, #19, #21**) are high-value — "print *any* valid
construction" barely exists on LeetCode and is pervasive in competitive programming — but leave them
until fluency is back. They're the worst place to restart from cold.

If a problem stalls you for over an hour, shelve it and move on; the neighbouring problems often teach
what it needs.

---

<details>
<summary><b>Spoiler: technique family per problem</b> — open deliberately, after you've tried to name it yourself</summary>

| # | Problem | Family |
|---:|---|---|
| 01 | Weird Algorithm | simulation (overflow trap) |
| 02 | Missing Number | closed-form sum, or XOR |
| 03 | Repetitions | single pass, running counter |
| 04 | Increasing Array | greedy, accumulate deficits |
| 05 | Permutations | construction + small-case check |
| 06 | Number Spiral | closed form on the `max(x,y)` layer, parity picks direction |
| 07 | Two Knights | combinatorics — count the complement |
| 08 | Two Sets | parity feasibility, then pair greedily |
| 09 | Bit Strings | modular exponentiation (fast power, mod 1e9+7) |
| 10 | Trailing Zeros | Legendre's formula — count factors of 5 |
| 11 | Coin Piles | derive the invariants |
| 12 | Palindrome Reorder | frequency counts, at most one odd |
| 13 | Gray Code | `i ^ (i >> 1)` |
| 14 | Tower of Hanoi | recursion, `2^n − 1` moves |
| 15 | Creating Strings | permutation generation with duplicates |
| 16 | Apple Division | bitmask subset enumeration (`n ≤ 20`) |
| 17 | Chessboard and Queens | backtracking, column + diagonal pruning |
| 18 | Raab Game I | ad-hoc constructive |
| 19 | Mex Grid Construction | constructive — find the pattern |
| 20 | Knight Moves Grid | BFS on a grid |
| 21 | Grid Coloring I | ad-hoc constructive / greedy |
| 22 | Digit Queries | block decomposition by digit length, 64-bit care |
| 23 | String Reorder | greedy + counting |
| 24 | Grid Path Description | backtracking with dead-end pruning |

</details>
