/*
  Pattern 33: Shortest Path: Beyond Dijkstra
  (Bellman-Ford , Floyd-Warshall , 0-1 BFS)

  Use it when : Negative edges, at most K stops, all pairs, or weights that are only 0 and 1.
  Idea        : Bellman-Ford relaxes every edge V-1 times. Floyd-Warshall tries every middle node. 0-1 BFS uses a deque.
  Watch out   : Floyd-Warshall is O(V^3): only for a few hundred nodes.

  Practice:
    787. Cheapest Flights Within K Stops (Medium)  https://leetcode.com/problems/cheapest-flights-within-k-stops/
    1334. Find the City With the Smallest Number of Neighbors at a Threshold Distance (Medium)  https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/
    1368. Minimum Cost to Make at Least One Valid Path in a Grid (Hard)  https://leetcode.com/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/
*/

#include <bits/stdc++.h>
using namespace std;

// Which shortest path algorithm?
//   all weights equal            -> BFS
//   weights are only 0 or 1      -> 0-1 BFS
//   no negative weights          -> Dijkstra
//   negative weights / "at most K edges" -> Bellman-Ford
//   need every pair, n <= ~400   -> Floyd-Warshall
const int INF = 1e9;

// 1) Bellman-Ford: relax every edge (n - 1) times.  O(V * E)
// edges[i] = {u, v, w}
vector<int> bellmanFord(int n, vector<vector<int>>& edges, int src) {
    vector<int> dist(n, INF);
    dist[src] = 0;
    for (int round = 0; round < n - 1; round++) {
        for (auto& e : edges)
            if (dist[e[0]] != INF && dist[e[0]] + e[2] < dist[e[1]])
                dist[e[1]] = dist[e[0]] + e[2];
    }
    // if one more round still improves something, there is a negative cycle
    return dist;
}

// Cheapest Flights Within K Stops: K stops = at most K + 1 edges = K + 1 rounds.
// Use a COPY of dist in every round, otherwise one round can use more than one edge.
int cheapestFlight(int n, vector<vector<int>>& flights, int src, int dst, int k) {
    vector<int> dist(n, INF);
    dist[src] = 0;
    for (int round = 0; round <= k; round++) {
        vector<int> temp = dist;
        for (auto& f : flights)
            if (dist[f[0]] != INF) temp[f[1]] = min(temp[f[1]], dist[f[0]] + f[2]);
        dist = temp;
    }
    return dist[dst] == INF ? -1 : dist[dst];
}

// 2) Floyd-Warshall: shortest path between EVERY pair.  O(n^3)
// d[i][j] starts as the edge weight (INF if no edge, 0 if i == j)
// the middle node k MUST be the outer loop
void floydWarshall(vector<vector<int>>& d) {
    int n = d.size();
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (d[i][k] != INF && d[k][j] != INF)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
}

// 3) 0-1 BFS: weights are only 0 or 1. Use a deque instead of a heap.  O(V + E)
// weight 0 -> push to the FRONT, weight 1 -> push to the BACK
vector<int> zeroOneBfs(int src, vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(adj.size(), INF);
    deque<int> dq;
    dist[src] = 0;
    dq.push_back(src);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto& e : adj[u]) {
            int v = e.first, w = e.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    return dist;
}

int main() {
    vector<vector<int>> fl = {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}};
    cout << cheapestFlight(3, fl, 0, 2, 1) << " " << cheapestFlight(3, fl, 0, 2, 0) << "\n"; // 200 500
    cout << bellmanFord(3, fl, 0)[2] << "\n";             // 200
    vector<vector<int>> d = {{0, 3, INF}, {3, 0, 1}, {INF, 1, 0}};
    floydWarshall(d);
    cout << d[0][2] << "\n";                              // 4
    vector<vector<pair<int, int>>> adj = {{{1, 1}, {2, 0}}, {}, {{1, 0}}};
    cout << zeroOneBfs(0, adj)[1] << "\n";                // 0
}
