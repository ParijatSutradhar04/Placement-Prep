#include<bits/stdc++.h>
using namespace std;

bool check(int x, int k, vector<int> arr) {
    unordered_map<int, int> mp;
    for (int i: arr) mp[i]++;
    int sum = 0;
    for (auto &i: mp) {
        // cout << "**" << x << i.first << i.second << endl;
        sum += min(x, i.second);
    }
    return sum >= k * x;
}

int max_bucket(vector<int> arr, int k) {
    int low = 0, high = arr.size(), ans = low;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (check(mid, k, arr)) {
            ans = mid;
            low = mid + 1;
        }
        else high = mid - 1;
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
        for(int i = 0; i < n; i++) cin >> arr[i];
        cout << max_bucket(arr, k) << endl;
    }
}