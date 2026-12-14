/*
 * Problem : Reverse Nodes in k-Group (LeetCode 25)
 * Link    : https://leetcode.com/problems/reverse-nodes-in-k-group/
 * Pattern : Linked List (segment reversal with a dummy head)
 * Level   : Hard
 *
 * Task    : Reverse the list's nodes in consecutive blocks of k; a final block shorter than k stays as
 *           it is. Relink nodes only, with O(1) extra memory.
 * Idea    : It is LC 206 applied to one block at a time, plus careful reconnection. Keep `groupPrev`,
 *           the node just before the current block (a dummy at first). First check that k nodes exist
 *           (otherwise stop: the tail stays in order). Reverse those k nodes, using the node after the
 *           block as the initial `prev` so the reversed block's last node already points onward. Then
 *           hook groupPrev to the new block head; the old block head is now its tail and becomes the
 *           next groupPrev.
 * Time    : O(n)  (each node is visited twice: count + reverse)      Space : O(1)
 * Pitfalls: Reversing the short last block; losing the link to the rest of the list; k = 1 (no change);
 *           k equal to the length (whole list reversed).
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
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode dummy(0, head);
        ListNode* groupPrev = &dummy;
        while (true) {
            // Find the k-th node of this block; stop if the block is incomplete.
            ListNode* kth = groupPrev;
            for (int i = 0; i < k && kth; i++) kth = kth->next;
            if (!kth) break;
            ListNode* groupNext = kth->next;
            // Reverse the block; starting prev at groupNext links the block's new tail onward.
            ListNode* prev = groupNext;
            ListNode* cur = groupPrev->next;
            while (cur != groupNext) {
                ListNode* nxt = cur->next;
                cur->next = prev;
                prev = cur;
                cur = nxt;
            }
            ListNode* oldHead = groupPrev->next;  // now the tail of the reversed block
            groupPrev->next = kth;                // kth is the new head of the block
            groupPrev = oldHead;
        }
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
    assert((toVector(s.reverseKGroup(build({1, 2, 3, 4, 5}), 2)) == vector<int>{2, 1, 4, 3, 5}));
    assert((toVector(s.reverseKGroup(build({1, 2, 3, 4, 5}), 3)) == vector<int>{3, 2, 1, 4, 5}));
    assert((toVector(s.reverseKGroup(build({1, 2, 3}), 1)) == vector<int>{1, 2, 3}));           // k = 1
    assert((toVector(s.reverseKGroup(build({1, 2, 3, 4}), 4)) == vector<int>{4, 3, 2, 1}));     // k = n
    assert((toVector(s.reverseKGroup(build({1}), 2)) == vector<int>{1}));                       // edge: k > n
    assert((toVector(s.reverseKGroup(build({1, 2, 3, 4, 5, 6}), 2)) == vector<int>{2, 1, 4, 3, 6, 5}));
    cout << "0025-reverse-nodes-in-k-group: OK\n";
}
