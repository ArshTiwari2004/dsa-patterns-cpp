/*
  Pattern 14: Stack
  (LIFO)

  Use it when : Nested structure, matching brackets, undo, expression evaluation.
  Idea        : The most recent unresolved item is handled first.
  Watch out   : Popping from an empty stack.

  Practice:
    20. Valid Parentheses (Easy)  https://leetcode.com/problems/valid-parentheses/
    155. Min Stack (Medium)  https://leetcode.com/problems/min-stack/
    394. Decode String (Medium)  https://leetcode.com/problems/decode-string/
*/

#include <bits/stdc++.h>
using namespace std;

// Stack = last in, first out. Use it when the most recent open thing has to be closed first.

// 1) matching brackets
bool validParentheses(string s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else {
            if (st.empty()) return false;     // always check empty before top()
            char open = st.top(); st.pop();
            if (c == ')' && open != '(') return false;
            if (c == ']' && open != '[') return false;
            if (c == '}' && open != '{') return false;
        }
    }
    return st.empty();
}

// 2) Min stack: every element also remembers the minimum at the time it was pushed
class MinStack {
    stack<pair<int, int>> st;                 // {value, min so far}
public:
    void push(int x) {
        int mn = st.empty() ? x : min(x, st.top().second);
        st.push({x, mn});
    }
    void pop() { st.pop(); }
    int top() { return st.top().first; }
    int getMin() { return st.top().second; }
};

// 3) nested structure (Decode String): "3[a2[c]]" -> "accaccacc"
// on '[' save what we had so far, on ']' go back to it
string decodeString(string s) {
    stack<pair<string, int>> st;              // {string before '[', repeat count}
    string cur;
    int num = 0;
    for (char c : s) {
        if (isdigit(c)) num = num * 10 + (c - '0');
        else if (c == '[') { st.push({cur, num}); cur = ""; num = 0; }
        else if (c == ']') {
            string prev = st.top().first; int times = st.top().second; st.pop();
            while (times--) prev += cur;
            cur = prev;
        } else cur += c;
    }
    return cur;
}

int main() {
    cout << validParentheses("{[()]}") << " " << validParentheses("(]") << "\n"; // 1 0
    MinStack ms; ms.push(5); ms.push(2); ms.push(7);
    cout << ms.getMin() << "\n";              // 2
    cout << decodeString("3[a2[c]]") << "\n"; // accaccacc
}
