/*
  Pattern 41: Palindrome DP
  (Expand around centre , Interval table)

  Use it when : The longest, or the count of, palindromic substrings and subsequences.
  Idea        : Expand from every centre, or build dp[i][j] from dp[i+1][j-1].
  Watch out   : Even-length centres. Fill the table by increasing length.

  Practice:
    5. Longest Palindromic Substring (Medium)  https://leetcode.com/problems/longest-palindromic-substring/
    647. Palindromic Substrings (Medium)  https://leetcode.com/problems/palindromic-substrings/
    516. Longest Palindromic Subsequence (Medium)  https://leetcode.com/problems/longest-palindromic-subsequence/
*/

#include <bits/stdc++.h>
using namespace std;

// A string is a palindrome if the two ends match AND the inside is a palindrome.

// WAY 1: expand around the centre. Simple, O(n^2) time, O(1) space.
// Every palindrome has a centre. There are 2 kinds: odd length (one character in the middle)
// and even length (the centre is between two characters). Don't forget the even one.
int expand(string& s, int l, int r) {
    while (l >= 0 && r < (int)s.size() && s[l] == s[r]) { l--; r++; }
    return r - l - 1;                         // length of the palindrome found
}
string longestPalindrome(string s) {
    int start = 0, best = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        int len = max(expand(s, i, i), expand(s, i, i + 1));     // odd, even
        if (len > best) { best = len; start = i - (len - 1) / 2; }
    }
    return s.substr(start, best);
}

// count palindromic substrings with the same idea
int countSubstrings(string s) {
    int count = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        for (int k = 0; k < 2; k++) {         // k = 0 odd, k = 1 even
            int l = i, r = i + k;
            while (l >= 0 && r < (int)s.size() && s[l] == s[r]) { count++; l--; r++; }
        }
    }
    return count;
}

// WAY 2: DP table. isPal[i][j] = is s[i..j] a palindrome?
// Fill by LENGTH (short to long), because [i][j] needs [i+1][j-1].
// Useful when a later step needs to ask "is s[i..j] a palindrome" many times.
vector<vector<bool>> palindromeTable(string& s) {
    int n = s.size();
    vector<vector<bool>> isPal(n, vector<bool>(n, false));
    for (int len = 1; len <= n; len++)
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            if (s[i] == s[j] && (len <= 2 || isPal[i + 1][j - 1])) isPal[i][j] = true;
        }
    return isPal;
}

// Longest Palindromic SUBSEQUENCE: dp[i][j] = answer inside s[i..j]
int longestPalindromeSubseq(string s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = n - 1; i >= 0; i--) {        // i goes backwards because dp[i] needs dp[i+1]
        dp[i][i] = 1;
        for (int j = i + 1; j < n; j++) {
            if (s[i] == s[j]) dp[i][j] = dp[i + 1][j - 1] + 2;
            else dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
        }
    }
    return dp[0][n - 1];
}

int main() {
    cout << longestPalindrome("babad").size() << "\n";    // 3
    cout << countSubstrings("aaa") << "\n";               // 6
    string s = "aab";
    cout << palindromeTable(s)[0][1] << "\n";             // 1
    cout << longestPalindromeSubseq("bbbab") << "\n";     // 4
}
