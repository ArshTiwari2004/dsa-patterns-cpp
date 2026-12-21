/*
  Pattern 17: Heap: Top K & K-way Merge
  (Min-heap of size K , K-way merge)

  Use it when : Top K, K-th largest, K closest, or merging K sorted lists.
  Idea        : Keep only K items in the heap. Its root is your cutoff.
  Watch out   : Heaping everything when a size-K heap is enough.

  Practice:
    347. Top K Frequent Elements (Medium)  https://leetcode.com/problems/top-k-frequent-elements/
    973. K Closest Points to Origin (Medium)  https://leetcode.com/problems/k-closest-points-to-origin/
    23. Merge k Sorted Lists (Hard)  https://leetcode.com/problems/merge-k-sorted-lists/
*/

#include <bits/stdc++.h>
using namespace std;

// priority_queue<int> pq;                                  -> max heap (biggest on top)
// priority_queue<int, vector<int>, greater<int>> pq;       -> min heap (smallest on top)
// push O(log n), top O(1), pop O(log n)

// 1) K largest elements: keep a MIN heap of size k.
// the top is the smallest among the k biggest, so it is the kth largest
int kthLargest(vector<int>& a, int k) {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int x : a) {
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();     // throw away the smallest
    }
    return pq.top();
}

// 2) Top K frequent: count first, then same idea with {freq, value}
vector<int> topKFrequent(vector<int>& a, int k) {
    unordered_map<int, int> freq;
    for (int x : a) freq[x]++;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    for (auto& p : freq) {
        pq.push({p.second, p.first});
        if ((int)pq.size() > k) pq.pop();
    }
    vector<int> res;
    while (!pq.empty()) { res.push_back(pq.top().second); pq.pop(); }
    return res;
}

// 3) K-way merge: merge k sorted arrays
// heap holds one element from each array: {value, which array, index in that array}
vector<int> mergeKSorted(vector<vector<int>>& lists) {
    priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;
    for (int i = 0; i < (int)lists.size(); i++)
        if (!lists[i].empty()) pq.push({lists[i][0], i, 0});
    vector<int> res;
    while (!pq.empty()) {
        vector<int> cur = pq.top(); pq.pop();
        res.push_back(cur[0]);
        int li = cur[1], idx = cur[2] + 1;
        if (idx < (int)lists[li].size()) pq.push({lists[li][idx], li, idx});   // next one from the same array
    }
    return res;
}

int main() {
    vector<int> a = {3, 2, 1, 5, 6, 4};
    cout << kthLargest(a, 2) << "\n";                        // 5
    vector<int> b = {1, 1, 1, 2, 2, 3};
    cout << topKFrequent(b, 2).size() << "\n";               // 2  (values 1 and 2)
    vector<vector<int>> ls = {{1, 4, 5}, {1, 3, 4}, {2, 6}};
    for (int x : mergeKSorted(ls)) cout << x << " ";         // 1 1 2 3 4 4 5 6
    cout << "\n";
}
