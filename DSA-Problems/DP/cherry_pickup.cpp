#include<bits/stdc++.h>
using namespace std;

int cherryPickup(vector<vector<int>>& grid) {
    int n = grid.size();
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(n, INT_MIN)));
    for (int r1 = 0; r1 < n; r1++) {
        for (int c1 = 0; c1 < n; c1++) {
            for (int r2 = 0; r2 < n; r2++) {
                int c2 = r1 + c1 - r2;
                if (c2 < 0 || c2 >= n) continue;
                if (grid[r1][c1] == -1|| grid[r2][c2] == -1) continue;
                int ans = grid[r1][c1];
                if (r1 != r2 || c1 != c2) ans += grid[r2][c2];
                vector<int> prev_ans;
                if (r1 > 0 && c2 > 0) prev_ans.push_back(dp[r1-1][c1][r2]);
                if (r1 > 0 && r2 > 0) prev_ans.push_back(dp[r1-1][c1][r2-1]);
                if (c1 > 0 && c2 > 0) prev_ans.push_back(dp[r1][c1-1][r2]);
                if (c1 > 0 && r2 > 0) prev_ans.push_back(dp[r1][c1-1][r2-1]);
                if (prev_ans.size() > 0) ans += *max_element(prev_ans.begin(), prev_ans.end());
                dp[r1][c1][r2] = max(dp[r1][c1][r2], ans);
            }
        }
    }
    return max(0, dp[n-1][n-1][n-1]);
}
 
int main(){
    int n;
    cout << "Enter n: ";
    cin >> n;
    vector<vector<int>> matrix(n, vector<int>(n));
    cout << "Size: " << matrix.size() << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x;
            cin >> x;
            matrix[i][j] = x;
        }
    }

    cout << "Maximum cherries: " << cherryPickup(matrix) << endl;

    return 0;
}
