# CSES Problem Set — C++17

Solutions to the [CSES Problem Set](https://cses.fi/problemset/), starting with Introductory
Problems. See [STRATEGY.md](STRATEGY.md) for the solving method this repo is built around — it is
the point of the scaffolding, not an afterthought.

## Usage

```bash
./run intro/7    # compile introductory #07, feed its sample, diff the output
./run graph/1    # compile graph_algorithms #01
./run 1072       # resolve by CSES problem id — unique, so no section needed
./run knight     # resolve by slug substring
./run 7          # bare serial: ambiguous across sections, lists the candidates
./run graph/1 -d # debug build: ASan + UBSan, aborts on the first undefined operation
./run graph/1 -i # read input from the terminal instead of the sample file
./run graph/1 -d -i   # both: sanitizers plus your own input
```

Serial numbers restart at `01` in every section, so a bare `./run 7` is ambiguous once there's more
than one section — it lists what matched rather than guessing. A CSES id or a slug is unique and
needs no prefix.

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
introductory/                   # 24 problems
  01_weird_algorithm.cpp        # numbered in cses.fi section order, so ls/Finder sort = solve order
  ...
  tests/
    01.in  01.out               # sample I/O from the task page
    05.any                      # marker: any valid answer accepted (see below)
graph_algorithms/               # 36 problems, same layout
  01_counting_rooms.cpp
  ...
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

Many problems accept *any* valid answer, so diffing against the sample output would fail a correct
solution. A `tests/NN.any` marker makes `run` print your output next to the sample instead of
claiming FAIL — verify those by hand or let the judge decide.

- Introductory: **05, 08, 12, 13, 18, 21** (6 of 24)
- Graph Algorithms: **02, 03, 04, 05, 06, 07, 12, 14, 15, 16, 24, 25, 26, 28, 29, 30, 32, 34, 35, 36**
  (20 of 36 — the graph section is full of "print any valid path / cycle / ordering / assignment")

One judgement call worth knowing: graph **14 (Round Trip II)** is marked `.any` by reasoning rather
than from its statement text. It is the directed twin of **06 (Round Trip)**, which does state that
any cycle is accepted. Erring toward `.any` only means `run` shows output instead of a verdict;
erring the other way would hand you a false FAIL on a correct solution.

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

## Progress — Graph Algorithms (36 problems)

**The first 8 are all `recall`** — flood fill, BFS, components, bipartite check, cycle detection,
multi-source BFS, Dijkstra. Every one of those techniques appears in NeetCode/A2Z too, so this
section opens as a gentle on-ramp rather than a cold start. It turns genuinely new around #09
(Floyd–Warshall) and stays that way: SCC, 2-SAT, Eulerian paths, and max flow are CP territory with
no interview equivalent.

| # | Problem | id | kind | status | family | re-solve? | notes |
|---:|---|---:|---|:--:|---|:--:|---|
| 01 | [Counting Rooms](https://cses.fi/problemset/task/1192) | 1192 | recall | — | | | |
| 02 | [Labyrinth](https://cses.fi/problemset/task/1193) | 1193 | recall | — | | | any valid |
| 03 | [Building Roads](https://cses.fi/problemset/task/1666) | 1666 | recall | — | | | any valid |
| 04 | [Message Route](https://cses.fi/problemset/task/1667) | 1667 | recall | — | | | any valid |
| 05 | [Building Teams](https://cses.fi/problemset/task/1668) | 1668 | recall | — | | | any valid |
| 06 | [Round Trip](https://cses.fi/problemset/task/1669) | 1669 | recall | — | | | any valid |
| 07 | [Monsters](https://cses.fi/problemset/task/1194) | 1194 | recall | — | | | any valid |
| 08 | [Shortest Routes I](https://cses.fi/problemset/task/1671) | 1671 | recall | — | | | |
| 09 | [Shortest Routes II](https://cses.fi/problemset/task/1672) | 1672 | **new** | — | | | |
| 10 | [High Score](https://cses.fi/problemset/task/1673) | 1673 | **new** | — | | | |
| 11 | [Flight Discount](https://cses.fi/problemset/task/1195) | 1195 | **new** | — | | | |
| 12 | [Cycle Finding](https://cses.fi/problemset/task/1197) | 1197 | **new** | — | | | any valid |
| 13 | [Flight Routes](https://cses.fi/problemset/task/1196) | 1196 | **new** | — | | | |
| 14 | [Round Trip II](https://cses.fi/problemset/task/1678) | 1678 | recall | — | | | any valid |
| 15 | [Course Schedule](https://cses.fi/problemset/task/1679) | 1679 | recall | — | | | any valid |
| 16 | [Longest Flight Route](https://cses.fi/problemset/task/1680) | 1680 | **new** | — | | | any valid |
| 17 | [Game Routes](https://cses.fi/problemset/task/1681) | 1681 | **new** | — | | | |
| 18 | [Investigation](https://cses.fi/problemset/task/1202) | 1202 | **new** | — | | | |
| 19 | [Planets Queries I](https://cses.fi/problemset/task/1750) | 1750 | **new** | — | | | |
| 20 | [Planets Queries II](https://cses.fi/problemset/task/1160) | 1160 | **new** | — | | | |
| 21 | [Planets Cycles](https://cses.fi/problemset/task/1751) | 1751 | **new** | — | | | |
| 22 | [Road Reparation](https://cses.fi/problemset/task/1675) | 1675 | recall | — | | | |
| 23 | [Road Construction](https://cses.fi/problemset/task/1676) | 1676 | recall | — | | | |
| 24 | [Flight Routes Check](https://cses.fi/problemset/task/1682) | 1682 | **new** | — | | | any valid |
| 25 | [Planets and Kingdoms](https://cses.fi/problemset/task/1683) | 1683 | **new** | — | | | any valid |
| 26 | [Giant Pizza](https://cses.fi/problemset/task/1684) | 1684 | **new** | — | | | any valid |
| 27 | [Coin Collector](https://cses.fi/problemset/task/1686) | 1686 | **new** | — | | | |
| 28 | [Mail Delivery](https://cses.fi/problemset/task/1691) | 1691 | **new** | — | | | any valid |
| 29 | [De Bruijn Sequence](https://cses.fi/problemset/task/1692) | 1692 | **new** | — | | | any valid |
| 30 | [Teleporters Path](https://cses.fi/problemset/task/1693) | 1693 | **new** | — | | | any valid |
| 31 | [Hamiltonian Flights](https://cses.fi/problemset/task/1690) | 1690 | **new** | — | | | |
| 32 | [Knight's Tour](https://cses.fi/problemset/task/1689) | 1689 | **new** | — | | | any valid |
| 33 | [Download Speed](https://cses.fi/problemset/task/1694) | 1694 | **new** | — | | | |
| 34 | [Police Chase](https://cses.fi/problemset/task/1695) | 1695 | **new** | — | | | any valid |
| 35 | [School Dance](https://cses.fi/problemset/task/1696) | 1696 | **new** | — | | | any valid |
| 36 | [Distinct Routes](https://cses.fi/problemset/task/1711) | 1711 | **new** | — | | | any valid |

12 recall · 24 new.

For interviews, the section's value is concentrated in **01–08, 14, 15, 22, 23**. From #24 onward
(SCC, 2-SAT, Euler, flows) it is competitive-programming material — worth doing if you want CP, but
not what an interview will ask.

## After this

CSES **Sorting and Searching** → **Dynamic Programming**. CSES ships no editorials, so when a topic
turns out to be *gone* rather than rusty, read the matching
[CP Handbook](https://cses.fi/book/book.pdf) chapter (ch. 11–13 cover graph basics) or a NeetCode
video on the same technique, instead of grinding the problem.
