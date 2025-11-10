/*
Given an array of N integers, Q queries, and an integer K. 
In each query two integers L, R is given, you have to find 
(A[L] + A[L+1] * K + A[L+2] * K^2 + …. A[R] * K^(R-L))% 10^9+7.
*/

#include<bits/stdc++.h>
#define ll long long
#define mod 1000000007
using namespace std;

ll fastpow(ll base, ll exp, ll m = mod) {
    ll res = 1;
    base %= m;
    while (exp > 0) {
        if (exp & 1) res = res * base % m;
        base = base * base % m;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    ll k;
    cin >> n >> q >> k;
    vector<ll> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    vector<ll> prefix(n), powerK(n);
    prefix[0] = nums[0];
    powerK[0] = 1ll;
    for (int i = 1; i < n; i++) {
        powerK[i] = (powerK[i-1] * k) % mod;
        prefix[i] = (prefix[i-1] + (nums[i] * powerK[i]) % mod) % mod;
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        ll res;
        if (l == 1) {
            res = (prefix[r-1] + mod) % mod;
        } else {
            ll inv = fastpow(powerK[l-1], mod-2); // Inverse mod for dividing with a power under mod
            res = (((prefix[r-1] - prefix[l-2] + mod) % mod) * inv) % mod;
        }
        cout << res << endl;
    }

    return 0;
}
