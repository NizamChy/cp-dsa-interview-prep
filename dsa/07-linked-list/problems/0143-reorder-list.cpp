/*
 * Problem : Reorder List (LeetCode 143)
 * Link    : https://leetcode.com/problems/reorder-list/
 * Pattern : Linked List (find middle + reverse + merge)
 * Level   : Medium
 *
 * Task    : Rearrange nodes L0, L1, ..., Ln into L0, Ln, L1, Ln-1, L2, ... in place (relink nodes,
 *           do not change values).
 * Idea    : Copying nodes into an array gives easy random access but O(n) memory. Note the target
 *           order alternates the first half with the REVERSED second half. So: (1) find the middle with
 *           slow/fast pointers, (2) cut the list there and reverse the second half, (3) weave the two
 *           halves together one node from each. All three steps are O(n) time and O(1) space.
 * Time    : O(n)      Space : O(1)
 * Pitfalls: Cut the first half (mid->next = nullptr) or the result has a cycle; for odd length the
 *           first half keeps the extra (middle) node; lists of length 1 and 2 are unchanged.
 */
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* nxt) : val(x), next(nxt) {}
};

class Solution {
public:
    void reorderList(ListNode* head) {
        if (!head || !head->next) return;
        // 1. Middle: slow ends at the last node of the first half.
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast->next && fast->next->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        // 2. Cut and reverse the second half.
        ListNode* second = slow->next;
        slow->next = nullptr;
        ListNode* prev = nullptr;
        while (second) {
            ListNode* nxt = second->next;
            second->next = prev;
            prev = second;
            second = nxt;
        }
        // 3. Weave: first half node, then second half node.
        ListNode* a = head;
        ListNode* b = prev;
        while (b) {
            ListNode* aNext = a->next;
            ListNode* bNext = b->next;
            a->next = b;
            b->next = aNext;
            a = aNext;
            b = bNext;
        }
    }
};

ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) tail = tail->next = new ListNode(x);
    return dummy.next;
}

vector<int> toVector(ListNode* head) {
    vector<int> out;
    for (; head; head = head->next) out.push_back(head->val);
    return out;
}

vector<int> reordered(const vector<int>& v) {
    Solution s;
    ListNode* head = build(v);
    s.reorderList(head);
    return toVector(head);
}

int main() {
    assert((reordered({1, 2, 3, 4}) == vector<int>{1, 4, 2, 3}));
    assert((reordered({1, 2, 3, 4, 5}) == vector<int>{1, 5, 2, 4, 3}));   // odd length
    assert((reordered({1}) == vector<int>{1}));                           // edge: one node
    assert((reordered({1, 2}) == vector<int>{1, 2}));
    assert((reordered({1, 2, 3}) == vector<int>{1, 3, 2}));
    Solution s;
    s.reorderList(nullptr);                                               // edge: empty, must not crash
    cout << "0143-reorder-list: OK\n";
}
