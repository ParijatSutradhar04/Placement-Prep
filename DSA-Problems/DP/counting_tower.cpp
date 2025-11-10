#include<iostream>
#include<vector>
#define ll long long
#define mod 1000000007
using namespace std;

int count_tower(int n) {
    vector<vector<ll>> dp(n+1, vector<ll>(2, 0)); 
    // dp[i][0]: ith row has 2 column config
    // dp[i][1]: ith row has 1 column config (width 2)
    dp[1][0] = dp[1][1] = 1;
    for (int i = 2; i <= n; i++) {
        dp[i][0] = (dp[i-1][1] // Stop the incoming single column config and start 2 column config
                    + 4 * dp[i-1][0]) % mod; // Stop the incoming 2 column config and start 2 new, allow the left column to continue, allow the right column to continue and allow both the column to continue
        dp[i][1] = (2 * dp[i-1][1] // Stop the incoming single column config and start a new single column config, continue the incoming single column config
                    + dp[i-1][0]) % mod; // Stop the incoming 2 column config and start a single column config
    }
    return (dp[n][0] + dp[n][1]) % mod;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t, n;
    cin >> t;
    while(t--) {
        cin >> n;
        cout << count_tower(n) << endl;
    }
    return 0;
}