/*
 * Problem : C++ STL cheat sheet (self-test, not a LeetCode problem)
 * Link    : https://en.cppreference.com/w/cpp/container
 * Pattern : Complexity & C++ STL
 * Level   : Easy
 *
 * Task    : Exercise every container and algorithm an interview solution normally needs,
 *           with an assert next to each call so the expected behaviour is written down.
 * Idea    : One small block per tool. Read it top to bottom before an interview; every
 *           line here compiles under g++ -std=c++17 and is checked by CI.
 * Time    : see the comment on each block      Space : O(1) extra per block
 * Pitfalls: int overflow, erase-while-iterating, priority_queue being a MAX-heap by default,
 *           unique() not shrinking the container, size() being unsigned.
 */
#include <bits/stdc++.h>
using namespace std;

// Custom hash so pair<int,int> can be an unordered_map / unordered_set key.
// std::hash has no specialization for pair, so this is required.
struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        // splitmix64-style mixing: cheap and avoids the "h1 ^ h2" collision trap ((a,b) vs (b,a)).
        uint64_t x = ((uint64_t)(uint32_t)p.first << 32) | (uint32_t)p.second;
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return (size_t)(x ^ (x >> 31));
    }
};

struct Task {
    int priority;
    string name;
};

void vectorDemo() {
    // push_back is amortized O(1); operator[] is O(1); insert/erase in the middle is O(n).
    vector<int> v;
    for (int i = 0; i < 5; i++) v.push_back(i * i);          // 0 1 4 9 16
    assert(v.size() == 5 && v.back() == 16 && v.front() == 0);
    v.pop_back();                                             // 0 1 4 9
    v.insert(v.begin() + 1, 7);                               // 0 7 1 4 9
    assert((v == vector<int>{0, 7, 1, 4, 9}));
    v.erase(v.begin());                                       // 7 1 4 9
    assert((v == vector<int>{7, 1, 4, 9}));

    vector<vector<int>> grid(3, vector<int>(4, -1));          // 3x4 filled with -1
    assert(grid.size() == 3 && grid[2].size() == 4 && grid[1][3] == -1);

    vector<int> w(4);                                         // value-initialized to 0
    assert((w == vector<int>{0, 0, 0, 0}));
    w.assign(2, 5);
    assert((w == vector<int>{5, 5}));

    // size() is unsigned: v.size() - 1 underflows on an empty vector. Cast first.
    vector<int> empty;
    assert((int)empty.size() - 1 == -1);

    // Erase-remove idiom: remove all odd values in O(n).
    vector<int> e{1, 2, 3, 4, 5, 6};
    e.erase(remove_if(e.begin(), e.end(), [](int x) { return x % 2 != 0; }), e.end());
    assert((e == vector<int>{2, 4, 6}));
}

void stringDemo() {
    string s = "hello";
    s += " world";                                           // amortized O(len appended)
    assert(s == "hello world");
    assert(s.substr(6) == "world" && s.substr(0, 5) == "hello");  // substr(pos, len) copies: O(len)
    assert(s.find("wor") == 6);
    assert(s.find("xyz") == string::npos);
    reverse(s.begin(), s.end());
    assert(s == "dlrow olleh");

    assert(to_string(-42) == "-42" && stoi("123") == 123 && stoll("10000000000") == 10000000000LL);
    assert(isdigit('7') && isalpha('a') && !isalnum('#') && tolower('Q') == 'q');

    // Split by spaces with a stringstream.
    stringstream ss("a bb  ccc");
    vector<string> words;
    for (string w; ss >> w;) words.push_back(w);
    assert((words == vector<string>{"a", "bb", "ccc"}));

    // Character counting with a fixed array beats a map for small alphabets.
    int freq[26] = {};
    for (char c : string("banana")) freq[c - 'a']++;
    assert(freq['a' - 'a'] == 3 && freq['n' - 'a'] == 2);
}

void pairTupleDemo() {
    pair<int, string> p{2, "b"};
    assert(p.first == 2 && p.second == "b");
    // Pairs and tuples compare lexicographically, which makes them perfect sort keys.
    assert((make_pair(1, 9) < make_pair(2, 0)));
    assert((make_pair(1, 2) < make_pair(1, 3)));

    tuple<int, char, double> t{1, 'x', 2.5};
    assert(get<0>(t) == 1 && get<1>(t) == 'x');
    auto [a, b, c] = t;                                       // structured bindings (C++17)
    assert(a == 1 && b == 'x' && c == 2.5);
}

