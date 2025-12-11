/*
PS: You are given two integers N and S. Find the number of positive integers X less than equal to N, such that the difference between X and the sum of its digits (in decimal representation) is not less than S

The monotone Property:
num > sum_of_digits(num)
S <= num - sod(num) < num + 1 - sod(num + 1)
*/

#include<bits/stdc++.h>
#define ll long long
using namespace std;

ll sod(ll x) {
    ll sum = 0;
    while(x) {
        sum += x % 10;
        x /= 10;
    }
    return sum;
}

ll num_of_positive_int(ll n, ll s) {
    ll low = 0, high = n, count = 0;
    while(low <= high) {
        ll mid = (low + high) / 2;
        if (mid - sod(mid) >= s) {
            count += high - mid + 1;
            high = mid - 1;
        }
        else {
            low = mid + 1;
        }
    }
    return count;
}

int main() {
    int t;
    cin >> t;
    while(t--) {
        ll n, s;
        cin >> n >> s;
        cout << num_of_positive_int(n, s) << endl;
    }
}