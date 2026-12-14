# 07 · Linked List

## The pattern

Linked-list problems are pointer surgery: you can only move forward one `next` at a time, and you
rewire `next` pointers instead of moving data. A handful of reusable moves solve almost all of them:

1. **Dummy (sentinel) head:** a fake node before the head so that inserting/removing the first node
   is not a special case.
2. **Iterative reversal** with `prev / cur / nxt`.
3. **Fast & slow pointers:** middle of the list, cycle detection (Floyd), k-th from the end with a gap.
4. **Split → transform → merge:** reorder, palindrome check, merge sort on lists.
5. **Hashing or interleaving** to map original nodes to copies (deep copy).

Interviewers like these because they test careful state handling more than clever math: draw the
boxes and arrows before you code.

## Beginner intuition

A linked list is a treasure hunt: each clue (node) holds a value and tells you where the next clue is.
You can't jump to clue number 7; you must follow the chain. Reversing the list means rewriting every
clue so it points back to the previous one. The danger: if you overwrite a clue's "next" before
remembering where it pointed, the rest of the hunt is lost forever. That is why reversal saves
`nxt` first.

**Dry run: reversing `1 -> 2 -> 3 -> null`.**

```
start      prev = null   cur = 1        list: 1 -> 2 -> 3 -> null

step 1     nxt = 2;  1->next = null;  prev = 1;  cur = 2
           reversed part: 1 -> null            rest: 2 -> 3 -> null

step 2     nxt = 3;  2->next = 1;     prev = 2;  cur = 3
           reversed part: 2 -> 1 -> null       rest: 3 -> null

step 3     nxt = null; 3->next = 2;   prev = 3;  cur = null
           reversed part: 3 -> 2 -> 1 -> null  rest: (empty)

cur is null, so return prev = 3.
```

**Fast & slow pointers.** Two runners on a track, one twice as fast. On a straight road (no cycle) the
fast one reaches the end. On a circular track the fast one laps the slow one and they meet. And when the
fast runner finishes a straight road, the slow one is exactly halfway: that's how we find the middle.

## Signals in the problem statement

* The input is a `ListNode*` (obviously), or an array whose values are valid indices (287: a hidden
  linked list where `i -> nums[i]`).
* "In place", "O(1) extra space", "without modifying values".
* "Cycle", "loop", "meet", "intersection" → fast/slow pointers.
* "Middle", "second half", "palindrome", "reorder" → find middle + reverse.
* "n-th from the end", "one pass" → two pointers with a fixed gap.
* "Deep copy", "clone" → hash map original→copy, or interleave.

## Template

```cpp
struct ListNode { int val; ListNode* next; ListNode(int x = 0, ListNode* n = nullptr) : val(x), next(n) {} };

// Dummy head: build or edit a list without special-casing the head.
ListNode dummy(0, head);
ListNode* tail = &dummy;            // ... tail->next = node; tail = tail->next;
return dummy.next;

// Reverse.
ListNode* prev = nullptr;
for (ListNode* cur = head; cur;) { ListNode* nxt = cur->next; cur->next = prev; prev = cur; cur = nxt; }
// prev is the new head

// Middle (slow ends at the last node of the first half; first half gets the extra node).
ListNode *slow = head, *fast = head;
while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }

// Cycle detection + entry (Floyd).
ListNode *s = head, *f = head;
while (f && f->next) {
    s = s->next; f = f->next->next;
    if (s == f) {                                   // met inside the cycle
        for (s = head; s != f; s = s->next, f = f->next) {}
        return s;                                   // cycle entry
    }
}
return nullptr;
```

## Complexity

Almost every optimal list algorithm is O(n) time and O(1) extra space. Recursive versions (reverse,
merge) cost O(n) stack, which matters for long lists.

## Common pitfalls

* Dereferencing `nullptr`: check `fast && fast->next` before `fast->next->next`.
* Losing the rest of the list by overwriting `next` before saving it.
* Forgetting to cut a list (`mid->next = nullptr`), which creates a cycle and an infinite loop.
* Returning the old `head` after the head was removed or moved; return `dummy.next`.
* Comparing node **values** when you mean node **identity** (cycle detection, intersection).
* Leaving the input list modified when the caller still uses it (restore it, or say so).
* Memory: in C++, removed nodes should be `delete`d in production code; mention it.

## Problems

