/*
 * Problem : Clone Graph (LeetCode 133)
 * Link    : https://leetcode.com/problems/clone-graph/
 * Pattern : Graphs (BFS/DFS with old -> new map)
 * Level   : Medium
 *
 * Task    : Given one node of a connected undirected graph, return a deep copy of the whole graph.
 * Idea    : Traverse the original graph and keep a hash map original -> copy. The map plays two
 *           roles: it is the visited set (so cycles do not loop forever) and it guarantees that
 *           every original node gets exactly ONE copy, so when two originals share a neighbour,
 *           their copies share the same copied neighbour. BFS: create the copy when a node is
 *           first discovered, and when processing a node append the copies of its neighbours to
 *           its copy's neighbour list.
 * Time    : O(V + E)      Space : O(V)
 * Pitfalls: Null input. Do not create two copies of the same node. Copy edges in both
 *           directions only by processing each node's own list (not by adding reverse edges).
 */
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() : val(0) {}
    Node(int v) : val(v) {}
    Node(int v, vector<Node*> nb) : val(v), neighbors(nb) {}
};

class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> copyOf;
        copyOf[node] = new Node(node->val);
        queue<Node*> q;
        q.push(node);
        while (!q.empty()) {
            Node* cur = q.front();
            q.pop();
            for (Node* nb : cur->neighbors) {
                if (!copyOf.count(nb)) {
                    copyOf[nb] = new Node(nb->val);
                    q.push(nb);
                }
                copyOf[cur]->neighbors.push_back(copyOf[nb]);
            }
        }
        return copyOf[node];
    }
};

// Build from a 1-indexed adjacency list (LeetCode's format); returns node 1.
Node* buildGraph(const vector<vector<int>>& adj, vector<Node*>& all) {
    all.clear();
    for (int i = 0; i < (int)adj.size(); ++i) all.push_back(new Node(i + 1));
    for (int i = 0; i < (int)adj.size(); ++i)
        for (int j : adj[i]) all[i]->neighbors.push_back(all[j - 1]);
    return all.empty() ? nullptr : all[0];
}

// Collect the graph reachable from start back into adjacency-list form, plus its node pointers.
vector<vector<int>> toAdj(Node* start, set<Node*>& seen) {
    seen.clear();
    if (!start) return {};
    map<int, vector<int>> byVal;
    queue<Node*> q;
    q.push(start);
    seen.insert(start);
    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();
        for (Node* nb : cur->neighbors) {
            byVal[cur->val].push_back(nb->val);
            if (seen.insert(nb).second) q.push(nb);
        }
        byVal[cur->val];  // make sure isolated nodes appear
    }
    vector<vector<int>> out;
    for (auto& [v, nbs] : byVal) out.push_back(nbs);
    return out;
}

int main() {
    Solution s;
    vector<vector<vector<int>>> graphs = {
        {{2, 4}, {1, 3}, {2, 4}, {1, 3}},  // square
        {{}},                              // edge: one node, no edges
        {{2}, {1}},
        {{2, 3}, {1, 3}, {1, 2}},          // triangle
    };
    for (auto& adj : graphs) {
        vector<Node*> all;
        Node* g = buildGraph(adj, all);
        Node* c = s.cloneGraph(g);
        set<Node*> origSeen, copySeen;
        auto origAdj = toAdj(g, origSeen);
        auto copyAdj = toAdj(c, copySeen);
        assert((copyAdj == adj));
        assert((origAdj == adj));  // original untouched
        for (Node* p : copySeen) assert(!origSeen.count(p));  // truly new nodes
    }
    assert(s.cloneGraph(nullptr) == nullptr);  // edge: empty graph
    cout << "0133-clone-graph: OK\n";
}
