#include <bits/stdc++.h>
using namespace std;

int maxTreasureRoute(vector<int> parent, vector<int> gold) {
    int n = parent.size();
    if (n == 0) return 0;
    vector<vector<int>> adj(n);
    int root = 0;
    for (int i = 0; i < n; ++i) {
        if (parent[i] == -1) {
            root = i;                      // just in case, find the actual root
        } else {
            int p = parent[i];
            adj[p].push_back(i);
            adj[i].push_back(p);
        }
    }
    vector<int> order;
    order.reserve(n);
    vector<int> par(n, -1);

    stack<int> st;
    st.push(root);
    par[root] = -1;

    while (!st.empty()) {
        int u = st.top();
        st.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            if (v == par[u]) continue;
            par[v] = u;
            st.push(v);
        }
    }
    vector<long long> bestDown(n, 0);
    long long ans = LLONG_MIN;
    for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
        int u = order[idx];
        long long best1 = 0, best2 = 0;     // top two child contributions (>= 0)
        for (int v : adj[u]) {
            if (v == par[u]) continue;
            long long val = bestDown[v];
            if (val > best1) {
                best2 = best1;
                best1 = val;
            } else if (val > best2) {
                best2 = val;
            }
        }
        long long gu = (long long)gold[u];
        bestDown[u] = gu + max(0LL, best1);
        long long cand = gu + max(0LL, best1) + max(0LL, best2);
        if (cand > ans) ans = cand;
    }

    return (int)ans;   // platform expects int
}
