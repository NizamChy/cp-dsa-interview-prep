# cp-templates — contest library

Small, self-contained C++17 snippets I paste into contest solutions. Every file has:

* a header comment: **what** it does, **usage**, **when** to reach for it, **complexity**, pitfalls;
* the code itself, written to be copied as-is (no dependency on any other file);
* a `main()` self-test (hand-checked cases + random tests against a brute force) that prints `<file>: OK`.

CI compiles every file with `g++ -std=c++17 -O2 -Wall -Wextra` and runs it, so the code here is known to work.

## Index

| File | What | Reach for it when | Complexity |
|---|---|---|---|
| [`00-contest-template.cpp`](00-contest-template.cpp) | Fast IO, multi-testcase loop, `dbg()` macro active only with `-DLOCAL` | Start of every problem | – |
| [`dsu.cpp`](dsu.cpp) | Union-Find, path halving + union by size, component sizes/count | Connectivity under edge additions, Kruskal, grouping | ~O(1) amortized |
| [`fenwick.cpp`](fenwick.cpp) | Fenwick / BIT: point add, prefix & range sum, k-th by prefix (`lowerBound`) | Prefix sums with updates, inversion count | O(log n) |
| [`segment-tree-lazy.cpp`](segment-tree-lazy.cpp) | Lazy segment tree: range add, range sum, range min | Range update **and** range query | O(log n) |
| [`sparse-table.cpp`](sparse-table.cpp) | Static RMQ for idempotent ops (min/max/gcd) | Many queries, array never changes | O(n log n) build, O(1) query |
| [`dijkstra.cpp`](dijkstra.cpp) | Dijkstra with lazy deletion + path reconstruction | Shortest path, weights ≥ 0 | O((n+m) log n) |
| [`bellman-ford.cpp`](bellman-ford.cpp) | Bellman-Ford, `-INF` for vertices behind a negative cycle | Negative edges, ≤ k edges, negative-cycle detection | O(nm) |
| [`floyd-warshall.cpp`](floyd-warshall.cpp) | All-pairs shortest paths + path reconstruction | n ≤ ~400, all-pairs queries, transitive closure | O(n³) |
| [`topological-sort.cpp`](topological-sort.cpp) | Kahn, lexicographically smallest order, DFS order; cycle detection | Dependencies, DP on a DAG, course schedule | O(n+m) |
| [`scc-tarjan.cpp`](scc-tarjan.cpp) | Tarjan SCC (ids in reverse topological order) + condensation DAG | 2-SAT, directed cycles, compress to DAG | O(n+m) |
| [`bridges-articulation.cpp`](bridges-articulation.cpp) | Bridges and cut vertices (handles multi-edges) | Critical connections, single points of failure | O(n+m) |
| [`lca-binary-lifting.cpp`](lca-binary-lifting.cpp) | LCA, k-th ancestor, path length | Tree distance / ancestor queries | O(n log n) build, O(log n) query |
| [`mst-kruskal.cpp`](mst-kruskal.cpp) | Kruskal minimum spanning forest | MST, minimax paths | O(m log m) |
| [`modint-and-combinatorics.cpp`](modint-and-combinatorics.cpp) | `ModInt<MOD>`, factorials, nCr/nPr, Catalan, stars & bars, ext-Euclid inverse | "Answer mod 1e9+7", counting | O(1) per op after O(N) precompute |
| [`sieve-and-factorization.cpp`](sieve-and-factorization.cpp) | Linear sieve + spf, phi, divisor count, trial division, Miller-Rabin, Pollard rho | Primes, factorization up to 1e18 | O(N) sieve, O(log x) per factorization |
| [`matrix-exponentiation.cpp`](matrix-exponentiation.cpp) | Matrix power mod p, Fibonacci, linear recurrences, walk counting | n up to 1e18, small state | O(k³ log n) |
| [`kmp-z-function.cpp`](kmp-z-function.cpp) | Prefix function, Z-function, pattern search | Substring search, periods, borders | O(n+m) |
| [`string-hashing.cpp`](string-hashing.cpp) | Rolling hash mod 2⁶¹−1, longest repeated substring example | O(1) substring equality | O(n) build, O(1) query |
| [`trie.cpp`](trie.cpp) | Lowercase trie with counts and erase; binary trie for max XOR | Prefix queries, autocomplete, max XOR pair | O(L) / O(30) |
| [`ordered-set-pbds.cpp`](ordered-set-pbds.cpp) | `__gnu_pbds` ordered set / multiset: `find_by_order`, `order_of_key` | k-th element, rank queries in a dynamic set | O(log n) |
| [`binary-search-templates.cpp`](binary-search-templates.cpp) | `firstTrue`, `lastTrue`, real-valued search, search on the answer | Monotone predicates, "minimize the maximum" | O(log range) |
| [`geometry-basics.cpp`](geometry-basics.cpp) | Cross/dot, orientation, segment intersection, area, monotone-chain hull | Integer 2D geometry | O(1) / O(n log n) hull |
| [`max-flow-dinic.cpp`](max-flow-dinic.cpp) | Dinic max flow + min cut + per-edge flow | Matching, cuts, assignment | O(V²E), fast in practice |

## Choosing quickly

| Need | Use |
|---|---|
| Sum over a range, array changes by point updates | Fenwick |
| Range add + range sum/min | Lazy segment tree |
| Range min/max, array never changes | Sparse table |
| k-th smallest / "how many < x" in a changing set | Ordered set (contests) or Fenwick over compressed values (interviews) |
| Shortest path, weights ≥ 0 / negative / all pairs | Dijkstra / Bellman-Ford / Floyd-Warshall |
| Edges only added, "are u and v connected?" | DSU |
| Directed graph has cycles but you want a DAG | SCC condensation |
| Substring equality many times | Hashing (or Z/KMP for a single pattern) |

## How to use these in a contest

1. Start from `00-contest-template.cpp`, change `solve(in, out)` to read from `cin` and call it in the test loop.
2. Copy only the struct/function you need (everything above `main()` in the template file). Do not copy the self-test.
3. Compile locally with warnings and the debug macro:
   `g++ -std=c++17 -O2 -Wall -Wextra -DLOCAL -fsanitize=address,undefined a.cpp -o a`
   (drop the sanitizers if they are not available on your platform).
4. Before submitting: `long long` where sums can exceed 2·10⁹, reset global state between test cases,
   and remove nothing — `dbg()` compiles to nothing without `-DLOCAL`.

## In a Google-style interview

Interviews are in a plain editor without a compiler, and the interviewer wants to see you *derive* the code.
Treat this folder as material to understand, not to recite:

* DSU, BFS/DFS, Dijkstra, topological sort, binary search on the answer, tries and Fenwick trees are fair game and
  should be written from memory in < 10 minutes.
* Segment trees, KMP/Z, string hashing and LCA show up occasionally — explain the idea first, then code.
* `__gnu_pbds`, Pollard rho, Dinic and convex hull are contest tools; mention them only if the problem really needs them.

## Running the self-tests

```bash
bash scripts/check.sh            # from the repo root; compiles and runs everything in dsa/ and cp-templates/
g++ -std=c++17 -O2 cp-templates/dsu.cpp -o /tmp/dsu && /tmp/dsu   # a single file
```
