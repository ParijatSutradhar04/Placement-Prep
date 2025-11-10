#include<iostream>
#include<vector>
#define ll long long
#define mod 1000000007
using namespace std;


int num_arr(int m, vector<int> &arr) {
    int n = arr.size();
    vector<vector<ll>> dp(n, vector<ll>(m+1, 0));
    for (int i = 0; i < n; i++) {
        if (i == 0) {
            if (arr[i] == 0) fill(dp[0].begin(), dp[0].end(), 1);
            else {
                dp[0][arr[i]] = 1;
            }
            continue;
        }
        if (arr[i] != 0) {
            dp[i][arr[i]] = dp[i-1][arr[i]];
            if (arr[i] - 1 > 0) dp[i][arr[i]] += dp[i-1][arr[i] - 1];
            if (arr[i] + 1 <= m) dp[i][arr[i]] += dp[i-1][arr[i] + 1];
            continue;
        }
        for (int j = 1; j <= m; j++) {
            dp[i][j] = dp[i-1][j];
            if (j - 1 > 0) dp[i][j] += dp[i-1][j-1];
            if (j + 1 <= m) dp[i][j] += dp[i-1][j+1];
        }
    }
    return dp[n-1][arr[n-1]] % mod;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << num_arr(m, arr) << endl;
}