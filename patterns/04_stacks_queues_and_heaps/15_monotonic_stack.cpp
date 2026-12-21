/*
  Pattern 15: Monotonic Stack
  (Increasing or decreasing stack of indices)

  Use it when : Next greater or smaller element, spans, widths.
  Idea        : Keep the stack ordered. A new value pops everything it resolves.
  Watch out   : Store indices, not values. Decide > or >= for duplicates.

  Practice:
    739. Daily Temperatures (Medium)  https://leetcode.com/problems/daily-temperatures/
    503. Next Greater Element II (Medium)  https://leetcode.com/problems/next-greater-element-ii/
    84. Largest Rectangle in Histogram (Hard)  https://leetcode.com/problems/largest-rectangle-in-histogram/
*/

#include <bits/stdc++.h>
using namespace std;

// Stack keeps INDICES of elements that are still waiting for their answer.
// When a bigger element comes, it is the answer for everything smaller on the stack.

// 1) next greater element to the right (-1 if none)
vector<int> nextGreater(vector<int>& a) {
    int n = a.size();
    vector<int> res(n, -1);
    stack<int> st;                            // indices, values are decreasing from bottom to top
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] < a[i]) {
            res[st.top()] = a[i];
            st.pop();
        }
        st.push(i);
    }
    return res;
}
// next smaller  -> change < to >
// previous greater / smaller -> the answer for i is st.top() just before pushing i
// circular array -> loop i from 0 to 2n-1 and use i % n

// 2) Daily Temperatures: how many days till a warmer day (this is why we store indices)
vector<int> dailyTemperatures(vector<int>& t) {
    int n = t.size();
    vector<int> res(n, 0);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && t[st.top()] < t[i]) {
            res[st.top()] = i - st.top();
            st.pop();
        }
        st.push(i);
    }
    return res;
}

// 3) Largest Rectangle in Histogram
// when a bar is popped, the current index is its right limit and the new top is its left limit
int largestRectangle(vector<int> h) {
    h.push_back(0);                           // extra 0 at the end pops everything
    stack<int> st;
    int best = 0;
    for (int i = 0; i < (int)h.size(); i++) {
        while (!st.empty() && h[st.top()] >= h[i]) {
            int height = h[st.top()]; st.pop();
            int left = st.empty() ? -1 : st.top();
            best = max(best, height * (i - left - 1));
        }
        st.push(i);
    }
    return best;
}

int main() {
    vector<int> a = {2, 1, 2, 4, 3};
    for (int x : nextGreater(a)) cout << x << " ";        // 4 2 4 -1 -1
    cout << "\n";
    vector<int> t = {73, 74, 75, 71, 69, 72, 76, 73};
    for (int x : dailyTemperatures(t)) cout << x << " ";  // 1 1 4 2 1 1 0 0
    cout << "\n" << largestRectangle({2, 1, 5, 6, 2, 3}) << "\n"; // 10
}
