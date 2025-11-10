#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
using namespace std;

int cut(int n, int m) {
    vector<vector<int>> dp(n+1, vector<int>(m+1, INT_MAX));
    if (n == m) return 0;
    for (int i = 1; i <= min(n, m); i++) dp[i][i] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (i == j) continue;
            int min = INT_MAX;
            for (int k = 1; k <= i; k++) {
                if (dp[i-k][j] == INT_MAX && dp[k][j] == INT_MAX) continue;
                if (dp[i-k][j] + dp[k][j] < min) min = dp[k][j] + dp[i-k][j];
            }
            for (int k = 1; k <= j; k++) {
                if (dp[i][j-k] == INT_MAX && dp[i][k] == INT_MAX) continue;
                if (dp[i][k] + dp[i][j-k] < min) min = dp[i][k] + dp[i][j-k];
            }
            dp[i][j] = 1 + min;
        }
    }
    return dp[n][m];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    cout << cut(n, m) << endl;

    return 0;
}
