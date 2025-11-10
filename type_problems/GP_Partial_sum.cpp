/*
Problem Description:
Given an array of N integers and Q queries and an integer K. Initially, all the elements of the array have value 0.
In each query 3 integers A, L, R is given, which means perform GP addition

Arr[L]+=A
Arr[L+1]+=A*K
Arr[L+2]+=A*K*K
Arr[L+3]+=A*K*K*K
...
Arr[R]+=A*(K^(R-L))

After performing all the operations. Print the final array % 10^9+7.

*/

#include<bits/stdc++.h>
# define ll long long
using namespace std;

const int mod = 1e9 + 7;
 
int main(){
    int n, q;
    ll k;
    cin >> n >> q;
    cin >> k;
    
    vector<int> arr(n, 0);
    vector<ll> A(n, 0);
    while (q--) {
        int a, l, r;
        cin >> a >> l >> r;
        A[l-1] += a;
        if (r < n) {
            A[r] -= a * pow(k, r - l + 1) ;
        }
    }

    for (int i = 1; i < n; i++) {
        A[i] += A[i-1] * k;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = A[i] % mod;
    }

    for (int i: arr) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}
