#include<bits/stdc++.h>
using namespace std;

bool check(int x, int k, vector<int> &arr) {
    int count = 0, n = arr.size();
    for (int i = 0; i < n-1; i++) {
        count += upper_bound(arr.begin(), arr.end(), x + arr[i]) - (arr.begin() + 1 + i);
    }
    if (count >= k) return true;
    return false;
}

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n;
        cin >> n;
        vector<int> nums(n), pref_sum(n+1);
        pref_sum[0] = 0;
        for (int i = 0; i < n; i++) {
            cin >> nums[i];
            pref_sum[i+1] = pref_sum[i] + nums[i];
        }
        int n_s = n * (n + 1) / 2.0;
        int k = ceil(n_s / 2.0);
        int low = pref_sum[1], high = pref_sum[n], mid = low;

        while (low <= high) {
            mid = (low + high) / 2;
            if (check(mid, k, pref_sum)) {
                high = mid - 1;
            }
            else {
                low = mid + 1;
            }
        }

        cout << low << endl;
    }
}