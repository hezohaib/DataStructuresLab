#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

const int N = 8;

char name(int i) { return 'A' + i; } // A..H -> 0..7

struct Edge
{
    int u, v, w;
};

// Edges exactly as given in the question
vector<Edge> edges = {
    {0, 1, 1}, {0, 2, 2}, {0, 3, 3}, {1, 3, 5}, {1, 7, 12}, {2, 3, 2}, {2, 4, 4}, {3, 4, 1}, {3, 5, 1}, {4, 6, 6}, {6, 7, 2}};

vector<pair<int, int>> undirected[N]; // used by DFS, BFS, Dijkstra
vector<int> directed[N];              // used by Kahn (u -> v as listed)

void buildGraphs()
{
    for (auto &e : edges)
    {
        undirected[e.u].push_back({e.v, e.w});
        undirected[e.v].push_back({e.u, e.w});
        directed[e.u].push_back(e.v);
    }

    // visit neighbours in alphabetical order
    for (int i = 0; i < N; i++)
    {
        sort(undirected[i].begin(), undirected[i].end());
        sort(directed[i].begin(), directed[i].end());
    }
}

// ---------------- DFS ----------------
void dfsUtil(int u, vector<bool> &vis)
{
    vis[u] = true;
    cout << name(u) << " ";
    for (auto &p : undirected[u])
        if (!vis[p.first])
            dfsUtil(p.first, vis);
}

void DFS(int src)
{
    vector<bool> vis(N, false);
    cout << "DFS from " << name(src) << ": ";
    dfsUtil(src, vis);
    cout << "\n";
}

// ---------------- BFS ----------------
void BFS(int src)
{
    vector<bool> vis(N, false);
    queue<int> q;
    vis[src] = true;
    q.push(src);
    cout << "BFS from " << name(src) << ": ";
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        cout << name(u) << " ";
        for (auto &p : undirected[u])
            if (!vis[p.first])
            {
                vis[p.first] = true;
                q.push(p.first);
            }
    }
    cout << "\n";
}

// ---------------- Dijkstra ----------------
void dijkstra(int src)
{
    vector<int> dist(N, INT_MAX), parent(N, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u])
            continue;
        for (auto &p : undirected[u])
        {
            int v = p.first, w = p.second;
            if (dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "Dijkstra shortest paths from " << name(src) << ":\n";
    for (int i = 0; i < N; i++)
    {
        cout << "  " << name(src) << " -> " << name(i)
             << " : dist = " << dist[i] << ", path = ";

        vector<int> path;
        for (int v = i; v != -1; v = parent[v])
            path.push_back(v);
        reverse(path.begin(), path.end());

        for (size_t k = 0; k < path.size(); k++)
            cout << name(path[k]) << (k + 1 < path.size() ? " -> " : "");
        cout << "\n";
    }
}

// ---------------- Kahn's Algorithm ----------------
void kahn()
{
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; u++)
        for (int v : directed[u])
            indeg[v]++;

    queue<int> q;
    for (int i = 0; i < N; i++)
        if (indeg[i] == 0)
            q.push(i);

    vector<int> order;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : directed[u])
            if (--indeg[v] == 0)
                q.push(v);
    }

    cout << "Kahn's Topological Sort: ";
    if ((int)order.size() != N)
        cout << "Cycle detected, no topological order!\n";
    else
    {
        for (int u : order)
            cout << name(u) << " ";
        cout << "\n";
    }
}

int main()
{
    buildGraphs();

    DFS(0);
    BFS(0);
    cout << "\n";

    dijkstra(0);
    cout << "\n";

    kahn();

    return 0;
}