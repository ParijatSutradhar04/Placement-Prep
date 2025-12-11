#include<bits/stdc++.h>
using namespace std;

bool check(vector<int> arr, int k, int x) {
    int count = 0, n = arr.size();
    for (int i = 0; i < x; i++) {
        if (!arr[i]) count++;
    }
    if (count <= k) return true;
    for (int i = 1; i <= n-x; i++) {
        if (!arr[i-1]) count--;
        if (!arr[i+x-1]) count++;
        if (count <= k) return true;
    }
    return false;
}

int long_conse_one(vector<int> arr, int k) {
    int low = 0, high = arr.size(), ans = low;
    while(low <= high) {
        int mid = (low + high) / 2;
        if (check(arr, k, mid)) {
            ans = mid;
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }
    return ans;
}

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n, k;
        cin >> n >> k;
        vector<int> arr(n);
        for (int i = 0; i < n; i++) cin >> arr[i];
        cout << long_conse_one(arr, k) << endl;
    }
}