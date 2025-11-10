#include <bits/stdc++.h>
#define vec2d vector<vector<int>>
#define vec vector<int>
using namespace std;

void add_edge(int u, int v, vec2d &adj) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

void dfs1(int u, int p, vec2d &adj, vec &sub, vec &dist, int depth) {
    sub[u] = 1;
    dist[1] += depth; // distance of a node from root is the depth of the node
    for (int v: adj[u]) {
        if (v == p) continue;
        dfs1(v, u, adj, sub, dist, depth + 1);
        sub[u] += sub[v];
    }
}

void dfs2(int u, int p, int n, vec2d &adj, vec &sub, vec &dist) {
    for (int v: adj[u]) {
        if (v == p) continue;
        dist[v] = dist[u] - sub[v] + (n - sub[v]);
        dfs2(v, u, n, adj, sub, dist);
    }
}

vec get_sum_dist(vec2d &adj) {
    int n = adj.size();
    vec sub(n), dist(n);
    dfs1(1, 0, adj, sub, dist, 0);
    dfs2(1, 0, sub[1], adj, sub, dist);
    return dist;
}

int main() {
    int n;
    cin >> n;
    vec2d adj(n+1);
    for (int i = 0; i < n-1; i++) {
        int u, v;
        cin >> u >> v;
        add_edge(u, v, adj);
    }

    vec dist = get_sum_dist(adj);
    for (int i = 1; i <= n; i++) cout << dist[i] << " ";
    cout << endl;

    return 0;
}