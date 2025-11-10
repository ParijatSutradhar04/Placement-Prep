#include <bits/stdc++.h>
using namespace std;

class Graph {
public:
    int V;
    bool directed;
    vector<vector<pair<int, int>>> adj;  // {neighbor, weight}

    Graph(int V, bool directed = false) : V(V), directed(directed), adj(V) {}

    void addEdge(int u, int v, int w = 1) {
        adj[u].push_back({v, w});
        if (!directed) adj[v].push_back({u, w});
    }

    // ---------------- BFS ----------------
    vector<int> bfs(int s) {
        vector<int> visited(V, 0), order;
        queue<int> q;
        q.push(s);
        visited[s] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (auto [v, _] : adj[u]) {
                if (!visited[v]) {
                    visited[v] = 1;
                    q.push(v);
                }
            }
        }
        return order;
    }

    // ---------------- DFS (Recursive) ----------------
    void dfsUtil(int u, vector<int>& visited, vector<int>& order) {
        visited[u] = 1;
        order.push_back(u);
        for (auto [v, _] : adj[u])
            if (!visited[v]) dfsUtil(v, visited, order);
    }

    vector<int> dfs(int s) {
        vector<int> visited(V, 0), order;
        dfsUtil(s, visited, order);
        return order;
    }

    // ---------------- DFS (Iterative) ----------------
    vector<int> dfsIterative(int s) {
        vector<int> visited(V, 0), order;
        stack<int> st;
        st.push(s);
        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (visited[u]) continue;
            visited[u] = 1;
            order.push_back(u);
            for (auto [v, _] : adj[u]) 
                if (!visited[v]) st.push(v);
        }
        return order;
    }

    // ---------------- Topological Sort: Kahn's Algorithm ----------------
    vector<int> topoSort() {
        vector<int> indeg(V, 0);
        for (auto& u : adj)
            for (auto [v, _] : u)
                indeg[v]++;

        queue<int> q;
        for (int i = 0; i < V; i++)
            if (indeg[i] == 0) q.push(i);

        vector<int> order;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (auto [v, _] : adj[u])
                if (--indeg[v] == 0)
                    q.push(v);
        } // If all vertices are not processed - not a DAG
        return order;
    }

    // ---------------- Cycle Detection ----------------
    bool isCyclicDirectedUtil(int u, vector<int>& vis, vector<int>& rec) {
        vis[u] = rec[u] = 1;
        for (auto [v, _] : adj[u]) {
            if (!vis[v] && isCyclicDirectedUtil(v, vis, rec)) return true;
            else if (rec[v]) return true;
        }
        rec[u] = 0;
        return false;
    }

    bool isCyclicDirected() {
        vector<int> vis(V, 0), rec(V, 0);
        for (int i = 0; i < V; i++)
            if (!vis[i] && isCyclicDirectedUtil(i, vis, rec))
                return true;
        return false;
    }

    bool isCyclicUndirectedUtil(int u, int parent, vector<int>& vis) {
        vis[u] = 1;
        for (auto [v, _] : adj[u]) {
            if (!vis[v]) {
                if (isCyclicUndirectedUtil(v, u, vis)) return true;
            } else if (v != parent) return true;
        }
        return false;
    }

    bool isCyclicUndirected() {
        vector<int> vis(V, 0);
        for (int i = 0; i < V; i++)
            if (!vis[i] && isCyclicUndirectedUtil(i, -1, vis))
                return true;
        return false;
    }

    // ---------------- Shortest Path (Unweighted) ----------------
    vector<int> shortestPathUnweighted(int s) {
        vector<int> dist(V, INT_MAX);
        queue<int> q;
        q.push(s);
        dist[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto [v, _] : adj[u]) {
                if (dist[v] == INT_MAX) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        return dist;
    }

    // ---------------- Dijkstra’s Algorithm ----------------
    vector<int> dijkstra(int s) {
        vector<int> dist(V, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.push({0, s});
        dist[s] = 0;

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (auto [v, w] : adj[u]) {
                if (dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }
        return dist;
    }

    // ---------------- Bellman-Ford ----------------
    vector<int> bellmanFord(int s) {
        vector<int> dist(V, INT_MAX);
        dist[s] = 0;
        for (int i = 0; i < V - 1; i++) {
            for (int u = 0; u < V; u++) {
                for (auto [v, w] : adj[u]) {
                    if (dist[u] != INT_MAX && dist[v] > dist[u] + w)
                        dist[v] = dist[u] + w;
                }
            }
        }
        // Check for negative cycle
        for (int u = 0; u < V; u++) {
            if (dist[u] == INT_MAX) continue;
            for (auto [v, w] : adj[u]) {
                if (dist[v] > dist[u] + w) {
                    cout << "Graph contains negative weight cycle!\n";
                    return {};  // Return empty vector
                }
            }
        }
        return dist;
    }

    // ---------------- Floyd-Warshall ----------------
    vector<vector<int>> floydWarshall() {
        vector<vector<int>> dist(V, vector<int>(V, INT_MAX));
        for (int i = 0; i < V; i++) dist[i][i] = 0;
        for (int u = 0; u < V; u++)
            for (auto [v, w] : adj[u])
                dist[u][v] = min(dist[u][v], w);

        for (int k = 0; k < V; k++)
            for (int i = 0; i < V; i++)
                for (int j = 0; j < V; j++)
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        return dist;
    }

    // ---------------- Disjoint Set Union (DSU) ----------------
    struct DSU {
        vector<int> parent, rank;
        DSU(int n): parent(n), rank(n, 0) { iota(parent.begin(), parent.end(), 0); }

        int find(int x) {
            return parent[x] == x ? x : parent[x] = find(parent[x]);
        }

        bool unite(int x, int y) {
            x = find(x); y = find(y);
            if (x == y) return false;
            if (rank[x] < rank[y]) swap(x, y);
            parent[y] = x;
            if (rank[x] == rank[y]) rank[x]++;
            return true;
        }
    };

    // ---------------- Kruskal’s MST ----------------
    vector<tuple<int, int, int>> kruskal() {
        vector<tuple<int, int, int>> edges;
        for (int u = 0; u < V; u++)
            for (auto [v, w] : adj[u])
                if (directed || u < v) edges.emplace_back(w, u, v);

        sort(edges.begin(), edges.end());
        DSU dsu(V);
        vector<tuple<int, int, int>> mst;
        for (auto [w, u, v] : edges)
            if (dsu.unite(u, v))
                mst.push_back({u, v, w});
        return mst;
    }

    // ---------------- Prim's Algorithm ----------------
    // Assumes undirected weighted graph stored in adj: vector<vector<pair<int,int>>> adj;
    // Returns vector<tuple<int,int,int>> of edges (u, v, w) in the MST
    vector<tuple<int,int,int>> primMST(int start = 0) {
        vector<bool> inMST(V, false);
        vector<int> dist(V, INT_MAX), parent(V, -1);

        // min-heap of (weight, node)
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [w, u] = pq.top(); pq.pop();
            if (inMST[u]) continue;
            inMST[u] = true;

            for (auto [v, wt] : adj[u]) {
                if (!inMST[v] && wt < dist[v]) {
                    dist[v] = wt;
                    parent[v] = u;
                    pq.push({wt, v});
                }
            }
        }

        vector<tuple<int,int,int>> mst;
        for (int v = 0; v < V; v++) {
            if (v != start && parent[v] != -1) {
                mst.emplace_back(parent[v], v, dist[v]);
            }
        }
        return mst;
    }

    // ---------------- Borůvka’s Algorithm ----------------
    vector<tuple<int,int,int>> boruvkaMST() {
        // DSU setup
        vector<int> parent(V);
        iota(parent.begin(), parent.end(), 0);
        function<int(int)> findp = [&](int x) {
            return parent[x] == x ? x : parent[x] = findp(parent[x]);
        };
        auto unite = [&](int a, int b) {
            a = findp(a); b = findp(b);
            if (a != b) parent[a] = b;
        };

        vector<tuple<int,int,int>> mst;
        int numComps = V;

        while (numComps > 1) {
            vector<tuple<int,int,int,bool>> cheapest(V, {-1, -1, INT_MAX, false});

            // find cheapest edge out of each component
            for (int u = 0; u < V; u++) {
                int cu = findp(u);
                for (auto [v, w] : adj[u]) {
                    int cv = findp(v);
                    if (cu == cv) continue;
                    // consider edge u–v with weight w
                    auto &[cu_u, cu_v, cu_w, cu_valid] = cheapest[cu];
                    if (!cu_valid || w < cu_w) {
                        cheapest[cu] = {u, v, w, true};
                    }
                }
            }

            // add cheapest edges (one per component) to MST
            for (int i = 0; i < V; i++) {
                auto [u, v, w, valid] = cheapest[i];
                if (valid) {
                    int cu = findp(u), cv = findp(v);
                    if (cu != cv) {
                        unite(cu, cv);
                        mst.emplace_back(u, v, w);
                        numComps--;
                    }
                }
            }
            // if no merges happened, break (graph disconnected)
        }

        return mst;
    }

    // ---------------- Tarjan’s Algorithm: SCC ----------------
    void SCCUtil(int u, int& time, vector<int>& disc, vector<int>& low,
                 stack<int>& st, vector<bool>& inStack) {
        disc[u] = low[u] = ++time;
        st.push(u); inStack[u] = true;
        for (auto [v, _] : adj[u]) {
            if (disc[v] == -1) {
                SCCUtil(v, time, disc, low, st, inStack);
                low[u] = min(low[u], low[v]);
            } else if (inStack[v])
                low[u] = min(low[u], disc[v]);
        }
        if (low[u] == disc[u]) {
            cout << "SCC: ";
            while (true) {
                int v = st.top(); st.pop();
                inStack[v] = false;
                cout << v << " ";
                if (v == u) break;
            }
            cout << "\n";
        }
    }

    void tarjanSCC() {
        vector<int> disc(V, -1), low(V, -1);
        vector<bool> inStack(V, false);
        stack<int> st;
        int time = 0;
        for (int i = 0; i < V; i++)
            if (disc[i] == -1)
                SCCUtil(i, time, disc, low, st, inStack);
    }

    // ---------------- Kosaraju Algorithm: SCC ------------------
    void dfs1(int u, vector<vector<int>>& adj, vector<bool>& visited, stack<int>& st) {
        visited[u] = true;
        for (int v : adj[u])
            if (!visited[v]) dfs1(v, adj, visited, st);
        st.push(u);
    }

    void dfs2(int u, vector<vector<int>>& rev, vector<bool>& visited, vector<int>& component) {
        visited[u] = true;
        component.push_back(u);
        for (int v : rev[u])
            if (!visited[v]) dfs2(v, rev, visited, component);
    }

    void kosaraju(int V, vector<vector<int>>& adj) {
        stack<int> st;
        vector<bool> visited(V, false);

        // Step 1: Fill stack with finish order
        for (int i = 0; i < V; i++)
            if (!visited[i]) dfs1(i, adj, visited, st);

        // Step 2: Reverse graph
        vector<vector<int>> rev(V);
        for (int u = 0; u < V; u++)
            for (int v : adj[u])
                rev[v].push_back(u);

        // Step 3: DFS on reversed graph in stack order
        fill(visited.begin(), visited.end(), false);
        while (!st.empty()) {
            int u = st.top(); st.pop();
            if (!visited[u]) {
                vector<int> component;
                dfs2(u, rev, visited, component);
                cout << "SCC: ";
                for (int x : component) cout << x << " ";
                cout << "\n";
            }
        }
    }


    // ---------------- Print Graph ----------------
    void printGraph() {
        for (int u = 0; u < V; u++) {
            cout << u << " -> ";
            for (auto [v, w] : adj[u]) cout << "(" << v << "," << w << ") ";
            cout << "\n";
        }
    }
};

// ---------------- Example Usage ----------------
int main() {
    Graph g(6, true);
    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 3, 6);
    g.addEdge(1, 2, 2);
    g.addEdge(2, 4, 4);
    g.addEdge(2, 5, 2);
    g.addEdge(2, 3, 7);
    g.addEdge(3, 4, -1);
    g.addEdge(4, 5, -2);

    cout << "BFS: ";
    for (int x : g.bfs(0)) cout << x << " ";
    cout << "\nDFS: ";
    for (int x : g.dfs(0)) cout << x << " ";
    cout << "\nTopological Sort: ";
    for (int x : g.topoSort()) cout << x << " ";

    cout << "\n\nKruskal MST:\n";
    for (auto [u, v, w] : g.kruskal())
        cout << u << " - " << v << " (" << w << ")\n";

    cout << "\nStrongly Connected Components:\n";
    g.tarjanSCC();

    return 0;
}
