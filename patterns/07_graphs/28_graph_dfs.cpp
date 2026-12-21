/*
  Pattern 28: Graph DFS
  (Flood fill , Connected components , Bipartite colouring)

  Use it when : Connected regions, reachability, or "can these be split into two groups?"
  Idea        : Model cells or entities as nodes. Visit each one once and mark it.
  Watch out   : No visited set means an infinite loop.

  Practice:
    200. Number of Islands (Medium)  https://leetcode.com/problems/number-of-islands/
    133. Clone Graph (Medium)  https://leetcode.com/problems/clone-graph/
    785. Is Graph Bipartite? (Medium)  https://leetcode.com/problems/is-graph-bipartite/
*/

#include <bits/stdc++.h>
using namespace std;

// Graph as adjacency list: adj[u] = all neighbours of u
//   vector<vector<int>> adj(n);
//   adj[u].push_back(v);  adj[v].push_back(u);   // second line only if undirected

// 1) DFS on a graph (recursive). visited array is a must, otherwise it loops forever.
void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited) {
    visited[node] = true;
    for (int next : adj[node])
        if (!visited[next]) dfs(next, adj, visited);
}

// count connected components: start a DFS from every unvisited node
int countComponents(int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    int count = 0;
    for (int i = 0; i < n; i++)
        if (!visited[i]) { dfs(i, adj, visited); count++; }
    return count;
}

// 2) DFS on a grid (flood fill). Number of Islands.
// a cell is a node, its 4 neighbours are the edges
void sink(vector<vector<char>>& g, int r, int c) {
    if (r < 0 || c < 0 || r >= (int)g.size() || c >= (int)g[0].size() || g[r][c] != '1') return;
    g[r][c] = '0';                            // mark visited by changing the cell
    sink(g, r + 1, c); sink(g, r - 1, c); sink(g, r, c + 1); sink(g, r, c - 1);
}
int numIslands(vector<vector<char>> g) {
    int count = 0;
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++)
            if (g[r][c] == '1') { sink(g, r, c); count++; }
    return count;
}

// 3) Bipartite check: colour with 2 colours, neighbours must get different colours
bool colourDfs(int node, int c, vector<vector<int>>& adj, vector<int>& colour) {
    colour[node] = c;
    for (int next : adj[node]) {
        if (colour[next] == c) return false;                      // same colour on both sides
        if (colour[next] == -1 && !colourDfs(next, 1 - c, adj, colour)) return false;
    }
    return true;
}
bool isBipartite(vector<vector<int>>& adj) {
    vector<int> colour(adj.size(), -1);       // -1 = not coloured yet
    for (int i = 0; i < (int)adj.size(); i++)
        if (colour[i] == -1 && !colourDfs(i, 0, adj, colour)) return false;
    return true;
}

int main() {
    vector<vector<int>> adj = {{1}, {0, 2}, {1}, {4}, {3}};
    cout << countComponents(5, adj) << "\n";      // 2
    cout << numIslands({{'1', '1', '0'}, {'0', '0', '0'}, {'0', '0', '1'}}) << "\n"; // 2
    vector<vector<int>> sq = {{1, 3}, {0, 2}, {1, 3}, {0, 2}};
    cout << isBipartite(sq) << "\n";              // 1
}
