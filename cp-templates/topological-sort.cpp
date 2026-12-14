/*
 * Template : Topological sort (Kahn's BFS, lexicographically smallest variant, DFS variant) + cycle detection
 *
 * Usage    : vector<vector<int>> adj(n);  adj[u].push_back(v);   // u must come before v
 *            vector<int> order = topoKahn(adj);       // empty  <=> the graph has a cycle
 *            vector<int> order = topoLexSmallest(adj); // smallest order in lexicographic sense
 *            vector<int> order = topoDfs(adj);        // reverse post-order, empty if a cycle exists
 * When     : Course Schedule (LeetCode 207/210), build/dependency order, DP on a DAG
 *            (longest path, number of paths), Alien Dictionary (LeetCode 269).
 * Complexity: O(n + m) (O((n + m) log n) for the lexicographic variant).
 * Pitfalls : Order size < n means a cycle. Duplicate edges are fine (indegree counts them twice).
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> topoKahn(const vector<vector<int>>& adj) {
    int n = (int)adj.size();
    vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) indeg[v]++;
    queue<int> q;
    for (int u = 0; u < n; u++)
        if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }
    if ((int)order.size() < n) return {};
    return order;
}

vector<int> topoLexSmallest(const vector<vector<int>>& adj) {
    int n = (int)adj.size();
    vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) indeg[v]++;
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int u = 0; u < n; u++)
        if (indeg[u] == 0) pq.push(u);
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) pq.push(v);
    }
    if ((int)order.size() < n) return {};
    return order;
}

// DFS with colours: 0 = unvisited, 1 = on the recursion stack, 2 = done. A 1 -> 1 edge is a back edge (cycle).
bool topoDfsVisit(int u, const vector<vector<int>>& adj, vector<int>& color, vector<int>& post) {
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 1) return false;
        if (color[v] == 0 && !topoDfsVisit(v, adj, color, post)) return false;
    }
    color[u] = 2;
    post.push_back(u);
    return true;
}
vector<int> topoDfs(const vector<vector<int>>& adj) {
    int n = (int)adj.size();
    vector<int> color(n, 0), post;
    for (int u = 0; u < n; u++)
        if (color[u] == 0 && !topoDfsVisit(u, adj, color, post)) return {};
    reverse(post.begin(), post.end());
    return post;
}

bool isValidOrder(const vector<vector<int>>& adj, const vector<int>& order) {
    int n = (int)adj.size();
    if ((int)order.size() != n) return false;
    vector<int> pos(n, -1);
    for (int i = 0; i < n; i++) {
        if (order[i] < 0 || order[i] >= n || pos[order[i]] != -1) return false;
        pos[order[i]] = i;
    }
    for (int u = 0; u < n; u++)
        for (int v : adj[u])
            if (pos[u] >= pos[v]) return false;
    return true;
}

int main() {
    // Hand test
    {
        vector<vector<int>> adj(6);
        adj[5] = {2, 0};
        adj[4] = {0, 1};
        adj[2] = {3};
        adj[3] = {1};
        assert(isValidOrder(adj, topoKahn(adj)));
        assert(isValidOrder(adj, topoDfs(adj)));
        assert((topoLexSmallest(adj) == vector<int>{4, 5, 0, 2, 3, 1}));
    }
    // Cycle
    {
        vector<vector<int>> adj(3);
        adj[0] = {1};
        adj[1] = {2};
        adj[2] = {0};
        assert(topoKahn(adj).empty() && topoDfs(adj).empty() && topoLexSmallest(adj).empty());
    }
    // Random DAGs (edges follow a hidden permutation) and the same graphs plus one backward edge
    mt19937 rng(8080);
    for (int iter = 0; iter < 300; iter++) {
        int n = rng() % 10 + 2, m = rng() % 25;
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        vector<vector<int>> adj(n);
        for (int e = 0; e < m; e++) {
            int i = rng() % n, j = rng() % n;
            if (i == j) continue;
            if (i > j) swap(i, j);
            adj[perm[i]].push_back(perm[j]);
        }
        assert(isValidOrder(adj, topoKahn(adj)));
        assert(isValidOrder(adj, topoDfs(adj)));
        vector<int> lex = topoLexSmallest(adj);
        assert(isValidOrder(adj, lex));
        if (n <= 7) {  // brute force: lexicographically smallest valid permutation
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            do {
                if (isValidOrder(adj, p)) break;
            } while (next_permutation(p.begin(), p.end()));
            assert(lex == p);
        }
        // add a path back from the last vertex of the hidden order to the first -> cycle
        adj[perm[n - 1]].push_back(perm[0]);
        adj[perm[0]].push_back(perm[n - 1]);
        assert(topoKahn(adj).empty() && topoDfs(adj).empty());
    }
    cout << "topological-sort: OK\n";
    return 0;
}
