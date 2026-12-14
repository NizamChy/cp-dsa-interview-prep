/*
 * Problem : Copy List with Random Pointer (LeetCode 138)
 * Link    : https://leetcode.com/problems/copy-list-with-random-pointer/
 * Pattern : Linked List (deep copy; interleaving trick)
 * Level   : Medium
 *
 * Task    : Each node has `next` and a `random` pointer to any node or null. Build a completely
 *           independent copy whose pointers mirror the original's structure.
 * Idea    : The difficulty is that `random` may point to a node not yet copied. The simple fix is a
 *           hash map original -> copy (two passes, O(n) extra). The O(1)-extra trick stores that map
 *           inside the list: (1) insert each copy right after its original (A A' B B' ...), so the copy
 *           of X is always X->next; (2) set copy->random = original->random->next; (3) split the two
 *           interleaved lists apart, restoring the original.
 * Time    : O(n)      Space : O(1) extra (besides the copy itself)
 * Pitfalls: random == nullptr; random pointing to itself; restoring the original list's next pointers
 *           in step 3 (the caller still owns it); empty list.
 */
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int _val) : val(_val), next(nullptr), random(nullptr) {}
};

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        // 1. Interleave: A -> A' -> B -> B' -> ...
        for (Node* cur = head; cur; cur = cur->next->next) {
            Node* copy = new Node(cur->val);
            copy->next = cur->next;
            cur->next = copy;
        }
        // 2. The copy of X is X->next, so the copy's random is original random's next.
        for (Node* cur = head; cur; cur = cur->next->next)
            cur->next->random = cur->random ? cur->random->next : nullptr;
        // 3. Unweave into two lists.
        Node* copyHead = head->next;
        for (Node* cur = head; cur; cur = cur->next) {
            Node* copy = cur->next;
            cur->next = copy->next;
            copy->next = copy->next ? copy->next->next : nullptr;
        }
        return copyHead;
    }
};

// Builds a list from (value, random index or -1) pairs.
Node* build(const vector<pair<int, int>>& spec) {
    vector<Node*> nodes;
    for (auto& [v, r] : spec) nodes.push_back(new Node(v));
    for (int i = 0; i < (int)nodes.size(); i++) {
        if (i + 1 < (int)nodes.size()) nodes[i]->next = nodes[i + 1];
        if (spec[i].second >= 0) nodes[i]->random = nodes[spec[i].second];
    }
    return nodes.empty() ? nullptr : nodes[0];
}

// Describes a list as (value, random index or -1) pairs, the inverse of build.
vector<pair<int, int>> describe(Node* head) {
    unordered_map<Node*, int> index;
    int i = 0;
    for (Node* cur = head; cur; cur = cur->next) index[cur] = i++;
    vector<pair<int, int>> out;
    for (Node* cur = head; cur; cur = cur->next) out.push_back({cur->val, cur->random ? index[cur->random] : -1});
    return out;
}

// True if no node of list a is also a node of list b.
bool disjoint(Node* a, Node* b) {
    unordered_set<Node*> seen;
    for (; a; a = a->next) seen.insert(a);
    for (; b; b = b->next)
        if (seen.count(b)) return false;
    return true;
}

int main() {
    Solution s;
    {
        vector<pair<int, int>> spec{{7, -1}, {13, 0}, {11, 4}, {10, 2}, {1, 0}};
        Node* original = build(spec);
        Node* copy = s.copyRandomList(original);
        assert((describe(copy) == spec));
        assert((describe(original) == spec));   // original restored
        assert(disjoint(original, copy));       // deep copy, no shared nodes
    }
    {
        vector<pair<int, int>> spec{{1, 1}, {2, 1}};  // random pointing to itself
        Node* original = build(spec);
        Node* copy = s.copyRandomList(original);
        assert((describe(copy) == spec) && disjoint(original, copy));
    }
    {
        vector<pair<int, int>> spec{{3, -1}, {3, 0}, {3, -1}};
        Node* original = build(spec);
        Node* copy = s.copyRandomList(original);
        assert((describe(copy) == spec) && disjoint(original, copy));
    }
    assert(s.copyRandomList(nullptr) == nullptr);   // edge: empty
    cout << "0138-copy-list-with-random-pointer: OK\n";
}
