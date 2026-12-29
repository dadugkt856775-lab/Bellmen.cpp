#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, weight;
};

bool compare(Edge a, Edge b) {
    return a.weight < b.weight;
}

int findParent(vector<int>& parent, int x) {
    if (parent[x] != x)
        parent[x] = findParent(parent, parent[x]);

    return parent[x];
}

void unite(vector<int>& parent,
           vector<int>& rank, int a, int b) {

    a = findParent(parent, a);
    b = findParent(parent, b);

    if (a == b)
        return;

    if (rank[a] < rank[b])
        parent[a] = b;
    else if (rank[a] > rank[b])
        parent[b] = a;
    else {
        parent[b] = a;
        rank[a]++;
    }
}

int main() {

    int V = 4;

    vector<Edge> edges = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };

    sort(edges.begin(), edges.end(), compare);

    vector<int> parent(V), rank(V, 0);

    for (int i = 0; i < V; i++)
        parent[i] = i;

    int totalWeight = 0;
    int count = 0;

    cout << "Minimum Spanning Tree:\n";

    for (auto e : edges) {

        if (findParent(parent, e.u) !=
            findParent(parent, e.v)) {

            cout << e.u << " - "
                 << e.v << " : "
                 << e.weight << endl;

            totalWeight += e.weight;

            unite(parent, rank, e.u, e.v);

            count++;

            if (count == V - 1)
                break;
        }
    }

    if (count != V - 1)
        cout << "Graph is disconnected\n";
    else
        cout << "Total Minimum Cost = "
             << totalWeight << endl;

    return 0;
}