| # | Problem | Level | Solution | Key idea |
|---|---|---|---|---|
| 206 | [Reverse Linked List](https://leetcode.com/problems/reverse-linked-list/) | Easy | [0206-reverse-linked-list.cpp](problems/0206-reverse-linked-list.cpp) | prev / cur / nxt |
| 21 | [Merge Two Sorted Lists](https://leetcode.com/problems/merge-two-sorted-lists/) | Easy | [0021-merge-two-sorted-lists.cpp](problems/0021-merge-two-sorted-lists.cpp) | dummy head, take the smaller head |
| 141 | [Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/) | Easy | [0141-linked-list-cycle.cpp](problems/0141-linked-list-cycle.cpp) | Floyd: fast gains one node per step |
| 143 | [Reorder List](https://leetcode.com/problems/reorder-list/) | Medium | [0143-reorder-list.cpp](problems/0143-reorder-list.cpp) | middle, reverse second half, weave |
| 19 | [Remove Nth Node From End of List](https://leetcode.com/problems/remove-nth-node-from-end-of-list/) | Medium | [0019-remove-nth-node-from-end-of-list.cpp](problems/0019-remove-nth-node-from-end-of-list.cpp) | gap of n+1 from a dummy |
| 138 | [Copy List with Random Pointer](https://leetcode.com/problems/copy-list-with-random-pointer/) | Medium | [0138-copy-list-with-random-pointer.cpp](problems/0138-copy-list-with-random-pointer.cpp) | interleave copies: copy of X is X->next |
| 2 | [Add Two Numbers](https://leetcode.com/problems/add-two-numbers/) | Medium | [0002-add-two-numbers.cpp](problems/0002-add-two-numbers.cpp) | grade-school addition with carry |
| 25 | [Reverse Nodes in k-Group](https://leetcode.com/problems/reverse-nodes-in-k-group/) | Hard | [0025-reverse-nodes-in-k-group.cpp](problems/0025-reverse-nodes-in-k-group.cpp) | check k nodes exist, reverse block, reconnect |
| 287 | [Find the Duplicate Number](https://leetcode.com/problems/find-the-duplicate-number/) | Medium | [0287-find-the-duplicate-number.cpp](problems/0287-find-the-duplicate-number.cpp) | `i -> nums[i]` is a list; duplicate = cycle entry |
| 234 | [Palindrome Linked List](https://leetcode.com/problems/palindrome-linked-list/) | Easy | [0234-palindrome-linked-list.cpp](problems/0234-palindrome-linked-list.cpp) | reverse second half, compare, restore |

## Practice ladder

1. [LeetCode 876 – Middle of the Linked List](https://leetcode.com/problems/middle-of-the-linked-list/) – fast & slow warm-up.
2. [LeetCode 83 – Remove Duplicates from Sorted List](https://leetcode.com/problems/remove-duplicates-from-sorted-list/) – simple relinking.
3. [LeetCode 203 – Remove Linked List Elements](https://leetcode.com/problems/remove-linked-list-elements/) – dummy head practice.
4. [LeetCode 160 – Intersection of Two Linked Lists](https://leetcode.com/problems/intersection-of-two-linked-lists/) – switch heads trick.
5. [LeetCode 142 – Linked List Cycle II](https://leetcode.com/problems/linked-list-cycle-ii/) – Floyd phase 2.
6. [LeetCode 92 – Reverse Linked List II](https://leetcode.com/problems/reverse-linked-list-ii/) – reverse a sub-range.
7. [LeetCode 148 – Sort List](https://leetcode.com/problems/sort-list/) – merge sort on a list.
8. [LeetCode 146 – LRU Cache](https://leetcode.com/problems/lru-cache/) – doubly linked list + hash map, a Google favourite.
9. [CSES 2162 – Josephus Problem I](https://cses.fi/problemset/task/2162) – circular elimination (a circular list or a queue).
10. [LeetCode 23 – Merge k Sorted Lists](https://leetcode.com/problems/merge-k-sorted-lists/) – min-heap of heads.

## Interview Q&A

1. **Why does Floyd's algorithm always detect a cycle, and why does phase 2 find the entry?**
   Inside the cycle the fast pointer gains exactly one node per step on the slow one, so the gap
   reaches 0 within one lap. For the entry: with tail length a, meeting point b into a cycle of length
   c, fast travelled twice as far: 2(a+b) = a+b+kc ⇒ a = kc − b. Walking a steps from the head and a
   steps from the meeting point both end at the entry.

2. **Iterative vs recursive reversal?**
   Same O(n) time; recursion uses O(n) stack and can overflow on long lists (10⁵+ nodes). Prefer
   iterative in production; show recursion only if asked.

3. **Why use a dummy node?**
   It removes special cases when the head changes (deleting the first node, merging into an empty
   result), which is where most linked-list bugs come from.

4. **Arrays vs linked lists: when would you actually use a list?**
   Lists give O(1) insert/delete at a known node and stable node addresses (iterators aren't
   invalidated), useful for LRU caches and free lists. Arrays win on random access and cache locality;
   in practice `vector` beats `list` for most workloads.

5. **Copy List with Random Pointer: hash map vs interleaving?**
   Hash map: two clean passes, O(n) extra memory, doesn't touch the input. Interleaving: O(1) extra but
   temporarily mutates the input, which is a problem if other threads read it. Say both and pick based
   on the constraint.

6. **Find the Duplicate Number: what other approaches exist and why are they ruled out?**
   Sort (modifies input), hash set (O(n) space), sign-marking (modifies input), binary search on the
   value range counting `<= mid` (O(n log n), O(1) space, valid). Floyd is O(n) time and O(1) space.

7. **How do you detect where two lists intersect?**
   Walk pointers A and B; when one hits the end, continue from the other list's head. After at most
   m + n steps they meet at the intersection (or both reach null), because each walked a + c + b.

8. **How would you sort a linked list in O(n log n)?**
   Merge sort: split at the middle (fast/slow), sort halves, merge (LC 21). Bottom-up merge sort gives
   O(1) extra space; quicksort is a poor fit (no random access, bad pivots).

9. **Add Two Numbers with digits stored most-significant first (LC 445)?**
   Push both lists onto stacks (or reverse them), add from the top, and build the result by inserting
   at the head.

## Follow-ups Google likes

* Return the node where the cycle begins (142), and the cycle length.
* Reverse only positions m..n (92), or reverse in k-groups including the last partial group.
* Do it without modifying the input (palindrome via recursion or restore after reversing).
* Design LRU / LFU cache (doubly linked list + hash map).
* Merge k sorted lists (heap, or divide and conquer) and its complexity O(N log k).
* Flatten a multilevel doubly linked list; rotate a list by k.