void mapDemo() {
    // map: red-black tree, ordered keys, O(log n) per operation.
    map<string, int> m;
    m["bob"] = 3;
    m["alice"] = 5;
    m["carol"]++;                                             // operator[] inserts 0 first
    assert(m.size() == 3 && m["carol"] == 1);
    assert(m.begin()->first == "alice");                      // iteration is in key order
    assert(m.count("dave") == 0);                             // count/find do NOT insert
    assert(m.find("bob") != m.end());
    // lower_bound on a map: first key >= "b".
    assert(m.lower_bound("b")->first == "bob");
    m.erase("bob");
    assert(m.size() == 2);

    // unordered_map: hash table, O(1) average, O(n) worst case.
    unordered_map<int, int> um;
    um.reserve(16);                                           // avoid rehashing when size is known
    for (int x : {4, 4, 1, 4}) um[x]++;
    assert(um[4] == 3 && um[1] == 1 && um.size() == 2);

    // Pair keys need a hash.
    unordered_map<pair<int, int>, int, PairHash> cell;
    cell[{1, 2}] = 7;
    cell[{2, 1}] = 8;
    // Braces inside assert need double parentheses, or the macro splits on the comma.
    assert((cell.size() == 2 && cell[{1, 2}] == 7 && cell[{2, 1}] == 8));
    // Alternative without a custom hash: encode as one 64-bit key.
    unordered_set<long long> seen;
    auto key = [](int r, int c) { return (long long)r * 1000003LL + c; };
    seen.insert(key(3, 4));
    assert(seen.count(key(3, 4)) == 1 && seen.count(key(4, 3)) == 0);
}

void setDemo() {
    set<int> s{5, 1, 3, 3};                                   // duplicates dropped, sorted
    assert(s.size() == 3 && *s.begin() == 1 && *s.rbegin() == 5);
    assert(*s.lower_bound(2) == 3);                           // first >= 2
    assert(*s.upper_bound(3) == 5);                           // first > 3
    assert(s.lower_bound(6) == s.end());
    // Use the member lower_bound: std::lower_bound on a set is O(n) (no random access).

    multiset<int> ms{2, 2, 2, 7};
    assert(ms.count(2) == 3);
    ms.erase(ms.find(2));                                     // remove ONE copy
    assert(ms.count(2) == 2);
    ms.erase(2);                                              // remove ALL copies
    assert(ms.count(2) == 0 && ms.size() == 1);

    // Safe erase while iterating: erase returns the next iterator.
    set<int> odd{1, 2, 3, 4, 5};
    for (auto it = odd.begin(); it != odd.end();) {
        if (*it % 2 == 0) it = odd.erase(it);
        else ++it;
    }
    assert((odd == set<int>{1, 3, 5}));
}

void priorityQueueDemo() {
    // Default: MAX-heap. push/pop O(log n), top O(1).
    priority_queue<int> maxHeap;
    for (int x : {3, 1, 4, 1, 5}) maxHeap.push(x);
    assert(maxHeap.top() == 5);

    // Min-heap.
    priority_queue<int, vector<int>, greater<int>> minHeap;
    for (int x : {3, 1, 4, 1, 5}) minHeap.push(x);
    assert(minHeap.top() == 1);

    // Min-heap of pairs (dist, node), the Dijkstra shape.
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({5, 0});
    pq.push({2, 1});
    pq.push({2, 0});
    assert((pq.top() == make_pair(2, 0)));

    // Custom comparator with a lambda. The comparator answers "does a go BELOW b?",
    // so "a.priority < b.priority" gives the highest priority on top.
    auto cmp = [](const Task& a, const Task& b) { return a.priority < b.priority; };
    priority_queue<Task, vector<Task>, decltype(cmp)> tasks(cmp);
    tasks.push({1, "low"});
    tasks.push({9, "urgent"});
    tasks.push({5, "mid"});
    assert(tasks.top().name == "urgent");
    tasks.pop();
    assert(tasks.top().name == "mid");

    // Building a heap from a vector is O(n), not O(n log n).
    vector<int> v{7, 2, 9, 4};
    priority_queue<int> fromVec(v.begin(), v.end());
    assert(fromVec.top() == 9 && fromVec.size() == 4);
}

void dequeStackQueueDemo() {
    deque<int> dq;                                            // O(1) at both ends, O(1) random access
    dq.push_back(2);
    dq.push_front(1);
    dq.push_back(3);
    assert(dq.front() == 1 && dq.back() == 3 && dq[1] == 2);
    dq.pop_front();
    dq.pop_back();
    assert(dq.size() == 1 && dq.front() == 2);

    stack<int> st;                                            // LIFO
    st.push(1);
    st.push(2);
    assert(st.top() == 2);
    st.pop();
    assert(st.top() == 1);

    queue<int> q;                                             // FIFO
    q.push(1);
    q.push(2);
    assert(q.front() == 1 && q.back() == 2);
    q.pop();
    assert(q.front() == 2);
    // top()/front()/pop() on an EMPTY stack/queue is undefined behaviour: always check empty().
}

