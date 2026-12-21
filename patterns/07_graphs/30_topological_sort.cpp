/*
  Pattern 30: Topological Sort
  (Kahn's algorithm (BFS) , DFS post-order)

  Use it when : Prerequisites, dependencies, build order.
  Idea        : Keep taking nodes with indegree 0. If some are left over, there is a cycle.
  Watch out   : Edge direction. Draw prerequisite → course.

  Practice:
    207. Course Schedule (Medium)  https://leetcode.com/problems/course-schedule/
    210. Course Schedule II (Medium)  https://leetcode.com/problems/course-schedule-ii/
    802. Find Eventual Safe States (Medium)  https://leetcode.com/problems/find-eventual-safe-states/
*/

#include <bits/stdc++.h>
using namespace std;

// Topological sort = an order where every node comes after the things it depends on.
// Only possible if the directed graph has NO cycle.
// Edge u -> v means "u must come before v". Be careful about the direction when building the graph.

// WAY 1: Kahn's algorithm (BFS with indegree)
// indegree = how many things are still pending before this node
vector<int> topoKahn(int n, vector<vector<int>>& adj) {
    vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) indegree[v]++;
    queue<int> q;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0) q.push(i);      // nothing pending, can go first
    vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            indegree[v]--;
            if (indegree[v] == 0) q.push(v);
        }
    }
    if ((int)order.size() != n) return {};    // some nodes never got free -> there is a cycle
    return order;
}

// WAY 2: DFS with 3 states. Also the standard way to detect a cycle in a directed graph.
// 0 = not visited, 1 = in the current path, 2 = fully done
bool topoDfs(int u, vector<vector<int>>& adj, vector<int>& state, vector<int>& order) {
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 1) return false;      // came back to a node in the current path = cycle
        if (state[v] == 0 && !topoDfs(v, adj, state, order)) return false;
    }
    state[u] = 2;
    order.push_back(u);                       // add after all children are done
    return true;
}
vector<int> topoSortDfs(int n, vector<vector<int>>& adj) {
    vector<int> state(n, 0), order;
    for (int i = 0; i < n; i++)
        if (state[i] == 0 && !topoDfs(i, adj, state, order)) return {};
    reverse(order.begin(), order.end());      // reverse at the end
    return order;
}

int main() {
    // Course Schedule: to take course 1 you need 0, to take 3 you need 1 and 2
    vector<vector<int>> adj = {{1, 2}, {3}, {3}, {}};
    for (int x : topoKahn(4, adj)) cout << x << " ";      // 0 1 2 3
    cout << "\n";
    for (int x : topoSortDfs(4, adj)) cout << x << " ";   // 0 2 1 3
    cout << "\n";
    vector<vector<int>> cyc = {{1}, {0}};
    cout << topoKahn(2, cyc).size() << "\n";              // 0 (cycle)
}
