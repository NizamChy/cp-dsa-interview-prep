# 05 · Stack and Monotonic Stack

## The pattern

A **stack** is last-in-first-out: you can only touch the newest item. Reach for it whenever the most
recent unfinished thing must be resolved first: matching brackets, nested structures, undo, evaluating
expressions, iterative DFS.

A **monotonic stack** keeps its items in increasing (or decreasing) order by popping anything that
would break the order before pushing. The moment an item is popped is exactly the moment we learn its
**next greater (or smaller) element**, and the item left below it after the pop is its **previous**
greater/smaller element. Every index is pushed once and popped once, so all "nearest larger/smaller"
answers come out in O(n) total.

## Beginner intuition

A stack is a pile of plates: you add to the top and take from the top. Brackets work the same way:
the last bracket you opened is the first one you must close.

A monotonic stack is a waiting room. Everyone inside wants to know "who is the first person taller
than me to walk in after me?". When a newcomer arrives, every shorter person still waiting has just
got their answer (it's the newcomer), so they leave. The people who remain are always sorted from
tallest (arrived earliest) to shortest (arrived latest), which is why only the top needs checking.

**Dry run: Daily Temperatures on `[73, 74, 75, 71, 69, 72, 76]`.** The stack holds indices of days
still waiting for a warmer day (their temperatures go down from bottom to top).

| i | temp | popped (answer = i - j) | stack after (index:temp) |
|---|---|---|---|
| 0 | 73 | – | [0:73] |
| 1 | 74 | 0 → 1 | [1:74] |
| 2 | 75 | 1 → 1 | [2:75] |
| 3 | 71 | – | [2:75, 3:71] |
| 4 | 69 | – | [2:75, 3:71, 4:69] |
| 5 | 72 | 4 → 1, 3 → 2 | [2:75, 5:72] |
| 6 | 76 | 5 → 1, 2 → 4 | [6:76] |

Day 6 is never popped, so its answer stays 0. Result: `[1, 1, 4, 2, 1, 1, 0]`.

## Signals in the problem statement

* Brackets, nesting, "decode", "simplify path", "undo", "backspace".
* Expression evaluation (postfix, infix with precedence → two stacks).
* "Next / previous greater (or smaller) element", "how many days until …", "stock span".
* "Largest rectangle", "maximal rectangle", "trapping water" (bars blocked by taller/shorter bars).
* "Remove k digits to make the smallest number", "smallest subsequence" (greedy + monotonic stack).
* O(1) min/max alongside stack operations.

## Template

```cpp
// Next greater element to the right for every index (-1 if none).
vector<int> nxt(n, -1), st;                // st holds indices; values decrease bottom -> top
for (int i = 0; i < n; i++) {
    while (!st.empty() && a[st.back()] < a[i]) { nxt[st.back()] = i; st.pop_back(); }
    st.push_back(i);
}
// Variations:
//   next SMALLER           -> pop while a[top] > a[i]
//   previous greater/smaller -> the element left on top AFTER popping, before pushing i
//   circular array          -> loop i over [0, 2n) and use a[i % n]
//   ">=" vs ">"             -> decides how equal values are treated; pick it deliberately

// Matching / nesting.
stack<char> st;
for (char c : s) {
    if (isOpen(c)) st.push(c);
    else { if (st.empty() || !matches(st.top(), c)) return false; st.pop(); }
}
return st.empty();
```

## Complexity

O(n) time: each element is pushed once and popped at most once (amortized argument), O(n) space for
the stack in the worst case (a monotonic input never pops).

## Common pitfalls

* Calling `top()`/`pop()` on an empty stack (undefined behaviour in C++).
* Storing values when you need distances or widths: store **indices**.
* Strict vs non-strict comparison: it decides whether equal elements block each other.
* Forgetting to process what remains in the stack at the end (sentinel value or a final loop).
* Operand order in RPN: the first pop is the **right** operand.
* Multi-digit numbers when parsing character by character.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 20 | [Valid Parentheses](https://leetcode.com/problems/valid-parentheses/) | Easy | [0020-valid-parentheses.cpp](problems/0020-valid-parentheses.cpp) | push the expected closer, compare on close |
| 155 | [Min Stack](https://leetcode.com/problems/min-stack/) | Medium | [0155-min-stack.cpp](problems/0155-min-stack.cpp) | store (value, min so far) pairs |
| 150 | [Evaluate Reverse Polish Notation](https://leetcode.com/problems/evaluate-reverse-polish-notation/) | Medium | [0150-evaluate-reverse-polish-notation.cpp](problems/0150-evaluate-reverse-polish-notation.cpp) | operator pops b then a, pushes a op b |
| 739 | [Daily Temperatures](https://leetcode.com/problems/daily-temperatures/) | Medium | [0739-daily-temperatures.cpp](problems/0739-daily-temperatures.cpp) | next greater element via decreasing stack |
| 84 | [Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/) | Hard | [0084-largest-rectangle-in-histogram.cpp](problems/0084-largest-rectangle-in-histogram.cpp) | increasing stack; pop gives both smaller neighbours |
| 853 | [Car Fleet](https://leetcode.com/problems/car-fleet/) | Medium | [0853-car-fleet.cpp](problems/0853-car-fleet.cpp) | sort by position desc, new fleet when arrival time grows |
| 394 | [Decode String](https://leetcode.com/problems/decode-string/) | Medium | [0394-decode-string.cpp](problems/0394-decode-string.cpp) | push (prefix, k) on `[`, expand on `]` |
| 496 | [Next Greater Element I](https://leetcode.com/problems/next-greater-element-i/) | Easy | [0496-next-greater-element-i.cpp](problems/0496-next-greater-element-i.cpp) | one monotonic pass over nums2 + hash map |

## Practice ladder

1. [LeetCode 844 – Backspace String Compare](https://leetcode.com/problems/backspace-string-compare/) – stack (or two pointers from the back).
2. [LeetCode 232 – Implement Queue using Stacks](https://leetcode.com/problems/implement-queue-using-stacks/) – amortized O(1) with two stacks.
3. [LeetCode 503 – Next Greater Element II](https://leetcode.com/problems/next-greater-element-ii/) – circular array, loop 2n.
4. [CSES 1645 – Nearest Smaller Values](https://cses.fi/problemset/task/1645) – previous smaller element.
5. [Codeforces 5C – Longest Regular Bracket Sequence](https://codeforces.com/problemset/problem/5/C) – stack of indices for bracket matching.
6. [LeetCode 901 – Online Stock Span](https://leetcode.com/problems/online-stock-span/) – previous greater, online.
7. [LeetCode 402 – Remove K Digits](https://leetcode.com/problems/remove-k-digits/) – greedy increasing stack.
8. [CSES 1142 – Advertisement](https://cses.fi/problemset/task/1142) – largest rectangle in a histogram.
9. [LeetCode 85 – Maximal Rectangle](https://leetcode.com/problems/maximal-rectangle/) – histogram per row of a 0/1 matrix.

## Interview Q&A

1. **Why is the monotonic stack O(n) when there is a `while` inside a `for`?**
   Each index is pushed exactly once and popped at most once, so the total number of pops over the
   whole run is at most n. Amortized O(1) per element.

2. **How do you know whether to keep the stack increasing or decreasing?**
   Ask what event resolves an element. "Next greater" is resolved by a bigger arrival, which pops every
   smaller item on top, so whatever stays is decreasing from bottom to top. "Next smaller" (and the
   histogram) is resolved by a smaller arrival, so the stack stays increasing.

3. **Largest rectangle: why does popping give both boundaries?**
   The stack is increasing, so the element below the popped bar is the nearest bar to its left that is
   shorter, and the bar that caused the pop is the nearest shorter (or equal) bar to its right. Between
   them every bar is at least as tall, so the popped height spans exactly that width.

4. **Min Stack in O(1) extra space per element?**
   Store differences: push `val - min` and update min when `val < min`; a negative stored value means
   the minimum changed here, and popping it restores `min = min - stored`. Needs `long long` to avoid
   overflow. The pair version is simpler and what most interviewers expect first.

5. **How would you evaluate an infix expression with + - * / and parentheses (LC 224 / 227)?**
   Two stacks (numbers and operators) with precedence (shunting-yard), or one stack where `*`/`/` are
   applied immediately and `+`/`-` push signed numbers. Parentheses push the current state, like 394.

6. **Recursion vs explicit stack for Decode String: which would you ship?**
   Recursion is shorter but depth equals nesting depth; adversarial input with deep nesting can overflow
   the call stack. The explicit stack has the same complexity and no depth limit.

7. **Car Fleet: why sort by position descending, and why `<=` merges?**
   Cars can't pass, so each car is limited only by the fleet directly in front. Processing from the
   front lets each car compare with that fleet's arrival time. Equal time means it catches up exactly
   at the target, which the problem counts as the same fleet.

8. **Implement a queue with stacks: what is the complexity?**
   Push to an "in" stack; pop from an "out" stack, refilling it from "in" only when empty. Each element
   moves at most twice, so every operation is amortized O(1).

## Follow-ups Google likes

* Next greater element in a **circular** array (503) or in a linked list.
* Maximal Rectangle in a binary matrix (85): histogram per row + this folder's 84.
* Sum of subarray minimums (907): previous/next smaller for each element, contribution counting.
* Stock span / online version: answer as each value arrives.
* Basic Calculator I/II/III with precedence and parentheses.
* Max stack / max queue supporting O(1) max (pair trick; monotonic deque for the queue).
