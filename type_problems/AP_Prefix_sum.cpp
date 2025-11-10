/*
Problem Description: 
Given an array of N integers and Q queries. In each query two integers L, R is given, 
you have to find (A[L] + A[L+1]*2 + A[L+2]*3 + A[L+3]*4...A[R]*(R-L+1)) % 10^9+7.

Approach: Write the given expression in summation form and try to convert the expression 
into some sort of sum of prefix_sum of some functions of the array indices

So in this case we can break it down to: prefix_sum(i * A[i]) + (1 - L) * prefix_sum(A[i])

### GP-on-prefix also has similar logic
*/

#include<bits/stdc++.h>
# define ll long long
using namespace std;

const int mod = 1e9 + 7;
 
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
 
    // We need 2 prefix sums: one for nums[i] and nums[i] * i
    vector<ll> second_prefix(n), prefix(n);
    second_prefix[0] = prefix[0] = nums[0];
    for (int i = 1; i < n; i++) {
        second_prefix[i] = (second_prefix[i-1] + nums[i] * (i+1)) % mod; // second order prefix sum
        prefix[i] = (prefix[i-1] + nums[i]) % mod; // prefix sum
    }

    int l, r;
    while (q--) {
        cin >> l >> r;
        ll res;
        if (l == 1) {
            res = second_prefix[r-1];
        } else {
            res = (second_prefix[r-1] - second_prefix[l-2] - (l - 1) * (prefix[r-1] - prefix[l-2])) % mod;
        }
        cout << (res + mod) % mod << endl;
    }

    return 0;
}
