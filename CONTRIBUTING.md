# Conventions

Every rule here is checked by CI (`scripts/check.sh`), so a file that breaks one fails the build.

## Layout

| Folder | What lives there | CI does |
|---|---|---|
| `00-start-here/` | Beginner on-ramp: setup, C++ basics, first 100 problems, FAQ (`code/*.cpp` self-tested) | compile **and run** |
| `resources/` | Curated free books, sites, channels | – |
| `dsa/NN-topic/` | One folder per interview pattern: `README.md` (notes, template, Q&A) and `problems/*.cpp` | compile **and run** every `.cpp`; it must exit 0 |
| `cp-templates/` | Reusable competitive-programming library code, each file with a self-test `main()` | compile **and run** |
| `competitive-programming/` | My contest and practice-sheet solutions (Codeforces, beecrowd/URI, AtCoder, sheets) | compile only, since they read stdin |
| `interview/` | Google process, behavioral, system design, CS fundamentals Q&A, resume | – |
| `roadmap/` | Week-by-week study plan and progress tracker | – |

## Interview-problem file format (`dsa/**/problems/*.cpp`)

File name: `NNNN-kebab-title.cpp` with the LeetCode number zero-padded to 4 digits
(e.g. `0001-two-sum.cpp`). Use a short source tag for non-LeetCode problems (e.g. `cses-1671-shortest-routes-i.cpp`).

```cpp
/*
 * Problem : Two Sum (LeetCode 1)
 * Link    : https://leetcode.com/problems/two-sum/
 * Pattern : Arrays & Hashing
 * Level   : Easy
 *
 * Task    : One or two lines in my own words (never paste the statement).
 * Idea    : The key insight, 2-6 lines. Mention the brute force and why it is too slow.
 * Time    : O(n)      Space : O(n)
 * Pitfalls: Edge cases interviewers poke at.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) { ... }
};

int main() {
    Solution s;
    { vector<int> a{2, 7, 11, 15}; assert((s.twoSum(a, 9) == vector<int>{0, 1})); }
    // at least 3 tests, including an edge case
    cout << "0001-two-sum: OK\n";
}
```

* Standard: C++17, built with `g++ -std=c++17 -O2 -Wall -Wextra`. It must be warning-tolerant but **error-free**.
* Tests use `assert` and print `OK` at the end. CI never defines `NDEBUG`.
* No stdin reading in `dsa/` or `cp-templates/` files.
* Linked-list and tree problems define their own `ListNode` / `TreeNode` plus small build helpers in the same file,
  because each file must be self-contained.

## After adding or renaming a solution

Run `node scripts/gen-index.js` to regenerate [PROBLEMS-INDEX.md](PROBLEMS-INDEX.md). CI fails if it is out of date.
