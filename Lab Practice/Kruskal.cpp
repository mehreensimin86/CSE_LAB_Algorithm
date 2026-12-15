

#include <iostream>
#include <algorithm>
using namespace std;

struct Edge
{
    int u, v, w;
};

bool compare(Edge a, Edge b)
{
    return a.w < b.w;
}

int parent[100];

int findParent(int x)
{
    if (parent[x] == x)
        return x;

    return parent[x] = findParent(parent[x]);
}

void unionSet(int u, int v)
{
    int pu = findParent(u);
    int pv = findParent(v);

    parent[pu] = pv;
}

void kruskal(Edge edges[], int V, int E)
{
    // Initialize parent
    for (int i = 0; i < V; i++)
    {
        parent[i] = i;
    }

    // Sort edges by weight
    sort(edges, edges + E, compare);

    int totalCost = 0;
    int count = 0;

    cout << "Minimum Spanning Tree:\n";

    for (int i = 0; i < E; i++)
    {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        if (findParent(u) != findParent(v))
        {
            cout << u << " - " << v
                 << " : " << w << endl;

            unionSet(u, v);

            totalCost += w;
            count++;

            if (count == V - 1)
                break;
        }
    }

    if (count != V - 1)
    {
        cout << "MST does not exist" << endl;
        return;
    }

    cout << "Total Minimum Cost = "
         << totalCost << endl;
}

int main()
{
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    Edge edges[100];

    cout << "Enter edges (u v weight):\n";

    for (int i = 0; i < E; i++)
    {
        cin >> edges[i].u
            >> edges[i].v
            >> edges[i].w;
    }

    kruskal(edges, V, E);

    return 0;
}
