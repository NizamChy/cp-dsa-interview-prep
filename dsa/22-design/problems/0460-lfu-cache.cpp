/*
 * Problem : LFU Cache (LeetCode 460)
 * Link    : https://leetcode.com/problems/lfu-cache/
 * Pattern : Design (hash maps + frequency buckets of linked lists)
 * Level   : Hard
 *
 * Task    : Build a fixed-capacity cache with O(1) get and put that evicts the key used the
 *           fewest times; among keys tied on use count, evict the least recently used one.
 * Idea    : Group keys into buckets by use count; each bucket is a linked list ordered by recency
 *           (front = newest), i.e. one LRU list per frequency. A key's entry stores its value,
 *           count and list iterator. Touching a key moves it from bucket f to the front of bucket
 *           f + 1 in O(1). Track minFreq: it only changes in two ways - a new key resets it to 1,
 *           and touching the last key of bucket minFreq raises it by exactly 1 - so we never have
 *           to search for it. Eviction is the back of bucket minFreq. A heap would be O(log n).
 * Time    : O(1) per operation (average, hashing)      Space : O(capacity)
 * Pitfalls: capacity 0; put on an existing key counts as a use; erase empty buckets (or check
 *           emptiness) so minFreq stays meaningful; tie-break by recency.
 */
#include <bits/stdc++.h>
using namespace std;

class LFUCache {
    struct Entry {
        int val;
        int freq;
        list<int>::iterator pos;
    };
    int cap, minFreq = 0;
    unordered_map<int, Entry> entries;       // key -> entry
    unordered_map<int, list<int>> buckets;   // freq -> keys, most recent at front

    void touch(Entry& e, int key) {
        auto bucket = buckets.find(e.freq);
        bucket->second.erase(e.pos);
        if (bucket->second.empty()) {
            buckets.erase(bucket);
            if (minFreq == e.freq) ++minFreq;
        }
        ++e.freq;
        list<int>& next_bucket = buckets[e.freq];
        next_bucket.push_front(key);
        e.pos = next_bucket.begin();
    }

public:
    LFUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = entries.find(key);
        if (it == entries.end()) return -1;
        touch(it->second, key);
        return it->second.val;
    }

    void put(int key, int value) {
        if (cap <= 0) return;
        auto it = entries.find(key);
        if (it != entries.end()) {
            it->second.val = value;
            touch(it->second, key);
            return;
        }
        if ((int)entries.size() == cap) {
            auto bucket = buckets.find(minFreq);
            int victim = bucket->second.back();
            bucket->second.pop_back();
            if (bucket->second.empty()) buckets.erase(bucket);
            entries.erase(victim);
        }
        minFreq = 1;
        list<int>& ones = buckets[1];
        ones.push_front(key);
        entries.emplace(key, Entry{value, 1, ones.begin()});
    }
};

int main() {
    {
        LFUCache c(2);
        c.put(1, 1);
        c.put(2, 2);
        assert(c.get(1) == 1);     // freq(1) = 2
        c.put(3, 3);               // evicts 2 (lowest freq)
        assert(c.get(2) == -1);
        assert(c.get(3) == 3);     // freq(3) = 2, tie with 1; 1 is older
        c.put(4, 4);               // evicts 1 (LRU among freq 2)
        assert(c.get(1) == -1);
        assert(c.get(3) == 3);
        assert(c.get(4) == 4);
    }
    {   // edge: capacity 0 stores nothing
        LFUCache c(0);
        c.put(0, 0);
        assert(c.get(0) == -1);
    }
    {   // put on an existing key bumps its frequency
        LFUCache c(2);
        c.put(1, 1);
        c.put(2, 2);
        c.put(1, 5);               // freq(1) = 2
        c.put(3, 3);               // evicts 2
        assert(c.get(1) == 5);
        assert(c.get(2) == -1);
        assert(c.get(3) == 3);
    }
    {   // capacity 1
        LFUCache c(1);
        c.put(1, 1);
        assert(c.get(1) == 1);
        c.put(2, 2);               // evicts 1 even though its freq is higher (only slot)
        assert(c.get(1) == -1);
        assert(c.get(2) == 2);
    }
    cout << "0460-lfu-cache: OK\n";
}
