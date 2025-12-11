
#include<bits/stdc++.h>
#define vec vector<int>
#define ld long double
using namespace std;

bool check (int k, ld x, vec A, vec B) {
    int n = A.size();
    priority_queue<ld, vector<ld>> diff;
    for (int i = 0; i < n; i++) diff.push(A[i] - x * B[i]);
    
    ld sum = 0;
    for (int i = 0; i < k; i++) {
        sum += diff.top();
        diff.pop();
    } 

    return sum >= 0;
}

ld max_frac(int k, vec A, vec B) {
    ld low = 0.0, high = 1e8, ans = low;
    while (high - low > 1e-9) {
        ld mid = (low + high) / 2.0;
        if (check(k, mid, A, B)) {
            ans = mid;
            low = mid;
        }
        else high = mid;
    }
    return ans;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;

        vec A(n), B(n);
        for (int i = 0; i < n; i++) cin >> A[i];
        for (int i = 0; i < n; i++) cin >> B[i];

        cout << fixed << setprecision(6) << max_frac(k, A, B) << endl;
    }
    return 0;
}