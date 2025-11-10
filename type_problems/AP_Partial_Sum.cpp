/*
Problem Description: 
Given an array of N integers and Q queries. Initially, all the elements of the array have value 0.

In each query 4 integers A, D, L, R is given, which means perform AP addition
Arr[L]+=A
Arr[L+1]+=A+D
Arr[L+2]+=A+2*D
Arr[L+3]+=A+3*D
...
Arr[R]+=A+(R-L)*D.

After performing all the operations. Print the final array % 10^9+7.

Solution Approach:
We fisrt write a general value of the array elements after each query as arr[i] += A + (i - L) * D
Now arr[i] += (A - LD) + i * D. Now treat P = A - LD and Q = D, so arr[i] += P + iQ, this is a sum of 2 partial sums, one of them is added after multiplying with an i

To Note:
SINCE L IS IN 1 BASED SYSTEM AND THE ARRAY IN 0 BASED: SIMPLY WRITE (L-1) IN PLACE OF L, EVERYWHERE
*/

#include<bits/stdc++.h>
using namespace std;

const int mod = 1e9 + 7;
 
int main(){
    int n, q;
    cin >> n >> q;
    vector<int> arr(n, 0);
    vector<int> A(n), B(n);
    while (q--){
        int a, d, l, r;
        cin >> a >> d >> l >> r;
        A[l-1] += a - (l - 1) * d;
        B[l-1] += d;
        if (r < n) {
            A[r] -= a - (l - 1) * d;
            B[r] -= d;
        }
    }

    for (int i = 1; i < n; i++) {
        A[i] = (A[i] + A[i-1]) % mod;
        B[i] = (B[i] + B[i-1]) % mod;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = (A[i] + 1LL * i * B[i]) % mod;
    }

    for (int i: arr) {
        cout << i << " ";
    }
    cout << endl;
    
    return 0;
}
