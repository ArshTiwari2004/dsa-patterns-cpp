/*
  Pattern 43: DP on Stocks
  (State machine DP)

  Use it when : Buy and sell with a cooldown, a fee, or at most K transactions.
  Idea        : States: holding or not, plus transactions left. Each day you move between states.
  Watch out   : Mixing up when a transaction gets counted.

  Practice:
    121. Best Time to Buy and Sell Stock (Easy)  https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
    309. Best Time to Buy and Sell Stock with Cooldown (Medium)  https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/
    188. Best Time to Buy and Sell Stock IV (Hard)  https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/
*/

#include <bits/stdc++.h>
using namespace std;

// All the stock questions are one pattern: on every day you are in one of two states.
//   hold = best profit if I HAVE a stock at the end of today
//   cash = best profit if I DON'T have a stock at the end of today
// Every day:
//   hold = max(keep holding, buy today)   -> max(hold, cash - price)
//   cash = max(stay out, sell today)      -> max(cash, hold + price)

// Stock I: only one transaction. Remember the cheapest price so far.
int maxProfitOne(vector<int>& prices) {
    int minPrice = INT_MAX, best = 0;
    for (int p : prices) {
        minPrice = min(minPrice, p);
        best = max(best, p - minPrice);
    }
    return best;
}

// Stock II: as many transactions as you want
int maxProfitUnlimited(vector<int>& prices) {
    int hold = INT_MIN, cash = 0;
    for (int p : prices) {
        int oldCash = cash;
        cash = max(cash, hold == INT_MIN ? 0 : hold + p);
        hold = max(hold, oldCash - p);
    }
    return cash;
}
// with a fee per transaction -> subtract the fee when selling: hold + p - fee

// With cooldown: after selling you must wait one day, so buying uses the cash from 2 days ago
int maxProfitCooldown(vector<int>& prices) {
    int hold = INT_MIN, cash = 0, prevCash = 0;           // prevCash = cash from two days ago
    for (int p : prices) {
        int oldCash = cash;
        cash = max(cash, hold == INT_MIN ? 0 : hold + p);
        hold = max(hold, prevCash - p);
        prevCash = oldCash;
    }
    return cash;
}

// At most k transactions: keep the same two states for every transaction number
int maxProfitK(int k, vector<int>& prices) {
    vector<int> hold(k + 1, INT_MIN), cash(k + 1, 0);     // index t = t-th transaction
    for (int p : prices)
        for (int t = 1; t <= k; t++) {
            hold[t] = max(hold[t], cash[t - 1] - p);      // buying starts transaction t
            cash[t] = max(cash[t], hold[t] + p);          // selling finishes it
        }
    return cash[k];
}

int main() {
    vector<int> a = {7, 1, 5, 3, 6, 4};
    cout << maxProfitOne(a) << " " << maxProfitUnlimited(a) << "\n";  // 5 7
    vector<int> b = {1, 2, 3, 0, 2};
    cout << maxProfitCooldown(b) << "\n";                             // 3
    vector<int> c = {3, 2, 6, 5, 0, 3};
    cout << maxProfitK(2, c) << "\n";                                 // 7
}
