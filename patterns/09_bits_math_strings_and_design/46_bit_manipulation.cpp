/*
  Pattern 46: Bit Manipulation
  (XOR , Masks , Brian Kernighan's trick)

  Use it when : Find the unique one, count bits, no arithmetic operators, O(1) space.
  Idea        : XOR cancels pairs. n & (n-1) drops the lowest set bit.
  Watch out   : Sign bits, and shifts on negative numbers.

  Practice:
    136. Single Number (Easy)  https://leetcode.com/problems/single-number/
    338. Counting Bits (Easy)  https://leetcode.com/problems/counting-bits/
    371. Sum of Two Integers (Medium)  https://leetcode.com/problems/sum-of-two-integers/
*/

#include <bits/stdc++.h>
using namespace std;

// Basic operators:  & and,  | or,  ^ xor,  ~ not,  << left shift,  >> right shift
//
// Things worth remembering:
//   x ^ x = 0  and  x ^ 0 = x      -> pairs cancel out
//   n & (n - 1)                    -> removes the lowest set bit
//   n & 1                          -> 1 if n is odd
//   1 << i                         -> a number with only bit i set  (use 1LL << i if i can be >= 31)

bool isBitSet(int n, int i)  { return (n >> i) & 1; }
int  setBit(int n, int i)    { return n | (1 << i); }
int  clearBit(int n, int i)  { return n & ~(1 << i); }
int  toggleBit(int n, int i) { return n ^ (1 << i); }
bool isPowerOfTwo(int n)     { return n > 0 && (n & (n - 1)) == 0; }    // a power of 2 has exactly one set bit

// Single Number: every number appears twice except one. XOR everything, the pairs cancel.
int singleNumber(vector<int>& a) {
    int res = 0;
    for (int x : a) res ^= x;
    return res;
}

// count set bits (Brian Kernighan): every step removes one set bit
int countBits(unsigned int n) {
    int count = 0;
    while (n) { n &= (n - 1); count++; }
    return count;
}
// built in: __builtin_popcount(n), and __builtin_popcountll(n) for long long

// Counting Bits for 0..n: bits[i] = bits[i / 2] + last bit of i
vector<int> countBitsUpTo(int n) {
    vector<int> bits(n + 1, 0);
    for (int i = 1; i <= n; i++) bits[i] = bits[i >> 1] + (i & 1);
    return bits;
}

// all subsets using bits: mask goes from 0 to 2^n - 1, bit i tells if element i is taken
vector<vector<int>> allSubsets(vector<int>& a) {
    int n = a.size();
    vector<vector<int>> res;
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<int> cur;
        for (int i = 0; i < n; i++)
            if (mask & (1 << i)) cur.push_back(a[i]);
        res.push_back(cur);
    }
    return res;
}

// add two numbers without + : XOR adds without carry, AND finds the carry
int addWithoutPlus(int a, int b) {
    while (b != 0) {
        unsigned carry = (unsigned)(a & b) << 1;          // unsigned so shifting a negative is safe
        a = a ^ b;
        b = carry;
    }
    return a;
}

int main() {
    vector<int> a = {4, 1, 2, 1, 2};
    cout << singleNumber(a) << "\n";                      // 4
    cout << countBits(11) << " " << isPowerOfTwo(16) << "\n"; // 3 1
    cout << countBitsUpTo(5)[5] << "\n";                  // 2
    vector<int> b = {1, 2, 3};
    cout << allSubsets(b).size() << "\n";                 // 8
    cout << addWithoutPlus(7, -3) << "\n";                // 4
}
