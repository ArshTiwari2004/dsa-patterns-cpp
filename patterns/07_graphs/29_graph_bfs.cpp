/*
  Pattern 29: Graph BFS
  (Multi-source BFS)

  Use it when : Fewest steps, where every move costs the same.
  Idea        : BFS expands level by level, so the first time you reach a node is the shortest way.
  Watch out   : Mark visited when you enqueue, not when you pop.

  Practice:
    994. Rotting Oranges (Medium)  https://leetcode.com/problems/rotting-oranges/
    542. 01 Matrix (Medium)  https://leetcode.com/problems/01-matrix/
    127. Word Ladder (Hard)  https://leetcode.com/problems/word-ladder/
*/

#include <bits/stdc++.h>
using namespace std;

// BFS gives the SHORTEST number of steps when every step costs the same.
// There are two common ways to write it. Both are correct, use whichever fits the question.

// WAY 1: level by level using queue size.
// Everything in the queue right now is at the same distance, so process them together.
int bfsLevels(int src, int dest, vector<vector<int>>& adj) {
    vector<bool> visited(adj.size(), false);
    queue<int> q;
    q.push(src);
    visited[src] = true;                      // mark when PUSHING, not when popping
    int steps = 0;
    while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; i++) {
            int node = q.front(); q.pop();
            if (node == dest) return steps;
            for (int next : adj[node]) {
                if (!visited[next]) { visited[next] = true; q.push(next); }
            }
        }
        steps++;                              // one full level is done
    }
    return -1;
}

// WAY 2: distance array. dist[x] = -1 means not visited, so no separate visited array.
// Use this when you need the distance of EVERY node, not just one.
vector<int> bfsDistances(int src, vector<vector<int>>& adj) {
    vector<int> dist(adj.size(), -1);
    queue<int> q;
    q.push(src);
    dist[src] = 0;
    while (!q.empty()) {
        int node = q.front(); q.pop();
        for (int next : adj[node]) {
            if (dist[next] == -1) {
                dist[next] = dist[node] + 1;
                q.push(next);
            }
        }
    }
    return dist;
}
// (a third style is to store {node, distance} pairs in the queue, it is the same idea as way 2)

// MULTI-SOURCE BFS on a grid: push ALL the starting cells first, then run normal BFS.
// Rotting Oranges: every level = one minute
int orangesRotting(vector<vector<int>> g) {
    int rows = g.size(), cols = g[0].size(), fresh = 0, minutes = 0;
    queue<pair<int, int>> q;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) {
            if (g[r][c] == 2) q.push({r, c});
            if (g[r][c] == 1) fresh++;
        }
    int dr[4] = {-1, 0, 1, 0}, dc[4] = {0, 1, 0, -1};
    while (!q.empty() && fresh > 0) {
        int size = q.size();
        for (int i = 0; i < size; i++) {
            int r = q.front().first, c = q.front().second; q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= rows || nc >= cols || g[nr][nc] != 1) continue;
                g[nr][nc] = 2;                // rot it = mark visited
                fresh--;
                q.push({nr, nc});
            }
        }
        minutes++;
    }
    return fresh == 0 ? minutes : -1;
}

int main() {
    vector<vector<int>> adj = {{1, 2}, {0, 3}, {0, 3}, {1, 2, 4}, {3}};
    cout << bfsLevels(0, 4, adj) << "\n";                     // 3
    for (int d : bfsDistances(0, adj)) cout << d << " ";      // 0 1 1 2 3
    cout << "\n" << orangesRotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}) << "\n"; // 4
}
