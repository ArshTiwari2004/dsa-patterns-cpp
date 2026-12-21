/*
  Pattern 32: Shortest Path: Dijkstra
  (Dijkstra with a min-heap)

  Use it when : Weighted graph, non-negative weights, cheapest path from one source.
  Idea        : Min-heap of (distance, node). Always expand the closest unsettled node.
  Watch out   : Breaks on negative edges. Skip stale heap entries.

  Practice:
    743. Network Delay Time (Medium)  https://leetcode.com/problems/network-delay-time/
    1631. Path With Minimum Effort (Medium)  https://leetcode.com/problems/path-with-minimum-effort/
    1514. Path with Maximum Probability (Medium)  https://leetcode.com/problems/path-with-maximum-probability/
*/

#include <bits/stdc++.h>
using namespace std;

// Dijkstra: shortest path from one source in a WEIGHTED graph.
// Works only when there are NO negative weights.
// adj[u] = list of {v, weight}
// Time: O((V + E) log V)
vector<long long> dijkstra(int src, vector<vector<pair<int, int>>>& adj) {
    int n = adj.size();
    vector<long long> dist(n, LLONG_MAX);
    // min heap of {distance, node}. distance goes first so the heap sorts by it.
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;            // old entry, we already found a better distance for u
        for (auto& edge : adj[u]) {
            int v = edge.first, w = edge.second;
            if (dist[u] + w < dist[v]) {      // found a shorter way to v
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;                              // LLONG_MAX means not reachable
}

// Dijkstra on a grid works the same way: the node is {row, col} and the heap holds {cost, row, col}.
// Some questions change what "cost" means (Path With Minimum Effort uses the max edge on the path
// instead of the sum), but the structure of the code stays the same.

// Network Delay Time: time for the signal to reach everyone = the biggest shortest distance
int networkDelayTime(vector<vector<int>>& times, int n, int k) {
    vector<vector<pair<int, int>>> adj(n + 1);
    for (auto& t : times) adj[t[0]].push_back({t[1], t[2]});
    vector<long long> dist = dijkstra(k, adj);
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        if (dist[i] == LLONG_MAX) return -1;
        ans = max(ans, dist[i]);
    }
    return ans;
}

int main() {
    vector<vector<int>> times = {{2, 1, 1}, {2, 3, 1}, {3, 4, 1}};
    cout << networkDelayTime(times, 4, 2) << "\n";        // 2
}
