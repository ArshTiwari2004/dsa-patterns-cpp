/*
  Pattern 20: Recursion & Divide and Conquer
  (Merge sort , Fast exponentiation)

  Use it when : The problem splits into smaller copies of itself.
  Idea        : Define what the function returns, the base case, and how the halves combine.
  Watch out   : Solving the same subproblem again and again. That is a DP signal.

  Practice:
    50. Pow(x, n) (Medium)  https://leetcode.com/problems/powx-n/
    148. Sort List (Medium)  https://leetcode.com/problems/sort-list/
    241. Different Ways to Add Parentheses (Medium)  https://leetcode.com/problems/different-ways-to-add-parentheses/
*/

#include <bits/stdc++.h>
using namespace std;

// Every recursive function needs 3 things:
//   1. what does it return?
//   2. base case (when to stop)
//   3. how to build the answer from smaller answers

// 1) Fast power: x^n in O(log n).  x^n = (x^(n/2))^2, and one extra x if n is odd
double myPow(double x, long long n) {
    if (n < 0) return 1.0 / myPow(x, -n);
    if (n == 0) return 1;
    double half = myPow(x, n / 2);
    if (n % 2 == 0) return half * half;
    return half * half * x;
}

// 2) Merge sort: sort left half, sort right half, merge them.  O(n log n)
void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;                       // 0 or 1 element is already sorted
    int mid = l + (r - l) / 2;
    mergeSort(a, l, mid);
    mergeSort(a, mid + 1, r);
    vector<int> temp;
    int i = l, j = mid + 1;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) temp.push_back(a[i++]);
        else temp.push_back(a[j++]);
    }
    while (i <= mid) temp.push_back(a[i++]);
    while (j <= r) temp.push_back(a[j++]);
    for (int k = l; k <= r; k++) a[k] = temp[k - l];
}

// 3) Different Ways to Add Parentheses: split at every operator, solve both sides, combine
vector<int> diffWays(string s) {
    vector<int> res;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '+' || s[i] == '-' || s[i] == '*') {
            vector<int> left = diffWays(s.substr(0, i));
            vector<int> right = diffWays(s.substr(i + 1));
            for (int a : left)
                for (int b : right) {
                    if (s[i] == '+') res.push_back(a + b);
                    else if (s[i] == '-') res.push_back(a - b);
                    else res.push_back(a * b);
                }
        }
    }
    if (res.empty()) res.push_back(stoi(s));  // no operator, it is just a number
    return res;
}

int main() {
    cout << myPow(2, 10) << " " << myPow(2, -2) << "\n";  // 1024 0.25
    vector<int> a = {5, 2, 4, 1, 3};
    mergeSort(a, 0, a.size() - 1);
    for (int x : a) cout << x << " ";                     // 1 2 3 4 5
    cout << "\n" << diffWays("2*3-4*5").size() << "\n";   // 5
}
