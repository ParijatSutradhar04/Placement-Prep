#include<bits/stdc++.h>
using namespace std;

bool check(int mid, int t, vector<int> &times) {
    int count = 0;
    for (int time: times) {
        count += mid / time;
        if (count >= t) return true;
    }
    return false;
}

int min_time(int t, vector<int> &times) {
    int n = times.size();
    int low = times[0], high = t * times[n-1];
    int ans = 0;
    while (low <= high) {
        int mid = (high + low) / 2;
        if (check(mid, t, times)) {
            ans = mid;
            high = mid - 1;
        }
        else low = mid + 1;
    }
    return ans;
}

int main () {
    int n, t;
    cin >> n >> t;
    vector<int> times(n);
    for (int i = 0; i < n; i++) cin >> times[i];
    cout << min_time(t, times) << endl;

    return 0;
}