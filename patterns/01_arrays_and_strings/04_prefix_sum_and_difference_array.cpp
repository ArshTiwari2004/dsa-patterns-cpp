/*
  Pattern 4: Prefix Sum & Difference Array
  (Prefix sum + hash map , Difference array)

  Use it when : Many range sums, or "count subarrays with sum K".
  Idea        : sum(l..r) = prefix[r] - prefix[l-1]. Keep earlier prefixes in a map.
  Watch out   : Forgetting the empty prefix: map[0] = 1.

  Practice:
    560. Subarray Sum Equals K (Medium)  https://leetcode.com/problems/subarray-sum-equals-k/
    238. Product of Array Except Self (Medium)  https://leetcode.com/problems/product-of-array-except-self/
    1109. Corporate Flight Bookings (Medium)  https://leetcode.com/problems/corporate-flight-bookings/
*/

#include <bits/stdc++.h>
using namespace std;

// prefix[i] = sum of first i elements, so prefix[0] = 0
// sum of a[l..r] = prefix[r+1] - prefix[l]
vector<long long> buildPrefix(vector<int>& a) {
    vector<long long> prefix(a.size() + 1, 0);
    for (int i = 0; i < (int)a.size(); i++) prefix[i + 1] = prefix[i] + a[i];
    return prefix;
}

// prefix sum + hashmap: count subarrays with sum == k (works with negatives too)
// if (currentSum - k) was seen before, the part in between adds up to k
int subarraySumEqualsK(vector<int>& a, int k) {
    unordered_map<long long, int> seen;
    seen[0] = 1;                              // empty prefix, don't forget this
    long long sum = 0;
    int count = 0;
    for (int x : a) {
        sum += x;
        if (seen.count(sum - k)) count += seen[sum - k];
        seen[sum]++;
    }
    return count;
}

// difference array: many "add val to range [l..r]" updates, then build once
// diff[l] += val, diff[r+1] -= val, final array = prefix sum of diff
vector<int> applyRangeUpdates(int n, vector<vector<int>>& updates) {
    vector<int> diff(n + 1, 0);
    for (auto& u : updates) {                 // u = {l, r, val}
        diff[u[0]] += u[2];
        diff[u[1] + 1] -= u[2];
    }
    vector<int> res(n);
    int running = 0;
    for (int i = 0; i < n; i++) {
        running += diff[i];
        res[i] = running;
    }
    return res;
}

int main() {
    vector<int> a = {1, 2, 3, 4};
    vector<long long> p = buildPrefix(a);
    cout << p[3] - p[1] << "\n";              // sum of a[1..2] = 5
    vector<int> b = {1, 1, 1};
    cout << subarraySumEqualsK(b, 2) << "\n"; // 2
    vector<vector<int>> ups = {{0, 2, 5}, {1, 3, 2}};
    for (int x : applyRangeUpdates(4, ups)) cout << x << " "; // 5 7 7 2
    cout << "\n";
}
