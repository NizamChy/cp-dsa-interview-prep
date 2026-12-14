/*
 * Problem : Add Two Numbers (LeetCode 2)
 * Link    : https://leetcode.com/problems/add-two-numbers/
 * Pattern : Linked List (digit-by-digit with carry)
 * Level   : Medium
 *
 * Task    : Two non-negative numbers are stored as linked lists of digits, least significant digit
 *           first. Return their sum in the same format.
 * Idea    : Converting to integers overflows (lists can have 100 digits). But the lists are already in
 *           the order we add by hand: units first. So walk both lists together, add the two digits plus
 *           the carry, emit sum % 10 and carry sum / 10. Keep going while either list has digits OR a
 *           carry remains, treating a finished list as 0.
 * Time    : O(max(m, n))      Space : O(max(m, n)) for the result
 * Pitfalls: A final carry creates an extra node (5 + 5 = 10); lists of different lengths;
 *           follow-up LC 445 stores the most significant digit first (use stacks or reverse).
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
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy;
        ListNode* tail = &dummy;
        int carry = 0;
        while (l1 || l2 || carry) {
            int sum = carry;
            if (l1) { sum += l1->val; l1 = l1->next; }
            if (l2) { sum += l2->val; l2 = l2->next; }
            carry = sum / 10;
            tail = tail->next = new ListNode(sum % 10);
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
    // 342 + 465 = 807
    assert((toVector(s.addTwoNumbers(build({2, 4, 3}), build({5, 6, 4}))) == vector<int>{7, 0, 8}));
    // 0 + 0 = 0 (edge)
    assert((toVector(s.addTwoNumbers(build({0}), build({0}))) == vector<int>{0}));
    // 9999999 + 9999 = 10009998, different lengths and a final carry
    assert((toVector(s.addTwoNumbers(build({9, 9, 9, 9, 9, 9, 9}), build({9, 9, 9, 9}))) ==
            vector<int>{8, 9, 9, 9, 0, 0, 0, 1}));
    // 5 + 5 = 10, carry creates a new node
    assert((toVector(s.addTwoNumbers(build({5}), build({5}))) == vector<int>{0, 1}));
    cout << "0002-add-two-numbers: OK\n";
}