void algorithmDemo() {
    // sort: O(n log n). Lambda comparator must be a strict weak ordering (use <, never <=).
    vector<pair<string, int>> people{{"ann", 30}, {"bob", 25}, {"cat", 30}};
    sort(people.begin(), people.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;  // age descending
        return a.first < b.first;                             // then name ascending
    });
    assert(people[0].first == "ann" && people[1].first == "cat" && people[2].first == "bob");

    // stable_sort keeps the original order of equal keys.
    vector<pair<int, char>> st{{1, 'a'}, {0, 'b'}, {1, 'c'}, {0, 'd'}};
    stable_sort(st.begin(), st.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    assert(st[0].second == 'b' && st[1].second == 'd' && st[2].second == 'a' && st[3].second == 'c');

    // lower_bound: first >= x. upper_bound: first > x. Both O(log n) on sorted random-access ranges.
    vector<int> a{1, 2, 2, 2, 5, 8};
    int lo = lower_bound(a.begin(), a.end(), 2) - a.begin();
    int hi = upper_bound(a.begin(), a.end(), 2) - a.begin();
    assert(lo == 1 && hi == 4 && hi - lo == 3);              // count of 2s
    assert(lower_bound(a.begin(), a.end(), 9) == a.end());
    assert(binary_search(a.begin(), a.end(), 5) && !binary_search(a.begin(), a.end(), 3));

    // accumulate: the init value sets the result type. 0 -> int (overflow!), 0LL -> long long.
    vector<int> big{2000000000, 2000000000};
    long long total = accumulate(big.begin(), big.end(), 0LL);
    assert(total == 4000000000LL);

    // iota fills 0,1,2,...; handy for index arrays and DSU parents.
    vector<int> idx(5);
    iota(idx.begin(), idx.end(), 0);
    assert((idx == vector<int>{0, 1, 2, 3, 4}));
    // Argsort: indices ordered by value.
    vector<int> vals{30, 10, 20};
    vector<int> order(3);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return vals[i] < vals[j]; });
    assert((order == vector<int>{1, 2, 0}));

    // next_permutation: start from the sorted range to enumerate all n! permutations.
    vector<int> perm{1, 2, 3};
    int permCount = 0;
    do { permCount++; } while (next_permutation(perm.begin(), perm.end()));
    assert(permCount == 6);
    assert((perm == vector<int>{1, 2, 3}));                  // wraps back to sorted when it returns false

    // nth_element: average O(n). Puts the k-th smallest at position k, smaller ones before it.
    vector<int> ne{9, 1, 8, 2, 7, 3};
    nth_element(ne.begin(), ne.begin() + 2, ne.end());
    assert(ne[2] == 3);
    for (int i = 0; i < 2; i++) assert(ne[i] <= 3);

    // unique only moves duplicates to the end of a SORTED range; erase actually removes them.
    vector<int> d{3, 1, 3, 2, 1};
    sort(d.begin(), d.end());
    d.erase(unique(d.begin(), d.end()), d.end());
    assert((d == vector<int>{1, 2, 3}));

    // min/max/minmax over ranges and initializer lists.
    assert(*max_element(a.begin(), a.end()) == 8 && *min_element(a.begin(), a.end()) == 1);
    assert(max({4, 9, 2}) == 9);
    assert(count(a.begin(), a.end(), 2) == 3);               // std::count, O(n)

    // Bits. __builtin_popcount for unsigned int, ...ll for 64-bit.
    assert(__builtin_popcount(13u) == 3);                    // 1101
    assert(__builtin_popcountll((1ULL << 40) | 1ULL) == 2);
    assert(__builtin_ctz(8u) == 3);                          // trailing zeros (undefined for 0)
    assert(__builtin_clz(1u) == 31);                         // leading zeros in 32 bits
    int mask = 0;
    mask |= 1 << 3;
    assert(((mask >> 3) & 1) == 1);
    assert((12 & -12) == 4);                                 // lowest set bit
}

void overflowDemo() {
    // int is 32-bit: max about 2.1e9. Promote BEFORE multiplying.
    int x = 100000;
    long long good = (long long)x * x;                       // 1e10, correct
    assert(good == 10000000000LL);
    // (long long)(x * x) would overflow first (undefined behaviour), so never write that.

    assert(INT_MAX == 2147483647);
    assert(LLONG_MAX > 9e18);

    // Safe midpoint: lo + (hi - lo) / 2 never exceeds hi.
    int lo = 2000000000, hi = 2100000000;
    int mid = lo + (hi - lo) / 2;
    assert(mid == 2050000000);

    // Modular arithmetic: reduce after every multiplication.
    const long long MOD = 1000000007LL;
    long long r = 1;
    for (int i = 0; i < 100; i++) r = r * 123456789 % MOD;
    assert(r >= 0 && r < MOD);
    // In C++ the % of a negative number is negative: fix with ((a % m) + m) % m.
    assert(-7 % 3 == -1 && ((-7 % 3) + 3) % 3 == 2);
}

int main() {
    vectorDemo();
    stringDemo();
    pairTupleDemo();
    mapDemo();
    setDemo();
    priorityQueueDemo();
    dequeStackQueueDemo();
    algorithmDemo();
    overflowDemo();
    cout << "stl-cheatsheet: OK\n";
}
