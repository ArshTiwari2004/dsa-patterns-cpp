/*
  Pattern 19: Greedy
  (Exchange argument)

  Use it when : A local choice that never needs to be undone.
  Idea        : Commit to the best choice now, and be able to say why it is safe.
  Watch out   : "Looks right" is not a proof. Hunt for a counterexample first.

  Practice:
    55. Jump Game (Medium)  https://leetcode.com/problems/jump-game/
    134. Gas Station (Medium)  https://leetcode.com/problems/gas-station/
    763. Partition Labels (Medium)  https://leetcode.com/problems/partition-labels/
*/

#include <bits/stdc++.h>
using namespace std;

// Greedy = take the best choice right now and never go back.
// There is no single template. Before trusting it, try to break it with a small example.

// 1) Jump Game: keep the farthest index we can reach
bool canJump(vector<int>& a) {
    int farthest = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        if (i > farthest) return false;       // we can't even reach i
        farthest = max(farthest, i + a[i]);
    }
    return true;
}

// 2) Gas Station: if we run out at station i, no station between start and i can work,
// so the next try is i + 1
int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < (int)gas.size(); i++) {
        total += gas[i] - cost[i];
        tank += gas[i] - cost[i];
        if (tank < 0) { start = i + 1; tank = 0; }
    }
    return total >= 0 ? start : -1;
}

// 3) Partition Labels: a part must go at least till the last position of every letter in it
vector<int> partitionLabels(string s) {
    int last[26];
    for (int i = 0; i < (int)s.size(); i++) last[s[i] - 'a'] = i;
    vector<int> res;
    int start = 0, end = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        end = max(end, last[s[i] - 'a']);
        if (i == end) {                       // nothing in this part appears later
            res.push_back(end - start + 1);
            start = i + 1;
        }
    }
    return res;
}

int main() {
    vector<int> a = {2, 3, 1, 1, 4}, b = {3, 2, 1, 0, 4};
    cout << canJump(a) << " " << canJump(b) << "\n";      // 1 0
    vector<int> gas = {1, 2, 3, 4, 5}, cost = {3, 4, 5, 1, 2};
    cout << canCompleteCircuit(gas, cost) << "\n";        // 3
    for (int x : partitionLabels("ababcbacadefegdehijhklij")) cout << x << " "; // 9 7 8
    cout << "\n";
}
