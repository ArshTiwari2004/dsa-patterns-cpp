/*
  Pattern 5: Kadane's Algorithm
  (Kadane , Running max and min)

  Use it when : Best contiguous subarray: maximum sum or maximum product.
  Idea        : At each index: extend the running subarray, or start fresh here.
  Watch out   : All-negative arrays. For products, track both the max and the min.

  Practice:
    53. Maximum Subarray (Medium)  https://leetcode.com/problems/maximum-subarray/
    152. Maximum Product Subarray (Medium)  https://leetcode.com/problems/maximum-product-subarray/
    918. Maximum Sum Circular Subarray (Medium)  https://leetcode.com/problems/maximum-sum-circular-subarray/
*/

#include <bits/stdc++.h>
using namespace std;

// Kadane: at every index, either extend the old subarray or start fresh here
int maxSubarraySum(vector<int>& a) {
    int cur = a[0], best = a[0];
    for (int i = 1; i < (int)a.size(); i++) {
        cur = max(a[i], cur + a[i]);          // start fresh vs extend
        best = max(best, cur);
    }
    return best;                              // works for all-negative arrays too
}

// product version: keep both max and min, because negative * negative = big positive
int maxSubarrayProduct(vector<int>& a) {
    int curMax = a[0], curMin = a[0], best = a[0];
    for (int i = 1; i < (int)a.size(); i++) {
        if (a[i] < 0) swap(curMax, curMin);   // negative number flips them
        curMax = max(a[i], curMax * a[i]);
        curMin = min(a[i], curMin * a[i]);
        best = max(best, curMax);
    }
    return best;
}

// circular version: answer is max(normal kadane, total - minimum subarray)
int maxCircularSum(vector<int>& a) {
    int total = 0, curMax = 0, bestMax = a[0], curMin = 0, bestMin = a[0];
    for (int x : a) {
        total += x;
        curMax = max(x, curMax + x); bestMax = max(bestMax, curMax);
        curMin = min(x, curMin + x); bestMin = min(bestMin, curMin);
    }
    if (bestMax < 0) return bestMax;          // all negative, can't take "everything except all"
    return max(bestMax, total - bestMin);
}

int main() {
    vector<int> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    cout << maxSubarraySum(a) << "\n";        // 6
    vector<int> b = {2, 3, -2, 4};
    cout << maxSubarrayProduct(b) << "\n";    // 6
    vector<int> c = {5, -3, 5};
    cout << maxCircularSum(c) << "\n";        // 10
}
