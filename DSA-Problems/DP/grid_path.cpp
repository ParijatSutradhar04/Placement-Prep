#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
#define mod 1000000007
using namespace std;

int count_path(vector<vector<char>> &grid) {
    int n = grid.size();
    vector<vector<ll>> path(n, vector<ll>(n, 0));
    path[0][0] = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '*') continue;
            if (i > 0 && path[i-1][j] > 0) path[i][j] += path[i-1][j];
            if (j > 0 && path[i][j-1] > 0) path[i][j] += path[i][j-1];
        }
    }
    return path[n-1][n-1] % mod;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<vector<char>> grid(n, vector<char>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cin >> grid[i][j];
    }    

    cout << count_path(grid);

    return 0;
}
