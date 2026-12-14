/*
 * Problem : Reconstruct Itinerary (LeetCode 332)
 * Link    : https://leetcode.com/problems/reconstruct-itinerary/
 * Pattern : Advanced graphs (Eulerian path, Hierholzer's algorithm)
 * Level   : Hard
 *
 * Task    : Use every given flight ticket exactly once, starting from "JFK"; if several
 *           itineraries work, return the lexicographically smallest one.
 * Idea    : Using every edge exactly once is an Eulerian path. Hierholzer: walk greedily along
 *           unused edges (smallest destination first); when stuck at an airport with no unused
 *           tickets, that airport must be the END of the remaining route, so append it to the
 *           answer and back up. Reversing the appended order gives the itinerary. A dead-end
 *           branch taken too early is not a problem: it simply gets emitted later in the reversed
 *           order, i.e. placed after the detour that returns, which is exactly where it belongs.
 *           Plain greedy "always take the smallest next airport" fails on such dead ends, and
 *           full backtracking is exponential in the worst case.
 * Time    : O(E log E) for sorting      Space : O(E)
 * Pitfalls: Duplicate tickets are separate edges (use a multiset or sorted vector, not a set).
 *           Pop the smallest destination: sort descending and pop_back for O(1).
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        unordered_map<string, vector<string>> adj;
        for (auto& t : tickets) adj[t[0]].push_back(t[1]);
        for (auto& [from, dests] : adj) sort(dests.rbegin(), dests.rend());  // smallest at the back

        vector<string> route, st{"JFK"};
        while (!st.empty()) {
            vector<string>& out = adj[st.back()];
            if (!out.empty()) {
                string nxt = out.back();
                out.pop_back();  // use this ticket
                st.push_back(nxt);
            } else {
                route.push_back(st.back());  // stuck: this airport ends the remaining route
                st.pop_back();
            }
        }
        reverse(route.begin(), route.end());
        return route;
    }
};

int main() {
    Solution s;
    using VS = vector<string>;
    using VVS = vector<vector<string>>;
    {
        VVS t{{"MUC", "LHR"}, {"JFK", "MUC"}, {"SFO", "SJC"}, {"LHR", "SFO"}};
        assert((s.findItinerary(t) == VS{"JFK", "MUC", "LHR", "SFO", "SJC"}));
    }
    {
        VVS t{{"JFK", "SFO"}, {"JFK", "ATL"}, {"SFO", "ATL"}, {"ATL", "JFK"}, {"ATL", "SFO"}};
        assert((s.findItinerary(t) == VS{"JFK", "ATL", "JFK", "SFO", "ATL", "SFO"}));
    }
    {
        // Greedy would fly JFK->KUL first and get stuck; KUL must come last.
        VVS t{{"JFK", "KUL"}, {"JFK", "NRT"}, {"NRT", "JFK"}};
        assert((s.findItinerary(t) == VS{"JFK", "NRT", "JFK", "KUL"}));
    }
    {
        VVS t{{"JFK", "AAA"}};  // edge: a single ticket
        assert((s.findItinerary(t) == VS{"JFK", "AAA"}));
    }
    {
        VVS t{{"JFK", "AAA"}, {"AAA", "JFK"}, {"JFK", "AAA"}};  // duplicate tickets
        assert((s.findItinerary(t) == VS{"JFK", "AAA", "JFK", "AAA"}));
    }
    cout << "0332-reconstruct-itinerary: OK\n";
}
