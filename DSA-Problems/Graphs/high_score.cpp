#include<bits/stdc++.h>
#define all(x) x.begin(), x.end()
#define vec2d vector<vector<pair<int, int>>>
#define vec vector<pair<int, int>>
using namespace std;

void add_edge(int u, int v, int score, vec2d &adj) {
    adj[u].emplace_back(v, score);
}

void print(vector<int> x) {
    for (auto i: x) cout << i << " ";
    cout << endl;
}

int bellman_ford(int s, int d, vec2d &adj) {
    int min_score = -1e5;
    int n = adj.size();
    vector<int> score(n, min_score);
    score[s] = 0;
    for (int i = 1; i < n-1; i++) {
        for (int u = 1; u < n; u++) {
            if (score[u] == min_score) continue;
            for (auto v: adj[u]) {
                if (score[v.first] < score[u] + v.second) score[v.first] = score[u] + v.second;
            }
        }
        print(score);
    }
    for (int u = 1; u < n; u++) {
        for (auto v: adj[u]) {
            if (score[v.first] < score[u] + v.second) {
                print(score);
                return -1;
            }
        }
    }
    
    return score[d];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vec2d adj(n+1);
    for (int i = 0; i < m; i++) {
        int u, v, score;
        cin >> u >> v >> score;
        add_edge(u, v, score, adj);
    }
    int score = bellman_ford(1, n, adj);
    cout << score <<endl;
    return 0;
}
