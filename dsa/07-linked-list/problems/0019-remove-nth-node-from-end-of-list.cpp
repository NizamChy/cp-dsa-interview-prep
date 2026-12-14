/*
 * Problem : Remove Nth Node From End of List (LeetCode 19)
 * Link    : https://leetcode.com/problems/remove-nth-node-from-end-of-list/
 * Pattern : Linked List (two pointers with a fixed gap + dummy head)
 * Level   : Medium
 *
 * Task    : Delete the n-th node counting from the end (n is valid) and return the head, ideally in a
 *           single pass.
 * Idea    : Two passes (count length, then walk length - n) is fine but the follow-up asks for one.
 *           Move `fast` n + 1 steps ahead of `slow`, both starting at a dummy node before the head, then
 *           advance both until fast falls off the end. Because the gap stays n + 1, slow stops exactly
 *           on the node BEFORE the one to delete, so we can unlink it. The dummy makes deleting the
 *           real head (n == length) the same as any other case.
 * Time    : O(L)      Space : O(1)
 * Pitfalls: Removing the head (return dummy.next, not head); single-node list becomes empty;
 *           gap of n + 1, not n, so slow lands before the target.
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
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0, head);
        ListNode* fast = &dummy;
        ListNode* slow = &dummy;
        for (int i = 0; i <= n; i++) fast = fast->next;  // gap of n + 1 nodes
        while (fast) {
            fast = fast->next;
            slow = slow->next;
        }
        ListNode* target = slow->next;
        slow->next = target->next;
        delete target;
        return dummy.next;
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

int main() {
    Solution s;
    assert((toVector(s.removeNthFromEnd(build({1, 2, 3, 4, 5}), 2)) == vector<int>{1, 2, 3, 5}));
    assert(s.removeNthFromEnd(build({1}), 1) == nullptr);                                  // edge: becomes empty
    assert((toVector(s.removeNthFromEnd(build({1, 2}), 1)) == vector<int>{1}));            // remove the tail
    assert((toVector(s.removeNthFromEnd(build({1, 2}), 2)) == vector<int>{2}));            // remove the head
    assert((toVector(s.removeNthFromEnd(build({1, 2, 3}), 3)) == vector<int>{2, 3}));
    cout << "0019-remove-nth-node-from-end-of-list: OK\n";
}
