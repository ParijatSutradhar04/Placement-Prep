#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
#define mod 1000000007
#define INF 1e18
using namespace std;

string lexico_short(vector<vector<char>> &grid) {
    int n = grid.size();
    vector<string> dp(n, "");
    dp[0] += grid[0][0];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) continue;
            if (i == 0) dp[j] = dp[j-1] + grid[i][j];
            else if (j == 0) dp[j] = dp[j] + grid[i][j];
            else if (dp[j] < dp[j-1]) dp[j] = dp[j] + grid[i][j];
            else dp[j] = dp[j-1] + grid[i][j];
        }
    }
    return dp[n-1];
}

// Greedy BFS
string lexico_short_optimal(vector<vector<char>> &grid) {
    int n = grid.size();
    queue<pair<int, int>> q;
    vector<vector<bool>> visited(n, vector<bool>(n, false));
    string ans = "";
    int dx[2] = {0, 1};
    int dy[2] = {1, 0};
    q.push({0, 0});
    visited[0][0] = true;
    ans += grid[0][0];
    while(!q.empty()) {
        char min_char = 'Z' + 1;
        set<pair<int, int>> next_cell;
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            pair<int, int> xy = q.front();
            q.pop();
            int x = xy.first, y = xy.second;
            for (int i = 0; i < 2; i++) {
                int nx = x + dx[i], ny = y + dy[i];
                if (nx >= n || ny >= n || visited[nx][ny]) continue;
                char c = grid[nx][ny];
                if (c < min_char) {
                    min_char = c;
                    next_cell.clear();
                    next_cell.insert({nx, ny});
                }
                else if (c == min_char) next_cell.insert({nx, ny});
            }
        }
        if (next_cell.empty()) break;
        ans += min_char;
        for (auto p: next_cell) {
            q.push(p);
            visited[p.first][p.second] = true;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n; 
    cin >> n;
    vector<vector<char>> grid(n, vector<char>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }
    
    cout << lexico_short(grid) << endl;
    cout << lexico_short_optimal(grid) << endl;

    return 0;
}
