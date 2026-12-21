/*
  Pattern 6: Cyclic Sort
  (Index as a hash)

  Use it when : Numbers in the range 1...n, find the missing or duplicate one in O(1) space.
  Idea        : Swap each value to the index it belongs at. The misfit is your answer.
  Watch out   : Endless swapping on duplicates. Check before you swap.

  Practice:
    268. Missing Number (Easy)  https://leetcode.com/problems/missing-number/
    442. Find All Duplicates in an Array (Medium)  https://leetcode.com/problems/find-all-duplicates-in-an-array/
    41. First Missing Positive (Hard)  https://leetcode.com/problems/first-missing-positive/
*/

#include <bits/stdc++.h>
using namespace std;

// Use when numbers are in range 1..n (or 0..n).
// Idea: value x belongs at index x-1. Keep swapping until every number sits at its place.
void cyclicSort(vector<int>& a) {
    int i = 0, n = a.size();
    while (i < n) {
        int correct = a[i] - 1;               // where a[i] should go
        if (a[i] >= 1 && a[i] <= n && a[i] != a[correct]) swap(a[i], a[correct]);
        else i++;                             // already in place (or duplicate / out of range)
    }
}

// after sorting, the first index where a[i] != i+1 tells the answer
int firstMissingPositive(vector<int> a) {
    cyclicSort(a);
    for (int i = 0; i < (int)a.size(); i++)
        if (a[i] != i + 1) return i + 1;
    return a.size() + 1;
}

vector<int> findDuplicates(vector<int> a) {
    cyclicSort(a);
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++)
        if (a[i] != i + 1) res.push_back(a[i]);   // the number sitting here is a duplicate
    return res;
}

int main() {
    vector<int> a = {3, 1, 5, 4, 2};
    cyclicSort(a);
    for (int x : a) cout << x << " ";         // 1 2 3 4 5
    cout << "\n";
    cout << firstMissingPositive({3, 4, -1, 1}) << "\n"; // 2
    for (int x : findDuplicates({4, 3, 2, 7, 8, 2, 3, 1})) cout << x << " "; // 3 2
    cout << "\n";
}
