#include<bits/stdc++.h>
using namespace std;

int cherryPickup(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(m, vector<int>(m, INT_MIN)));
    dp[0][0][m-1] = grid[0][0] + grid[0][m-1];
    for (int r = 1; r < n; r++) {
        for (int c1 = 0; c1 < m; c1++) {
            for (int c2 = 0; c2 < m; c2++) {
                int ans = grid[r][c1];
                if (c1 != c2) ans += grid[r][c2];
                int prev_max = INT_MIN;
                for (int i = c1-1; i <= c1+1; i++) {
                    for(int j = c2-1; j <= c2+1; j++) {
                        if (i < 0 || i >= m || j < 0 || j >= m) continue;
                        if (dp[r-1][i][j] > prev_max) prev_max = dp[r-1][i][j];
                    }
                }
                dp[r][c1][c2] = max(dp[r][c1][c2], ans + prev_max);
            }
        }
    }
    
    int maxim = 0;
    for (const auto& row: dp[n-1]) {
        maxim = max(maxim, *max_element(row.begin(), row.end()));
    }
    return maxim;
}
 
int main(){
    
    return 0;
}
