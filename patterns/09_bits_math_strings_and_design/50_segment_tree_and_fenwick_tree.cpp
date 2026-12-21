/*
  Pattern 50: Segment Tree & Fenwick Tree
  (Binary Indexed Tree , Segment tree , Coordinate compression)

  Use it when : Range queries mixed with updates.
  Idea        : Store partial aggregates so that query and update are both O(log n).
  Watch out   : Overkill without updates. A prefix sum is enough then.

  Practice:
    307. Range Sum Query - Mutable (Medium)  https://leetcode.com/problems/range-sum-query-mutable/
    315. Count of Smaller Numbers After Self (Hard)  https://leetcode.com/problems/count-of-smaller-numbers-after-self/
    493. Reverse Pairs (Hard)  https://leetcode.com/problems/reverse-pairs/
*/

#include <bits/stdc++.h>
using namespace std;

// Use these when there are range queries AND updates mixed together.
// (If there are no updates, a prefix sum is enough.)
// Both give O(log n) for a query and for an update.

// 1) Fenwick Tree (Binary Indexed Tree): short code, best for prefix sums.
// It is 1-indexed inside.  i & (-i) = the lowest set bit of i
class Fenwick {
    vector<long long> bit;
    int n;
public:
    Fenwick(int size) { n = size; bit.assign(n + 1, 0); }
    void add(int i, long long delta) {        // a[i] += delta   (i is 0-indexed)
        for (i++; i <= n; i += i & (-i)) bit[i] += delta;
    }
    long long prefix(int i) {                 // sum of a[0..i]
        long long s = 0;
        for (i++; i > 0; i -= i & (-i)) s += bit[i];
        return s;
    }
    long long rangeSum(int l, int r) { return prefix(r) - (l > 0 ? prefix(l - 1) : 0); }
};

// 2) Segment Tree: more code, but it works for sum, min, max, gcd and so on.
// Node `node` covers the range [l, r]. Its children are 2*node and 2*node + 1.
class SegmentTree {
    vector<long long> tree;
    int n;
    void build(vector<int>& a, int node, int l, int r) {
        if (l == r) { tree[node] = a[l]; return; }
        int mid = (l + r) / 2;
        build(a, 2 * node, l, mid);
        build(a, 2 * node + 1, mid + 1, r);
        tree[node] = tree[2 * node] + tree[2 * node + 1];      // for min / max change only these lines
    }
    void update(int node, int l, int r, int idx, int val) {
        if (l == r) { tree[node] = val; return; }
        int mid = (l + r) / 2;
        if (idx <= mid) update(2 * node, l, mid, idx, val);
        else update(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }
    long long query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;                        // no overlap (for min return a very big number)
        if (ql <= l && r <= qr) return tree[node];             // fully inside the query
        int mid = (l + r) / 2;
        return query(2 * node, l, mid, ql, qr) + query(2 * node + 1, mid + 1, r, ql, qr);
    }
public:
    SegmentTree(vector<int>& a) { n = a.size(); tree.assign(4 * n, 0); build(a, 1, 0, n - 1); }
    void update(int idx, int val) { update(1, 0, n - 1, idx, val); }          // a[idx] = val
    long long query(int l, int r) { return query(1, 0, n - 1, l, r); }        // sum of a[l..r]
};

// Count of Smaller Numbers After Self: go from right to left, and ask the Fenwick tree
// "how many values smaller than me have I seen?". Values are first replaced by their rank
// (coordinate compression) because they can be big or negative.
vector<int> countSmaller(vector<int>& a) {
    vector<int> sorted = a;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    Fenwick f(sorted.size());
    vector<int> res(a.size());
    for (int i = a.size() - 1; i >= 0; i--) {
        int rank = lower_bound(sorted.begin(), sorted.end(), a[i]) - sorted.begin();
        res[i] = rank > 0 ? f.prefix(rank - 1) : 0;
        f.add(rank, 1);
    }
    return res;
}

int main() {
    vector<int> a = {1, 3, 5};
    SegmentTree st(a);
    cout << st.query(0, 2) << " ";            // 9
    st.update(1, 2);
    cout << st.query(0, 2) << "\n";           // 8
    Fenwick f(3);
    for (int i = 0; i < 3; i++) f.add(i, a[i]);
    cout << f.rangeSum(1, 2) << "\n";         // 8
    vector<int> b = {5, 2, 6, 1};
    for (int x : countSmaller(b)) cout << x << " ";   // 2 1 1 0
    cout << "\n";
}
