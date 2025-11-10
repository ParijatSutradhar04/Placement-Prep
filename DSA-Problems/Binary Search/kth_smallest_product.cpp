#include <bits/stdc++.h>
#define all(x) x.begin(), x.end()
using namespace std;

int check(int x, vector<int> &a, vector<int> &b) {
    int count = 0;
    for (int i: a) {
        if (i == 0 && x >= 0) count += b.size();
        else if (i > 0) count += upper_bound(all(b), x / i) - b.begin();
        else if (i < 0) count += b.end() - lower_bound(all(b), ceil((double)x / i));
    }
    return count;
}

int kth_smallest(int k, vector<int> &a, vector<int> &b) {
    int m = a.size(), n = b.size();
    vector<int> cand = {a[0] * b[0], a[0] * b[n-1], a[m-1] * b[0], a[m-1] * b[n-1]};
    int low = *min_element(all(cand)), high = *max_element(all(cand));
    while (low <= high) {
        int mid = (low + high) / 2;
        if (check(mid, a, b) >= k) {
            high = mid - 1;
        }
        else low = mid + 1;
    }
    return low;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int m, n, k;
        cin >> m >> n >> k;
        vector<int> a(m);
        vector<int> b(n);
        for (int i = 0; i < m; i++) cin >> a[i];
        for (int i = 0; i < n; i++) cin >> b[i];
        cout << kth_smallest(k, a, b) << endl;
    }
    return 0;
}