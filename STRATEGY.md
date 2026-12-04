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

On graph problems, name the nodes and edges first. See
[Graph Algorithms: spotting the graph](#graph-algorithms-spotting-the-graph) below.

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

---

## Graph Algorithms: spotting the graph

The CSES graph section teaches the algorithms. It doesn't teach the skill LeetCode actually tests:
noticing that a problem *is* a graph in the first place. Every problem here talks about cities and
flights, and the section title gives the family away before you read a word. LeetCode almost never
does that. Its graphs hide inside words, lock combinations, emails, recipes and array indices. So
this section needs one habit the Introductory section didn't.

### The extra habit: name the nodes and edges first

On every problem, CSES or not, answer three questions before you pick an approach:

1. **What are the things?** Those are the nodes: cells, words, numbers, people, items, or a whole
   *state* such as a lock reading `"0000"`.
2. **What links two things, or takes you from one to the next?** Those are the edges: a move, a
   swap, a dependency, a "same as", a pointer.
3. **What's being asked?** Can you reach it at all · the fewest steps · the cheapest route · an
   order · groups · a cycle.

If 1 and 2 have answers, it's a graph problem, however it's dressed up. Question 3 picks the
algorithm.

### Clues in the wording

| The statement says… | It's really… | Disguised LeetCode example |
|---|---|---|
| A list of pairs `[a, b]`: relations, equations, prerequisites, connections, trust | An edge list. Always a graph. | 399 Evaluate Division |
| "Minimum moves / operations / transformations to turn X into Y" | BFS, where each *state* is a node | 752 Open the Lock, 909 Snakes and Ladders |
| A grid with walls, water or obstacles | Each cell is a node, its 4 neighbours are edges | 1293 Shortest Path in a Grid with Obstacles Elimination |
| "Group / merge / same / equivalent / belong together" | Connected components (DFS or union-find) | 721 Accounts Merge, 947 Most Stones Removed with Same Row or Column |
| "These pairs can be swapped any number of times" | Components. Anything inside one can be rearranged freely. | 1202 Smallest String With Swaps |
| "Split into two groups with no conflicts" | Bipartite check (2-coloring) | 886 Possible Bipartition |
| "Must come before / depends on", plus "return any order, or empty if impossible" | Topological sort. "Impossible" means a cycle. | 2115 Find All Possible Recipes from Given Supplies, 1203 Sort Items by Groups Respecting Dependencies |
| "Cheapest / fastest / least effort" over weighted moves | Dijkstra, sometimes on (node, extra state) | 1631 Path With Minimum Effort |
| Each index points to exactly one other: `i → arr[i]`, `next[i]`, a permutation | Functional graph: follow the pointers, find the cycles | 287 Find the Duplicate Number |
| "Connect everything at minimum total cost" | Minimum spanning tree | 1584 Min Cost to Connect All Points |
| "Visit all" of n ≤ ~20 things | Bitmask DP over a graph | 943 Find the Shortest Superstring |

A word like *sort* or *order* in a title does not mean a sorting algorithm. See the 1203 entry below.

### Practising recognition

Solving more CSES problems won't build this skill on its own, because the section has already told
you the answer. Three things will:

- **Pair each CSES problem with its LeetCode twin.** After you solve a problem here, solve its twin
  from the spoiler table below the same day. CSES shows you the algorithm undisguised. The twin
  makes you find it under the disguise.
- **"Label, don't solve" drills.** Take 5–10 LeetCode problems from a mixed list, with the Topics
  section kept closed, and give each one 3 minutes. Write down the nodes, the edges, the question
  and the algorithm. Then check your answer, and don't write code. Practising one topic at a time
  never trains the decision of *which* technique to use, and this does, many times over. The daily
  problem is ideal because you can't predict its topic.
- **Keep the clue log below.** Whenever you miss a graph, add one entry. Your own clues will stick
  better than the table above.

### Clue log

#### LeetCode 1203, Sort Items by Groups Respecting Dependencies

Missed as a graph on 2026-12-03, the daily problem. Only the discussion comments revealed it.

- **What hid it:** the title says *sort*, which suggests comparators, and *groups*, which suggests
  union-find. Neither is the tool.
- **The line that should have tipped me off:** `beforeItems[i]`, "the items that should come before
  the i-th item". That is a prerequisite list, so it's an edge list. Add "return any valid order, or
  an empty list if there is none", and it's a topological sort where the empty case means a cycle.
- **The second layer:** "items in the same group are next to each other" means the *groups* also
  need an order. That makes it two topological sorts, one over items and one over groups. For every
  `b` in `beforeItems[i]`, add an edge `b → i` between items. If `group[b] != group[i]`, also add
  the edge `group[b] → group[i]` between groups.
- **The trick:** an item with `group[i] == -1` gets a fresh group of its own (ids `m`, `m+1`, …).
  Now every item belongs to exactly one group.
- **Putting it together:** topologically sort the groups and the items. Put the sorted items into
  buckets by group, then output the buckets in group order. If either sort finds a cycle, return
  `[]`.
- **Plain version here:** #15 Course Schedule is the same idea at one level.

<details>
<summary><b>Spoiler: technique family and LeetCode twin per problem</b>. Open it deliberately, after you've tried to name the family yourself.</summary>

| # | Problem | Family | LeetCode twin |
|---:|---|---|---|
| 01 | Counting Rooms | flood fill: count the components of a grid | 200 Number of Islands |
| 02 | Labyrinth | BFS on a grid, parent pointers to rebuild the path | 1091 Shortest Path in Binary Matrix |
| 03 | Building Roads | count components, link one representative of each | 1319 Number of Operations to Make Network Connected |
| 04 | Message Route | BFS shortest path plus reconstruction | 127 Word Ladder |
| 05 | Building Teams | bipartite 2-coloring | 886 Possible Bipartition |
| 06 | Round Trip | undirected cycle (DFS that tracks the parent), then print it | 684 Redundant Connection |
| 07 | Monsters | multi-source BFS from the monsters, then BFS for you: you must arrive strictly first | 2258 Escape the Spreading Fire |
| 08 | Shortest Routes I | Dijkstra, `long long` distances | 743 Network Delay Time |
| 09 | Shortest Routes II | Floyd–Warshall (`n ≤ 500`) | 1334 Find the City With the Smallest Number of Neighbors at a Threshold Distance |
| 10 | High Score | Bellman–Ford on negated weights. A positive cycle *on some 1→n path* means −1 | — |
| 11 | Flight Discount | Dijkstra on (city, coupon used?) | 787 Cheapest Flights Within K Stops |
| 12 | Cycle Finding | Bellman–Ford negative cycle plus reconstruction | — |
| 13 | Flight Routes | k shortest paths: let Dijkstra pop each node up to k times | 2045 Second Minimum Time to Reach Destination |
| 14 | Round Trip II | directed cycle (three-color DFS), then print it | 802 Find Eventual Safe States |
| 15 | Course Schedule | topological sort (Kahn's). Leftover nodes mean a cycle | 210 Course Schedule II, then 1203 Sort Items by Groups Respecting Dependencies |
| 16 | Longest Flight Route | longest path in a DAG: DP over topological order | 2050 Parallel Courses III |
| 17 | Game Routes | count paths in a DAG, mod 1e9+7 | 797 All Paths From Source to Target |
| 18 | Investigation | Dijkstra, plus count / min / max edges over the shortest routes | 1976 Number of Ways to Arrive at Destination |
| 19 | Planets Queries I | functional graph, binary lifting for the k-th successor | 1483 Kth Ancestor of a Tree Node |
| 20 | Planets Queries II | functional graph: tails lead into cycles, distance from cycle positions plus lifting | 2836 Maximize Value of Function in a Ball Passing Game |
| 21 | Planets Cycles | functional graph: steps until a repeat, for each node | 2360 Longest Cycle in a Graph |
| 22 | Road Reparation | MST (Kruskal + DSU). Impossible if disconnected | 1584 Min Cost to Connect All Points |
| 23 | Road Construction | DSU tracking the component count and the largest size | 2382 Maximum Segment Sum After Removals |
| 24 | Flight Routes Check | strong connectivity: DFS from 1 on the graph and on its reverse | — |
| 25 | Planets and Kingdoms | SCC (Kosaraju or Tarjan) | — |
| 26 | Giant Pizza | 2-SAT via SCC | — |
| 27 | Coin Collector | SCC condensation, then DP on the DAG | — |
| 28 | Mail Delivery | Eulerian circuit, undirected (Hierholzer) | — |
| 29 | De Bruijn Sequence | Eulerian circuit on the de Bruijn graph | 753 Cracking the Safe |
| 30 | Teleporters Path | Eulerian path, directed, 1→n | 332 Reconstruct Itinerary |
| 31 | Hamiltonian Flights | bitmask DP over (visited set, last city) | 847 Shortest Path Visiting All Nodes |
| 32 | Knight's Tour | backtracking with Warnsdorff's rule | — |
| 33 | Download Speed | max flow (Edmonds–Karp or Dinic) | — |
| 34 | Police Chase | min cut: max flow, then the side reachable in the residual graph | — |
| 35 | School Dance | bipartite matching via max flow | — |
| 36 | Distinct Routes | max flow gives edge-disjoint paths, then walk the used edges | — |

A dash means LeetCode has no fair twin. SCC, 2-SAT, Euler circuits and flows barely appear there,
which is why the README calls #24 onward competitive-programming territory.

</details>
