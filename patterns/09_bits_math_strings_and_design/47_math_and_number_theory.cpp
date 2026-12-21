/*
  Pattern 47: Math & Number Theory
  (Euclid's GCD , Sieve of Eratosthenes , Modular arithmetic)

  Use it when : Divisibility, primes, factors, "answer modulo 1e9+7".
  Idea        : Use a property of numbers instead of trying every number.
  Watch out   : Overflow before you apply the modulo.

  Practice:
    204. Count Primes (Medium)  https://leetcode.com/problems/count-primes/
    1071. Greatest Common Divisor of Strings (Easy)  https://leetcode.com/problems/greatest-common-divisor-of-strings/
    172. Factorial Trailing Zeroes (Medium)  https://leetcode.com/problems/factorial-trailing-zeroes/
*/

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

// 1) GCD (Euclid): gcd(a, b) = gcd(b, a % b).   LCM = a / gcd * b
long long gcd(long long a, long long b) { return b == 0 ? a : gcd(b, a % b); }
long long lcm(long long a, long long b) { return a / gcd(a, b) * b; }    // divide first, less overflow
// built in: __gcd(a, b)

// 2) is n prime? check divisors only till sqrt(n).  O(sqrt n)
bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

// 3) Sieve of Eratosthenes: all primes up to n in O(n log log n)
// cross out the multiples of every prime
vector<bool> sieve(int n) {
    vector<bool> prime(n + 1, true);
    prime[0] = false;
    if (n >= 1) prime[1] = false;
    for (long long i = 2; i * i <= n; i++)
        if (prime[i])
            for (long long j = i * i; j <= n; j += i) prime[j] = false;   // start from i*i, smaller ones are done
    return prime;
}

// 4) all divisors in O(sqrt n): they come in pairs (i, n / i)
vector<long long> divisors(long long n) {
    vector<long long> res;
    for (long long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            res.push_back(i);
            if (i != n / i) res.push_back(n / i);
        }
    }
    sort(res.begin(), res.end());
    return res;
}

// 5) fast power with mod: (base ^ exp) % mod in O(log exp)
long long power(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = res * base % mod;  // this bit of exp is set, multiply it in
        base = base * base % mod;
        exp >>= 1;
    }
    return res;
}

// 6) mod rules ("return the answer modulo 1e9 + 7")
//   (a + b) % M = ((a % M) + (b % M)) % M
//   (a * b) % M = ((a % M) * (b % M)) % M      -> use long long, take mod after EVERY multiply
//   (a - b) % M = ((a - b) % M + M) % M        -> + M because it can go negative
//   (a / b) % M = a * power(b, M - 2, M) % M   -> only when M is prime

// Factorial Trailing Zeroes: count how many 5s are in n!
int trailingZeroes(int n) {
    int count = 0;
    while (n > 0) { n /= 5; count += n; }
    return count;
}

int main() {
    cout << gcd(12, 18) << " " << lcm(4, 6) << "\n";      // 6 12
    cout << isPrime(97) << "\n";                          // 1
    vector<bool> p = sieve(30);
    int count = 0; for (bool x : p) count += x;
    cout << count << "\n";                                // 10
    cout << divisors(12).size() << "\n";                  // 6
    cout << power(2, 10, MOD) << "\n";                    // 1024
    cout << trailingZeroes(25) << "\n";                   // 6
}
