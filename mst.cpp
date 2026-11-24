#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

bool compareEdges(Edge a, Edge b) {
    return a.w < b.w;
}

int findParent(int i, vector<int>& parent) {
    if (parent[i] == i) return i;
    return parent[i] = findParent(parent[i], parent);
}

void kruskalMST(int V, const vector<Edge>& edges) {
    vector<Edge> sortedEdges = edges;
    sort(sortedEdges.begin(), sortedEdges.end(), compareEdges);

    vector<int> parent(V);
    for (int i = 0; i < V; i++) parent[i] = i;

    int mstCost = 0;
    cout << "\n--- Kruskal's MST ---\n";
    for (const auto& e : sortedEdges) {
        int pu = findParent(e.u, parent);
        int pv = findParent(e.v, parent);
        if (pu != pv) {
            cout << e.u << " -- " << e.v << " (Weight: " << e.w << ")\n";
            mstCost += e.w;
            parent[pu] = pv;
        }
    }
    cout << "Total Cost (Kruskal): " << mstCost << "\n";
}

void primMST(int V, const vector<vector<int>>& adj) {
    const int INF = 1e9;
    vector<int> key(V, INF);
    vector<int> parent(V, -1);
    vector<bool> inMST(V, false);

    key[0] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1, minVal = INF;
        for (int v = 0; v < V; v++) {
            if (!inMST[v] && key[v] < minVal) {
                minVal = key[v];
                u = v;
            }
        }
        if (u == -1) break;
        inMST[u] = true;

        for (int v = 0; v < V; v++) {
            if (adj[u][v] > 0 && !inMST[v] && adj[u][v] < key[v]) {
                parent[v] = u;
                key[v] = adj[u][v];
            }
        }
    }

    int mstCost = 0;
    cout << "\n--- Prim's MST ---\n";
    for (int i = 1; i < V; i++) {
        if (parent[i] != -1) {
            cout << parent[i] << " -- " << i << " (Weight: " << adj[i][parent[i]] << ")\n";
            mstCost += adj[i][parent[i]];
        }
    }
    cout << "Total Cost (Prim): " << mstCost << "\n";
}

int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<vector<int>> adj(V, vector<int>(V, 0));
    vector<Edge> edges;

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
        if (adj[u][v] == 0 || w < adj[u][v]) {
            adj[u][v] = w;
            adj[v][u] = w;
        }
    }

    primMST(V, adj);
    kruskalMST(V, edges);
    return 0;
}