/*
  Pattern 1: Arrays & Hashing
  (Hash map , Hash set , Frequency count)

  Use it when : Duplicates, frequency, grouping, or "have I seen this before?"
  Idea        : Remember what you have seen, so each lookup is O(1) instead of a re-scan.
  Watch out   : Reaching for a map when sorting or a fixed-size array is simpler.

  Practice:
    1. Two Sum (Easy)  https://leetcode.com/problems/two-sum/
    49. Group Anagrams (Medium)  https://leetcode.com/problems/group-anagrams/
    128. Longest Consecutive Sequence (Medium)  https://leetcode.com/problems/longest-consecutive-sequence/
*/

#include <bits/stdc++.h>
using namespace std;

// 1) seen map: "have I seen the number I need?"  (Two Sum)
vector<int> twoSum(vector<int>& nums, int target) {
    unordered_map<int, int> seen;            // value -> index
    for (int i = 0; i < (int)nums.size(); i++) {
        int need = target - nums[i];
        if (seen.count(need)) return {seen[need], i};
        seen[nums[i]] = i;                   // store AFTER checking, so we don't use the same element twice
    }
    return {};
}

// 2) frequency map: count how many times each thing appears
unordered_map<char, int> countFreq(string& s) {
    unordered_map<char, int> freq;
    for (char c : s) freq[c]++;
    return freq;
}

// 3) set for O(1) "is it present?"  (Longest Consecutive Sequence)
int longestConsecutive(vector<int>& nums) {
    unordered_set<int> st(nums.begin(), nums.end());
    int best = 0;
    for (int x : st) {
        if (st.count(x - 1)) continue;       // x is not the start of a sequence, skip
        int len = 1;
        while (st.count(x + len)) len++;
        best = max(best, len);
    }
    return best;
}

int main() {
    vector<int> a = {2, 7, 11, 15};
    vector<int> ans = twoSum(a, 9);
    cout << ans[0] << " " << ans[1] << "\n";             // 0 1
    vector<int> b = {100, 4, 200, 1, 3, 2};
    cout << longestConsecutive(b) << "\n";               // 4
}
