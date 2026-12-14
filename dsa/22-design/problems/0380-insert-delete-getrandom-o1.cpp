/*
 * Problem : Insert Delete GetRandom O(1) (LeetCode 380)
 * Link    : https://leetcode.com/problems/insert-delete-getrandom-o1/
 * Pattern : Design (array + hash map of indices, swap-with-last delete)
 * Level   : Medium
 *
 * Task    : A set of ints supporting insert, remove and "return a uniformly random member", each
 *           in average O(1).
 * Idea    : A hash set alone cannot pick a uniform random element in O(1) (no indexing); an array
 *           alone cannot find an element in O(1). Keep both: values in a vector (random pick =
 *           random index) and value -> index in a hash map. To delete from the middle of the
 *           vector in O(1), move the last element into the hole, update its index in the map,
 *           and pop_back. Order in the vector does not matter for a set, so this is allowed.
 * Time    : O(1) average per operation      Space : O(n)
 * Pitfalls: Removing the last element itself (the swap is with itself - update the map before
 *           erasing the key); a fixed-seed engine instead of rand() % n (modulo bias is minor here).
 */
#include <bits/stdc++.h>
using namespace std;

class RandomizedSet {
    vector<int> vals;
    unordered_map<int, int> indexOf;  // value -> position in vals
    mt19937 rng{12345};

public:
    RandomizedSet() {}

    bool insert(int val) {
        if (indexOf.count(val)) return false;
        indexOf[val] = vals.size();
        vals.push_back(val);
        return true;
    }

    bool remove(int val) {
        auto it = indexOf.find(val);
        if (it == indexOf.end()) return false;
        int hole = it->second, last = vals.back();
        vals[hole] = last;
        indexOf[last] = hole;
        vals.pop_back();
        indexOf.erase(val);  // after the update above, so removing the last element works too
        return true;
    }

    int getRandom() {
        uniform_int_distribution<int> pick(0, (int)vals.size() - 1);
        return vals[pick(rng)];
    }
};

int main() {
    {
        RandomizedSet rs;
        assert(rs.insert(1));
        assert(!rs.remove(2));
        assert(rs.insert(2));
        int r = rs.getRandom();
        assert(r == 1 || r == 2);              // membership, not a specific value
        assert(rs.remove(1));
        assert(!rs.insert(2));
        assert(rs.getRandom() == 2);           // only one element left: deterministic
    }
    {   // edge: remove the element that is currently last, then reuse it
        RandomizedSet rs;
        assert(rs.insert(10));
        assert(rs.insert(20));
        assert(rs.remove(20));
        assert(!rs.remove(20));
        assert(rs.getRandom() == 10);
        assert(rs.insert(20));
        assert(rs.remove(10));
        assert(rs.getRandom() == 20);
    }
    {   // many operations: every random pick is a current member
        RandomizedSet rs;
        set<int> model;
        mt19937 g(7);
        for (int i = 0; i < 2000; ++i) {
            int v = g() % 50;
            if (g() % 2) assert(rs.insert(v) == model.insert(v).second);
            else assert(rs.remove(v) == (model.erase(v) == 1));
            if (!model.empty()) assert(model.count(rs.getRandom()) == 1);
        }
    }
    cout << "0380-insert-delete-getrandom-o1: OK\n";
}
