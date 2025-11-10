#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
#define mod 1000000007
using namespace std;

bool find_path(int A_x, int A_y, int B_x, int B_y, vector<vector<char>>& grid, vector<char>& path) {
    int n = grid.size(), m = grid[0].size();
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    queue<pair<int, int>> q;
    vector<vector<pair<int, pair<int, int>>>> dist(n, vector<pair<int, pair<int, int>>>(m, {INT_MAX, {-1, -1}}));
    q.push({A_x, A_y});
    dist[A_x][A_y] = {0, {A_x, A_y}};
    while(!q.empty()) {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        for (int i = 0; i < 4; i++){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (grid[nx][ny] != '#' && dist[nx][ny].first == INT_MAX) {
                dist[nx][ny] = {dist[x][y].first + 1, {x, y}};
                q.push({nx, ny}); 
            }
        }
    }
    if (dist[B_x][B_y].first == INT_MAX) return false;
    int i = B_x, j = B_y;
    while (i != A_x || j != A_y) {
        int px = dist[i][j].second.first;
        int py = dist[i][j].second.second; 
        int px_ref = px - i, py_ref = py - j;
        if (px_ref == 1) path.push_back('U');
        else if (px_ref == -1) path.push_back('D');
        else if (py_ref == 1) path.push_back('L');
        else if (py_ref == -1) path.push_back('R');
        i = px;
        j = py;
    }
    reverse(all(path));
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m, A_x = -1, A_y = -1, B_x = -1, B_y = -1;  // Initialize to prevent undefined behavior
    cin >> n >> m;
    vector<vector<char>> grid(n, vector<char>(m));
    vector<char> path;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 'A') {
                A_x = i; A_y = j;
            }
            else if (grid[i][j] == 'B') {
                B_x = i; B_y = j;
            }
        }
    }
    if (!find_path(A_x, A_y, B_x, B_y, grid, path)) {
        cout << "NO" << endl;
    }
    else {
        cout << "YES" << endl;
        cout << path.size() << endl;
        for (auto i: path) cout << i;
        cout << endl;
    }
    return 0;
}
