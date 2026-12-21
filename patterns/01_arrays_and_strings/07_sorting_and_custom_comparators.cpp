/*
  Pattern 7: Sorting & Custom Comparators
  (Dutch National Flag , Merge sort , Quickselect)

  Use it when : The right order turns the rest into a simple scan, or the order itself is unusual.
  Idea        : Pick the sort key that exposes the structure. Quickselect when you only need the k-th.
  Watch out   : Inconsistent comparators. For Largest Number compare a+b with b+a.

  Practice:
    75. Sort Colors (Medium)  https://leetcode.com/problems/sort-colors/
    179. Largest Number (Medium)  https://leetcode.com/problems/largest-number/
    215. Kth Largest Element in an Array (Medium)  https://leetcode.com/problems/kth-largest-element-in-an-array/
*/

#include <bits/stdc++.h>
using namespace std;

// 1) custom comparator: return true if a should come BEFORE b
bool byEndTime(const vector<int>& a, const vector<int>& b) {
    return a[1] < b[1];
}
// same thing as a lambda:
// sort(v.begin(), v.end(), [](auto& a, auto& b) { return a[1] < b[1]; });

// Largest Number: put a before b if a+b makes a bigger string than b+a
string largestNumber(vector<int>& nums) {
    vector<string> s;
    for (int x : nums) s.push_back(to_string(x));
    sort(s.begin(), s.end(), [](string& a, string& b) { return a + b > b + a; });
    if (s[0] == "0") return "0";
    string res;
    for (string& x : s) res += x;
    return res;
}

// 2) Dutch National Flag: sort 0s, 1s, 2s in one pass
// [0..low-1] are 0s, [low..mid-1] are 1s, [high+1..end] are 2s
void sortColors(vector<int>& a) {
    int low = 0, mid = 0, high = a.size() - 1;
    while (mid <= high) {
        if (a[mid] == 0) swap(a[low++], a[mid++]);
        else if (a[mid] == 1) mid++;
        else swap(a[mid], a[high--]);         // don't move mid, the swapped value is unchecked
    }
}

// 3) Quickselect: kth smallest (0-indexed) without sorting everything, average O(n)
int quickselect(vector<int>& a, int l, int r, int k) {
    int pivot = a[l + rand() % (r - l + 1)];
    int i = l, j = r;
    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) swap(a[i++], a[j--]);
    }
    if (k <= j) return quickselect(a, l, j, k);
    if (k >= i) return quickselect(a, i, r, k);
    return a[k];
}
int kthLargest(vector<int> a, int k) {
    return quickselect(a, 0, a.size() - 1, a.size() - k);
}

int main() {
    vector<int> a = {3, 30, 34, 5, 9};
    cout << largestNumber(a) << "\n";         // 9534330
    vector<int> b = {2, 0, 2, 1, 1, 0};
    sortColors(b);
    for (int x : b) cout << x << " ";         // 0 0 1 1 2 2
    cout << "\n" << kthLargest({3, 2, 1, 5, 6, 4}, 2) << "\n"; // 5
}
