/*
  Pattern 49: String Matching
  (KMP (LPS array) , Rabin-Karp (rolling hash) , Z-algorithm)

  Use it when : Find a pattern inside text, repeated substrings, prefix equals suffix.
  Idea        : Reuse what already matched (KMP), or compare hashes in O(1) (Rabin-Karp).
  Watch out   : Hash collisions. Verify the match or double-hash.

  Practice:
    28. Find the Index of the First Occurrence in a String (Easy)  https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/
    187. Repeated DNA Sequences (Medium)  https://leetcode.com/problems/repeated-dna-sequences/
    1392. Longest Happy Prefix (Hard)  https://leetcode.com/problems/longest-happy-prefix/
*/

#include <bits/stdc++.h>
using namespace std;

// Find a pattern inside a text. Brute force is O(n * m). These two are faster.

// 1) KMP: O(n + m)
// lps[i] = length of the longest proper prefix of pattern[0..i] that is also a suffix of it.
// When a mismatch happens we don't start again from 0, we jump to lps[j - 1],
// because that much of the pattern is already matched.
vector<int> buildLPS(string& p) {
    int m = p.size();
    vector<int> lps(m, 0);
    int len = 0;                              // length of the current matched prefix
    for (int i = 1; i < m; i++) {
        while (len > 0 && p[i] != p[len]) len = lps[len - 1];     // fall back
        if (p[i] == p[len]) len++;
        lps[i] = len;
    }
    return lps;
}

int kmpSearch(string& text, string& p) {      // index of the first match, or -1
    if (p.empty()) return 0;
    vector<int> lps = buildLPS(p);
    int j = 0;                                // how many characters of the pattern are matched
    for (int i = 0; i < (int)text.size(); i++) {
        while (j > 0 && text[i] != p[j]) j = lps[j - 1];
        if (text[i] == p[j]) j++;
        if (j == (int)p.size()) return i - j + 1;
    }
    return -1;
}
// Longest Happy Prefix (longest prefix that is also a suffix) = last value of the lps array

// 2) Rabin-Karp (rolling hash): compare hashes instead of strings.
// When the window slides by one, the hash is updated in O(1):
// remove the first character, shift, add the new character.
int rabinKarp(string& text, string& p) {
    const long long BASE = 31, MOD = 1e9 + 7;
    int n = text.size(), m = p.size();
    if (m > n) return -1;
    long long highPow = 1;                    // BASE^(m-1), the weight of the first character in the window
    for (int i = 0; i < m - 1; i++) highPow = highPow * BASE % MOD;
    long long hp = 0, ht = 0;
    for (int i = 0; i < m; i++) {
        hp = (hp * BASE + p[i]) % MOD;
        ht = (ht * BASE + text[i]) % MOD;
    }
    for (int i = 0; i + m <= n; i++) {
        if (hp == ht && text.compare(i, m, p) == 0) return i;     // same hash, still check (collisions)
        if (i + m < n) {
            ht = (ht - text[i] * highPow % MOD + MOD) % MOD;      // remove the first character
            ht = (ht * BASE + text[i + m]) % MOD;                 // add the next one
        }
    }
    return -1;
}

int main() {
    string text = "sadbutsad", p = "but";
    cout << kmpSearch(text, p) << " " << rabinKarp(text, p) << "\n";  // 3 3
    string h = "ababab";
    cout << buildLPS(h).back() << "\n";       // 4  ("abab")
}
