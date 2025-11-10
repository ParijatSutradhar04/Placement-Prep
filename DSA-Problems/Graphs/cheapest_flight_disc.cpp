#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(), x.end()
using namespace std;

void add_edge(int u, int v, ll w, vector<vector<pair<int, ll>>> &adj) {
    adj[u].emplace_back(v, w);
}

ll cheapest(int s, int d, vector<vector<pair<int, ll>>> &adj) {
    int n = adj.size();
    vector<vector<ll>> cost(n, vector<ll>(2, INT_MAX));
    priority_queue<array<ll, 3>, vector<array<ll, 3>>, greater<>> pq; // {cost, node, used_token_flag}
    cost[s][0] = 0;
    pq.push({0, s, 0});
    while(!pq.empty()) {
        array<ll, 3> t = pq.top();
        ll d = t[0];
        int u = t[1];
        int used = t[2];
        pq.pop();
        if (d > cost[u][used]) continue;
        for (pair<int, ll> vw: adj[u]) {
            int v = vw.first;
            ll w = vw.second;
            if (cost[v][used] > d + w) {
                cost[v][used] = d + w;
                pq.push({cost[v][used], v, used});
            }
            if (!used && cost[v][1] > d + w / 2) {
                cost[v][1] = d + w / 2;
                pq.push({cost[v][1], v, 1});
            }
        }
    }
    return min(cost[d][0], cost[d][1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, ll>>> adj(n+1);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        add_edge(u, v, w, adj);
    }

    cout << cheapest(1, n, adj) << endl;

    return 0;
}
