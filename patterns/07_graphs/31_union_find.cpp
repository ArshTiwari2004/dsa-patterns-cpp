/*
  Pattern 31: Union-Find
  (Disjoint Set Union , Path compression , Union by rank)

  Use it when : You keep merging groups and asking "same group?"
  Idea        : Every group has a representative. Union joins two, find compares them.
  Watch out   : No deletions, no shortest paths. Connectivity only.

  Practice:
    547. Number of Provinces (Medium)  https://leetcode.com/problems/number-of-provinces/
    684. Redundant Connection (Medium)  https://leetcode.com/problems/redundant-connection/
    721. Accounts Merge (Medium)  https://leetcode.com/problems/accounts-merge/
*/

#include <bits/stdc++.h>
using namespace std;

// DSU / Union-Find: keeps track of groups.
//   find(x)     -> who is the leader of x's group?
//   unite(a, b) -> join the two groups
// With path compression + union by size, both are almost O(1).
class DSU {
    vector<int> parent, sz;
public:
    int components;
    DSU(int n) {
        parent.resize(n); sz.assign(n, 1); components = n;
        for (int i = 0; i < n; i++) parent[i] = i;        // everyone is their own leader at the start
    }
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);   // path compression: point directly to the leader
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;             // already in the same group
        if (sz[a] < sz[b]) swap(a, b);        // attach the smaller group under the bigger one
        parent[b] = a;
        sz[a] += sz[b];
        components--;
        return true;
    }
    bool same(int a, int b) { return find(a) == find(b); }
};

// Number of Provinces: unite every connected pair, answer = number of groups left
int findCircleNum(vector<vector<int>>& isConnected) {
    int n = isConnected.size();
    DSU d(n);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (isConnected[i][j]) d.unite(i, j);
    return d.components;
}

// Redundant Connection: the first edge whose two ends are already connected makes the cycle
vector<int> findRedundantConnection(vector<vector<int>>& edges) {
    DSU d(edges.size() + 1);
    for (auto& e : edges)
        if (!d.unite(e[0], e[1])) return e;
    return {};
}

int main() {
    vector<vector<int>> m = {{1, 1, 0}, {1, 1, 0}, {0, 0, 1}};
    cout << findCircleNum(m) << "\n";                     // 2
    vector<vector<int>> e = {{1, 2}, {1, 3}, {2, 3}};
    vector<int> r = findRedundantConnection(e);
    cout << r[0] << " " << r[1] << "\n";                  // 2 3
}
