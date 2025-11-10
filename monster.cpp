#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
#define mod 1000000007
using namespace std;

bool compare(pair<int, int> &a, pair<int, int> &b) {
    return ((a.first - a.second) > (b.first - b.second));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while(t--) {
        int n;
        cin >> n;
        vector<pair<int, int>> monster(n);
        for (int i = 0; i < n; i++) {
            cin >> monster[i].first >> monster[i].second;
        }
        sort(all(monster), compare);

        ll res = 0, curr = 0;
        for (int i = 0; i < n; i++) {
            res += max(0LL, monster[i].first - curr);
            curr = max(1LL * monster[i].first, curr);
            curr -= monster[i].second;
        }
        cout << res << endl;
    }

    return 0;
}
