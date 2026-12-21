/*
  Pattern 34: Minimum Spanning Tree
  (Kruskal (sort + DSU) , Prim (heap))

  Use it when : Connect everything at minimum total cost.
  Idea        : Kruskal: sort edges, add one if it joins two components. Prim: grow from a node with a heap.
  Watch out   : An MST is not a shortest-path tree.

  Practice:
    1584. Min Cost to Connect All Points (Medium)  https://leetcode.com/problems/min-cost-to-connect-all-points/
    1579. Remove Max Number of Edges to Keep Graph Fully Traversable (Hard)  https://leetcode.com/problems/remove-max-number-of-edges-to-keep-graph-fully-traversable/
    1489. Find Critical and Pseudo-Critical Edges in Minimum Spanning Tree (Hard)  https://leetcode.com/problems/find-critical-and-pseudo-critical-edges-in-minimum-spanning-tree/
*/

#include <bits/stdc++.h>
using namespace std;

// Minimum Spanning Tree: connect ALL the nodes with the smallest total edge weight.
// It is not the same as shortest path. Two standard ways:

// WAY 1: Kruskal = sort the edges + DSU.
// Take the cheapest edge. If its two ends are already connected, skip it (it would make a cycle).
vector<int> parent;
int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }

int kruskal(int n, vector<vector<int>> edges) {           // edges[i] = {u, v, w}
    sort(edges.begin(), edges.end(), [](auto& a, auto& b) { return a[2] < b[2]; });
    parent.resize(n);
    for (int i = 0; i < n; i++) parent[i] = i;
    int total = 0, used = 0;
    for (auto& e : edges) {
        int a = find(e[0]), b = find(e[1]);
        if (a == b) continue;
        parent[a] = b;
        total += e[2];
        used++;
        if (used == n - 1) break;             // a tree with n nodes has n - 1 edges
    }
    return used == n - 1 ? total : -1;        // -1 if the graph is not connected
}

// WAY 2: Prim = start from any node and always add the cheapest edge going out of the tree.
// Looks like Dijkstra, but the heap stores the EDGE weight, not the distance from the source.
int prim(int n, vector<vector<pair<int, int>>>& adj) {    // adj[u] = {v, w}
    vector<bool> inTree(n, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 0});                          // {weight, node}
    int total = 0, count = 0;
    while (!pq.empty() && count < n) {
        int w = pq.top().first, u = pq.top().second;
        pq.pop();
        if (inTree[u]) continue;
        inTree[u] = true;
        total += w;
        count++;
        for (auto& e : adj[u])
            if (!inTree[e.first]) pq.push({e.second, e.first});
    }
    return count == n ? total : -1;
}
// Kruskal is easier when you are given a list of edges. Prim is nicer for dense graphs
// (like Min Cost to Connect All Points, where every pair of points is an edge).

int main() {
    vector<vector<int>> edges = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}};
    cout << kruskal(4, edges) << "\n";                    // 8
    vector<vector<pair<int, int>>> adj(4);
    for (auto& e : edges) { adj[e[0]].push_back({e[1], e[2]}); adj[e[1]].push_back({e[0], e[2]}); }
    cout << prim(4, adj) << "\n";                         // 8
}
