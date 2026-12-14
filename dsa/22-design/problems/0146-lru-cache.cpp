/*
 * Problem : LRU Cache (LeetCode 146)
 * Link    : https://leetcode.com/problems/lru-cache/
 * Pattern : Design (hash map + doubly linked list)
 * Level   : Medium
 *
 * Task    : Build a fixed-capacity key-value cache with O(1) get and put that, when full, evicts
 *           the key that was used (read or written) longest ago.
 * Idea    : We need two things in O(1): find a key (hash map) and keep keys ordered by recency
 *           with O(1) move-to-front and remove-from-back (doubly linked list). The map stores
 *           list iterators, which std::list keeps valid across splices and other erasures, so
 *           "touch" is a splice to the front and eviction is pop_back plus one map erase.
 *           A vector or a timestamp + heap would make eviction or touching O(n) / O(log n).
 * Time    : O(1) per operation      Space : O(capacity)
 * Pitfalls: put on an existing key must update the value and count as a use (no eviction);
 *           evict before inserting; capacity 1.
 */
#include <bits/stdc++.h>
using namespace std;

class LRUCache {
    int cap;
    list<pair<int, int>> items;                                // front = most recently used
    unordered_map<int, list<pair<int, int>>::iterator> where;  // key -> node in items

public:
    LRUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = where.find(key);
        if (it == where.end()) return -1;
        items.splice(items.begin(), items, it->second);  // O(1) move to front, iterator stays valid
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = where.find(key);
        if (it != where.end()) {
            it->second->second = value;
            items.splice(items.begin(), items, it->second);
            return;
        }
        if ((int)items.size() == cap) {
            where.erase(items.back().first);
            items.pop_back();
        }
        items.emplace_front(key, value);
        where[key] = items.begin();
    }
};

int main() {
    {
        LRUCache c(2);
        c.put(1, 1);
        c.put(2, 2);
        assert(c.get(1) == 1);
        c.put(3, 3);               // evicts 2
        assert(c.get(2) == -1);
        c.put(4, 4);               // evicts 1
        assert(c.get(1) == -1);
        assert(c.get(3) == 3);
        assert(c.get(4) == 4);
    }
    {   // updating an existing key refreshes it
        LRUCache c(2);
        c.put(1, 1);
        c.put(2, 2);
        c.put(1, 10);              // 1 is now most recent
        c.put(3, 3);               // evicts 2
        assert(c.get(1) == 10);
        assert(c.get(2) == -1);
        assert(c.get(3) == 3);
    }
    {   // edge: capacity 1
        LRUCache c(1);
        c.put(2, 1);
        assert(c.get(2) == 1);
        c.put(3, 2);
        assert(c.get(2) == -1);
        assert(c.get(3) == 2);
    }
    cout << "0146-lru-cache: OK\n";
}
