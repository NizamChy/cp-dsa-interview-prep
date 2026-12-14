/*
 * Problem : Design HashMap (LeetCode 706)
 * Link    : https://leetcode.com/problems/design-hashmap/
 * Pattern : Design (hash table with separate chaining)
 * Level   : Easy
 *
 * Task    : Implement an int -> int map with put, get (-1 if absent) and remove, without using a
 *           library hash table.
 * Idea    : A direct-address array of 10^6 + 1 slots works for this key range but wastes memory
 *           and does not generalise. Instead hash the key to one of B buckets and keep a short
 *           list of (key, value) pairs per bucket (separate chaining). With a prime B and keys
 *           spread out, each chain has O(n / B) entries, so operations are O(1) on average.
 *           Production tables also resize (rehash into 2B buckets) when the load factor n / B
 *           passes ~0.75-1 to keep chains short.
 * Time    : O(1) average, O(n) worst case per operation      Space : O(B + n)
 * Pitfalls: put on an existing key must overwrite, not duplicate; remove of a missing key is a
 *           no-op; negative keys would need a non-negative hash (not in this problem).
 */
#include <bits/stdc++.h>
using namespace std;

class MyHashMap {
    static constexpr int BUCKETS = 10007;  // prime spreads patterned keys
    vector<list<pair<int, int>>> table;

    list<pair<int, int>>& chainFor(int key) { return table[key % BUCKETS]; }

public:
    MyHashMap() : table(BUCKETS) {}

    void put(int key, int value) {
        auto& chain = chainFor(key);
        for (auto& kv : chain)
            if (kv.first == key) { kv.second = value; return; }
        chain.emplace_back(key, value);
    }

    int get(int key) {
        for (auto& kv : chainFor(key))
            if (kv.first == key) return kv.second;
        return -1;
    }

    void remove(int key) {
        auto& chain = chainFor(key);
        for (auto it = chain.begin(); it != chain.end(); ++it)
            if (it->first == key) { chain.erase(it); return; }
    }
};

int main() {
    {
        MyHashMap m;
        m.put(1, 1);
        m.put(2, 2);
        assert(m.get(1) == 1);
        assert(m.get(3) == -1);
        m.put(2, 1);               // overwrite
        assert(m.get(2) == 1);
        m.remove(2);
        assert(m.get(2) == -1);
    }
    {   // keys that collide in the same bucket stay independent
        MyHashMap m;
        m.put(5, 50);
        m.put(5 + 10007, 60);
        m.put(5 + 2 * 10007, 70);
        assert(m.get(5) == 50 && m.get(5 + 10007) == 60 && m.get(5 + 2 * 10007) == 70);
        m.remove(5 + 10007);
        assert(m.get(5) == 50 && m.get(5 + 10007) == -1 && m.get(5 + 2 * 10007) == 70);
    }
    {   // edge: remove a missing key, key 0 and the largest key
        MyHashMap m;
        m.remove(42);
        m.put(0, 7);
        m.put(1000000, 8);
        assert(m.get(0) == 7 && m.get(1000000) == 8);
    }
    cout << "0706-design-hashmap: OK\n";
}
