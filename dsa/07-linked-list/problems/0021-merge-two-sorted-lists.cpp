/*
 * Problem : Merge Two Sorted Lists (LeetCode 21)
 * Link    : https://leetcode.com/problems/merge-two-sorted-lists/
 * Pattern : Linked List (dummy head + splice)
 * Level   : Easy
 *
 * Task    : Splice two sorted linked lists into one sorted list made of their existing nodes.
 * Idea    : The smallest remaining node overall is always one of the two current heads, so repeatedly
 *           take the smaller head and append it to the result. A dummy node in front of the result
 *           removes the special case of "the result is still empty". When one list runs out, the rest
 *           of the other is already sorted and can be attached in one step.
 * Time    : O(m + n)      Space : O(1)  (recursion would use O(m + n) stack)
 * Pitfalls: Either list empty; ties (take from l1 first to keep it stable); forgetting to attach the
 *           leftover tail.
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
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy;
        ListNode* tail = &dummy;
        while (list1 && list2) {
            if (list1->val <= list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }
        tail->next = list1 ? list1 : list2;  // attach whatever is left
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
    assert((toVector(s.mergeTwoLists(build({1, 2, 4}), build({1, 3, 4}))) == vector<int>{1, 1, 2, 3, 4, 4}));
    assert(s.mergeTwoLists(nullptr, nullptr) == nullptr);                                    // edge: both empty
    assert((toVector(s.mergeTwoLists(nullptr, build({0}))) == vector<int>{0}));
    assert((toVector(s.mergeTwoLists(build({5, 6}), build({1, 2, 3}))) == vector<int>{1, 2, 3, 5, 6}));
    assert((toVector(s.mergeTwoLists(build({-3, 10}), build({-5, 0, 20}))) == vector<int>{-5, -3, 0, 10, 20}));
    cout << "0021-merge-two-sorted-lists: OK\n";
}
