/*
 * Problem : Linked List Cycle (LeetCode 141)
 * Link    : https://leetcode.com/problems/linked-list-cycle/
 * Pattern : Linked List (fast & slow pointers, Floyd)
 * Level   : Easy
 *
 * Task    : Decide whether following `next` pointers from the head ever revisits a node.
 * Idea    : A hash set of visited nodes works in O(n) memory. Floyd's tortoise and hare uses O(1): slow
 *           moves one step, fast moves two. Without a cycle, fast reaches nullptr. With a cycle, once
 *           both are inside it, the gap between them shrinks by exactly 1 each step (fast gains one
 *           node per step), so the gap must hit 0 and they meet within one lap; it can't "jump over".
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Check fast AND fast->next before advancing two steps; compare node addresses, not values;
 *           empty list; a single node pointing to itself.
 */
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    bool hasCycle(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) return true;
        }
        return false;
    }
};

// Builds a list from values; if pos >= 0 the tail's next points to the node at index pos.
ListNode* buildWithCycle(const vector<int>& v, int pos) {
    vector<ListNode*> nodes;
    for (int x : v) nodes.push_back(new ListNode(x));
    for (int i = 0; i + 1 < (int)nodes.size(); i++) nodes[i]->next = nodes[i + 1];
    if (pos >= 0 && !nodes.empty()) nodes.back()->next = nodes[pos];
    return nodes.empty() ? nullptr : nodes[0];
}

int main() {
    Solution s;
    assert(s.hasCycle(buildWithCycle({3, 2, 0, -4}, 1)));
    assert(s.hasCycle(buildWithCycle({1, 2}, 0)));
    assert(!s.hasCycle(buildWithCycle({1}, -1)));
    assert(!s.hasCycle(nullptr));                                // edge: empty
    assert(s.hasCycle(buildWithCycle({1}, 0)));                  // edge: self-loop
    assert(!s.hasCycle(buildWithCycle({1, 1, 1, 1}, -1)));       // equal values, no cycle
    cout << "0141-linked-list-cycle: OK\n";
}
