# CSES Problem Set — C++17

Solutions to the [CSES Problem Set](https://cses.fi/problemset/), starting with Introductory
Problems. See [STRATEGY.md](STRATEGY.md) for the solving method this repo is built around — it is
the point of the scaffolding, not an afterthought.

## Usage

```bash
./run 7          # compile #07, feed introductory/tests/07.in, diff against 07.out
./run 07         # same — zero-padding optional
./run knight     # resolve by slug (errors if ambiguous, listing candidates)
./run 1072       # resolve by CSES problem id, read from the file header
./run 7 -d       # debug build: ASan + UBSan, aborts on the first undefined operation
./run 7 -i       # read input from the terminal instead of the sample file
./run 7 -d -i    # both: sanitizers plus your own input
```

`-d` is worth a habit. Signed integer overflow is the most common silent wrong-answer on this
problem set, and the judge gives you no hint at all — UBSan names the file and line.

## Toolchain

Compilation prefers **real GCC** (`g++-16`, via `brew install gcc`) because that is what the CSES
judge runs, and it ships a genuine `bits/stdc++.h`. If no GCC is found, `run` falls back to the
system compiler (Apple Clang on macOS) plus the shim header in `.cses/include/bits/stdc++.h`, since
Clang has no `bits/stdc++.h` of its own. Either way solutions stay submittable to CSES verbatim.
`run` prints which compiler it used, so a fallback is never silent.

Everything is pinned to `-std=c++17 -Wall -Wextra`.

## Layout

```
introductory/
  01_weird_algorithm.cpp        # numbered in cses.fi section order, so ls/Finder sort = solve order
  ...
  tests/
    01.in  01.out               # sample I/O from the task page
    05.any                      # marker: any valid answer accepted (see below)
run                             # compile + test driver
template.cpp                    # starting point for later sections
.cses/include/bits/stdc++.h     # fallback header for non-GCC compilers
```

Each file's header carries four fields to fill in **before** writing code — they are the first three
strategy habits made mandatory:

```cpp
// 07 — Two Knights  [CSES 1072]
// https://cses.fi/problemset/task/1072
//
// Constraints :
// Max answer  :        <- int or long long?
// Family      :
// Idea        :
```

### Multi-answer problems

Six problems accept *any* valid answer, so diffing against the sample output would fail a correct
solution. A `tests/NN.any` marker makes `run` print your output next to the sample instead of
claiming FAIL: **#05, #08, #12, #13, #18, #21**. Verify those by hand or let the judge decide.

## Trackers

Two trackers, with strict ownership so neither goes stale:

- **This README** owns *solve status* — what is done, its family, the one-line lesson.
- **The [CSES Notion database](https://app.notion.com/p/4250c7a305e3810795a9e58b67def816)** owns the
  *revision schedule*. Its `Due for re-solve` view filters `Re-solve due <= today`, which is the one
  thing a markdown table cannot do and the gap CSES leaves (no spaced repetition). It sits beside the
  existing `DSA` database under `Check-in`, and borrows its property names.

Don't duplicate notes between them.

**Both use the same ordering, and both enforce it explicitly** — cses.fi section order, 1–24. Here
that's the zero-padded filename prefix; in Notion it's the `Section order` view's
`SORT BY "Section", "No"`. The Notion `No` column equals the filename prefix, so row *n* is always
`introductory/<n>_*.cpp`. If you add a section later, add its option to `Section` in the same
cses.fi order and the sort keeps working.

## Progress — Introductory (24 problems)

`kind` splits the section by how it should be approached: **recall** was covered by A2Z and is rusty,
so escalate fast; **new** is CP-specific and never learned, so it earns real struggle. `re-solve?`
is the spaced-repetition queue — tick it whenever you needed a real hint (rung 3 or 4).

| # | Problem | id | kind | status | family | re-solve? | notes |
|---:|---|---:|---|:--:|---|:--:|---|
| 01 | [Weird Algorithm](https://cses.fi/problemset/task/1068) | 1068 | recall | — | | | |
| 02 | [Missing Number](https://cses.fi/problemset/task/1083) | 1083 | recall | — | | | |
| 03 | [Repetitions](https://cses.fi/problemset/task/1069) | 1069 | recall | — | | | |
| 04 | [Increasing Array](https://cses.fi/problemset/task/1094) | 1094 | recall | — | | | |
| 05 | [Permutations](https://cses.fi/problemset/task/1070) | 1070 | recall | — | | | any valid |
| 06 | [Number Spiral](https://cses.fi/problemset/task/1071) | 1071 | **new** | — | | | |
| 07 | [Two Knights](https://cses.fi/problemset/task/1072) | 1072 | **new** | — | | | |
| 08 | [Two Sets](https://cses.fi/problemset/task/1092) | 1092 | recall | — | | | any valid |
| 09 | [Bit Strings](https://cses.fi/problemset/task/1617) | 1617 | **new** | — | | | |
| 10 | [Trailing Zeros](https://cses.fi/problemset/task/1618) | 1618 | **new** | — | | | |
| 11 | [Coin Piles](https://cses.fi/problemset/task/1754) | 1754 | recall | — | | | |
| 12 | [Palindrome Reorder](https://cses.fi/problemset/task/1755) | 1755 | recall | — | | | any valid |
| 13 | [Gray Code](https://cses.fi/problemset/task/2205) | 2205 | recall | — | | | any valid |
| 14 | [Tower of Hanoi](https://cses.fi/problemset/task/2165) | 2165 | recall | — | | | |
| 15 | [Creating Strings](https://cses.fi/problemset/task/1622) | 1622 | recall | — | | | |
| 16 | [Apple Division](https://cses.fi/problemset/task/1623) | 1623 | recall | — | | | |
| 17 | [Chessboard and Queens](https://cses.fi/problemset/task/1624) | 1624 | recall | — | | | |
| 18 | [Raab Game I](https://cses.fi/problemset/task/3399) | 3399 | **new** | — | | | any valid |
| 19 | [Mex Grid Construction](https://cses.fi/problemset/task/3419) | 3419 | **new** | — | | | |
| 20 | [Knight Moves Grid](https://cses.fi/problemset/task/3217) | 3217 | recall | — | | | |
| 21 | [Grid Coloring I](https://cses.fi/problemset/task/3311) | 3311 | **new** | — | | | any valid |
| 22 | [Digit Queries](https://cses.fi/problemset/task/2431) | 2431 | **new** | — | | | |
| 23 | [String Reorder](https://cses.fi/problemset/task/1743) | 1743 | recall | — | | | |
| 24 | [Grid Path Description](https://cses.fi/problemset/task/1625) | 1625 | **new** | — | | | capstone |

15 recall · 9 new.

### Suggested order

Files are numbered in cses.fi section order, which is the right default. The one adjustment worth
making: leave the ad-hoc constructive problems until fluency is back, since they are the worst place
to restart from cold.

`01→17` → `20` → `23` → `18, 19, 21` → `22` → `24`

## After this section

CSES **Sorting and Searching** → **Dynamic Programming** → **Graph Algorithms** — the
interview-relevant core. CSES ships no editorials, so when a topic turns out to be *gone* rather than
rusty, read the matching A2Z entry or [CP Handbook](https://cses.fi/book/book.pdf) chapter instead of
grinding the problem.
