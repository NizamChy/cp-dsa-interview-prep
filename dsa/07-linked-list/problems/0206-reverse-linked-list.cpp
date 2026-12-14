/*
 * Problem : Reverse Linked List (LeetCode 206)
 * Link    : https://leetcode.com/problems/reverse-linked-list/
 * Pattern : Linked List (pointer reversal)
 * Level   : Easy
 *
 * Task    : Reverse a singly linked list and return the new head.
 * Idea    : Copying values into an array and writing them back uses O(n) memory. Instead walk the list
 *           once and flip each `next` pointer to point backwards. Three pointers are needed: prev (the
 *           already reversed part), cur (the node being flipped) and next (saved BEFORE flipping,
 *           because flipping destroys the only link to the rest of the list). Invariant: prev is the
 *           head of a correctly reversed prefix, cur is the head of the untouched suffix.
 * Time    : O(n)      Space : O(1)  (the recursive version is O(n) stack)
 * Pitfalls: Losing the rest of the list by not saving next; returning cur (nullptr) instead of prev;
 *           empty list and single node.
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
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* cur = head;
        while (cur) {
            ListNode* nxt = cur->next;  // save the rest before breaking the link
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        return prev;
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
    assert((toVector(s.reverseList(build({1, 2, 3, 4, 5}))) == vector<int>{5, 4, 3, 2, 1}));
    assert((toVector(s.reverseList(build({1, 2}))) == vector<int>{2, 1}));
    assert(s.reverseList(nullptr) == nullptr);                                   // edge: empty
    assert((toVector(s.reverseList(build({7}))) == vector<int>{7}));             // edge: one node
    cout << "0206-reverse-linked-list: OK\n";
}
