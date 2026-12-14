/*
 * File  : 05-vectors-and-sorting.cpp
 * Read  : ../02-cpp-basics.md, sections 8 and 10
 * Shows : vector, sort (up, down, custom), pairs, structs, unique,
 *         binary_search / lower_bound, 2D vectors, and a few classic problems.
 */
#include <bits/stdc++.h>
using namespace std;

struct Student {
    string name;
    int score;
};

// Custom order: higher score first; if equal, name in A-Z order.
bool betterStudent(const Student& a, const Student& b) {
    if (a.score != b.score) return a.score > b.score;
    return a.name < b.name;
}

void doubleAll(vector<int>& v) {       // & so the caller's vector changes
    for (int& x : v) x *= 2;           // & here too, or you only change a copy
}

// Codeforces 160A Twins: fewest (largest) coins so that mine > what is left.
int twins(vector<int> coins) {         // by value: we may sort our own copy
    sort(coins.rbegin(), coins.rend());
    int total = accumulate(coins.begin(), coins.end(), 0);
    int mine = 0, taken = 0;
    for (int c : coins) {
        mine += c;
        taken++;
        if (mine > total - mine) break;
    }
    return taken;
}

// Codeforces 266A Stones on the Table: remove stones so neighbours differ.
int stones(const string& s) {
    int removed = 0;
    for (int i = 1; i < (int)s.size(); i++)
        if (s[i] == s[i - 1]) removed++;
    return removed;
}

// Codeforces 231A Team: count problems that at least 2 friends are sure about.
int team(const vector<vector<int>>& sure) {
    int count = 0;
    for (const auto& row : sure)
        if (row[0] + row[1] + row[2] >= 2) count++;
    return count;
}

int main() {
    // ---------------- vector basics ----------------
    vector<int> v;
    v.push_back(5);
    v.push_back(3);
    v.push_back(8);
    assert(v.size() == 3 && v[1] == 3 && v.back() == 8);
    v.pop_back();
    assert(v.size() == 2);

    vector<int> w(5, 0);                   // five zeros
    assert(w.size() == 5 && w[4] == 0);

    vector<int> u = {4, 2, 9, 1};
    doubleAll(u);
    assert((u == vector<int>{8, 4, 18, 2}));

    // .at() checks the index; [] does not (a wrong [] index is silent memory damage).
    bool caught = false;
    try {
        (void)u.at(10);
    } catch (const out_of_range&) {
        caught = true;
    }
    assert(caught);

    // ---------------- sorting ----------------
    vector<int> a = {4, 2, 9, 1};
    sort(a.begin(), a.end());                      // small to big
    assert((a == vector<int>{1, 2, 4, 9}));
    sort(a.begin(), a.end(), greater<int>());      // big to small
    assert((a == vector<int>{9, 4, 2, 1}));
    sort(a.rbegin(), a.rend());                    // also big to small
    assert((a == vector<int>{9, 4, 2, 1}));

    assert(accumulate(a.begin(), a.end(), 0LL) == 16);   // 0LL: sum in long long
    assert(*max_element(a.begin(), a.end()) == 9);
    assert(*min_element(a.begin(), a.end()) == 1);
    assert(count(a.begin(), a.end(), 2) == 1);
    reverse(a.begin(), a.end());
    assert((a == vector<int>{1, 2, 4, 9}));

    // Remove duplicates: sort first, then unique + erase.
    vector<int> d = {3, 1, 3, 2, 1, 3};
    sort(d.begin(), d.end());                      // 1 1 2 3 3 3
    d.erase(unique(d.begin(), d.end()), d.end());
    assert((d == vector<int>{1, 2, 3}));

    // ---------------- searching a SORTED vector ----------------
    vector<int> s = {1, 3, 5, 7, 9};
    assert(binary_search(s.begin(), s.end(), 7));
    assert(!binary_search(s.begin(), s.end(), 4));
    assert(lower_bound(s.begin(), s.end(), 5) - s.begin() == 2);  // first >= 5
    assert(lower_bound(s.begin(), s.end(), 6) - s.begin() == 3);  // first >= 6 is 7
    assert(upper_bound(s.begin(), s.end(), 5) - s.begin() == 3);  // first > 5

    // ---------------- pairs ----------------
    vector<pair<int, int>> p = {{2, 5}, {1, 9}, {2, 1}};
    sort(p.begin(), p.end());          // by first, then by second
    assert((p == vector<pair<int, int>>{{1, 9}, {2, 1}, {2, 5}}));
    assert(p[0].first == 1 && p[0].second == 9);

    // ---------------- structs + custom sort ----------------
    vector<Student> cls = {{"Rafi", 90}, {"Anika", 95}, {"Bob", 90}, {"Tania", 70}};
    sort(cls.begin(), cls.end(), betterStudent);
    assert(cls[0].name == "Anika");
    assert(cls[1].name == "Bob");      // Bob and Rafi tie on 90 -> A-Z order
    assert(cls[2].name == "Rafi");
    assert(cls[3].name == "Tania");

    // ---------------- 2D vectors ----------------
    vector<vector<int>> grid(3, vector<int>(4, 0));    // 3 rows, 4 columns
    grid[2][3] = 7;
    assert(grid.size() == 3 && grid[0].size() == 4 && grid[2][3] == 7);

    // ---------------- classic problems ----------------
    assert(team({{1, 1, 0}, {1, 1, 1}, {1, 0, 0}}) == 2);
    assert(team({{1, 0, 0}, {0, 1, 1}}) == 1);

    assert(stones("RRG") == 1);
    assert(stones("RRRRR") == 4);
    assert(stones("BRBG") == 0);

    assert(twins({3, 3}) == 2);
    assert(twins({2, 1, 2}) == 2);

    cout << "05-vectors-and-sorting: OK\n";
    return 0;
}
