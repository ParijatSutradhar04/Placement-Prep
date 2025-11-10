#include<bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define vec2d vector<vector<int>>
#define vec vector<int>
#define vecP vector<pair<int, pair<int, int>>>
using namespace std;

vector<vecP> shortest_path(pair<int, int> s, vector<vector<char>> &grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vecP> dist(n, vecP(m, {INT_MAX, {-1, -1}}));
    queue<pair<int, int>> q;
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    dist[s.first][s.second] = {0, {-1, -1}};
    q.push(s);
    while (!q.empty()) {
        auto u = q.front();
        q.pop();
        int x = u.first, y = u.second;
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (grid[nx][ny] != '#' && dist[nx][ny].first == INT_MAX) {
                dist[nx][ny] = {dist[x][y].first + 1, {x, y}};
                q.push({nx, ny}); 
            }
        }
    }
    return dist;
}

vector<char> retrace_path(pair<int, int> u, pair<int, int> v, vector<vecP> dist) {
    vector<char> path;
    while (v != u) {
        pair<int, int> parent = dist[v.first][v.second].second;
        if (parent.first + 1 == v.first) path.push_back('D');
        else if (parent.first - 1 == v.first) path.push_back('U');
        else if (parent.second + 1 == v.second) path.push_back('R');
        else if (parent.second - 1 == v.second) path.push_back('L');
        v = parent;
    }
    reverse(all(path));
    return path;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<vector<char>> grid(n, vector<char>(m));
    vector<pair<int, int>> monsters, boundary;
    pair<int, int> a;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
            if (grid[i][j] == 'A') a = {i, j};
            else if (grid[i][j] == 'M') monsters.emplace_back(i, j);
            if (i == 0 || j == 0 || i == n-1 || j == m-1) boundary.emplace_back(i, j);
        }
    } 
    vector<vecP> distA = shortest_path(a, grid);
    vector<vector<vecP>> dist_monst;
    for (auto monst: monsters) {
        dist_monst.push_back(shortest_path(monst, grid));
    }

    pair<int, int> esc = {-1, -1};
    for (auto pt: boundary) {
        int x = pt.first, y = pt.second;
        if (grid[x][y] == '#' || distA[x][y].first == INT_MAX) continue;  // Can't reach or is wall
        
        bool safe = true;
        for (auto& dist: dist_monst) {
            if (distA[x][y].first >= dist[x][y].first) {
                safe = false;
                break;
            }
        }
        if (safe) {
            esc = pt;
            break; 
        }
    }
    
    if (esc == make_pair(-1, -1)) cout << "NO" << endl;
    else {
        cout << "YES" << endl;
        vector<char> path = retrace_path(a, esc, distA);
        cout << path.size() << endl;
        for (auto i: path) cout << i;
        cout << endl;
    }

    return 0;
}
