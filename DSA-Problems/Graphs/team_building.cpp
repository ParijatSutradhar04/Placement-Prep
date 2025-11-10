#include<bits/stdc++.h>
#define all(x) x.begin(), x.end()
using namespace std;

void add_edge(int u, int v, vector<vector<int>>& adj) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

bool sep_team(int u, int parent, vector<vector<int>>& adj, vector<int>& vis, vector<int>& team) {
    if (parent == 0) team[u] = 1;
    else if (team[parent] == 1) team[u] = 2;
    else team[u] = 1;
    vis[u] = 1;
    bool sep = true;
    for (auto v: adj[u]) {
        if(!vis[v]) sep = sep_team(v, u, adj, vis, team);
        else if (team[v] == team[u]) return false;
    }

    if (!sep && parent == 0) {
        team[u] = 2;
        vis[u]++;
        for (auto v: adj[u]) {
            if(vis[v] > 1) sep = sep_team(v, u, adj, vis, team);
            else if (team[v] == team[u]) return false;
        }
    }

    return sep;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n+1);
    vector<int> vis(n+1, false);
    vector<int> team(n+1, 0);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        add_edge(u, v, adj);
    }
    for (int u = 1; u <= n; u++) {
        if(!vis[u]) {
            if (!sep_team(u, -1, adj, vis, team)) {
                cout << "IMPOSSIBLE" <<endl;
                return 0;
            }
        }
    }

    for (int i = 1; i <= n; i++) cout << team[i];
    cout << endl;
    
    return 0;
}
