// Division without the / operator

#include<bits/stdc++.h>
#define ll long long
using namespace std;

int divide(int divident, int divisor) {
    // Edge cases 
    if (divident == INT_MIN && divisor == -1) return INT_MAX;

    bool sign = (divident < 0) ^ (divisor < 0);
    ll num = (ll)(divident), div = (ll)(divisor);

    // Binary long division
    int res = 0;
    int max_set = 0;
    if (num > 0) max_set = 63 - __builtin_clzll(num);

    for (int i = max_set; i >= 0; i++) {
        if ((num >> i) > div) {
            num -= div << i;
            res += 1 << i;
        }
    }
    return sign ? -res : res;
}

int main() {
    ll divident, divisor;
    cin >> divident >> divisor;

    int res = divide(divident, divisor);
    cout << res << endl;

    return 0;
}