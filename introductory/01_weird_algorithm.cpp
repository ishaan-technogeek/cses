// 01 — Weird Algorithm  [CSES 1068]
// https://cses.fi/problemset/task/1068
//
// Constraints : n<= 10^6
// Max answer  : int  <- int or long long?
// Family      : Collatz Conjecture or 3n + 1 problem
// Idea        : Apply the Collatz Conjecture steps until n becomes 1.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    cout << n << " ";
    while(n != 1) {
        (n%2==0) ? n /= 2 : n = 3*n + 1; 
        cout << n << " ";
    }
    return 0;
}
