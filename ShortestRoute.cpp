#include "ShortestRoute.h"
#include <iostream>
using namespace std;

// ==== DIJKSTRA'S SHORTEST PATH ALGORITHM ====
void ShortestRoute::findShortestPath(const CityNetwork &network, const string &src, const string &dest)
{
    int srcIdx = network.getIndex(src);
    int destIdx = network.getIndex(dest);

    if (srcIdx == -1 || destIdx == -1)
    {
        cout << " Invalid source or destination location!" << endl;
        return;
    }

    if (srcIdx == destIdx)
    {
        cout << "\n--- Shortest Delivery Route ---" << endl;
        cout << " Path     : " << src << endl;
        cout << " Distance : 0 km" << endl;
        return;
    }

    int n = network.getLocationCount();
    const int INF = 1000000000;

    int *dist = new int[n];
    int *parent = new int[n];
    bool *visited = new bool[n];

    // INITIALIZE DISTANCES & PARENTS
    for (int i = 0; i < n; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }
    dist[srcIdx] = 0;

    // MAIN DIJKSTRA LOOP
    for (int count = 0; count < n - 1; count++)
    {
        // FIND UNVISITED NODE WITH MINIMUM DISTANCE
        int u = -1;
        int minDist = INF;
        for (int i = 0; i < n; i++)
        {
            if (!visited[i] && dist[i] < minDist)
            {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1 || u == destIdx)
            break;

        visited[u] = true;

        // RELAX ADJACENT EDGES
        EdgeNode *neighbor = network.getNeighbors(u);
        while (neighbor != nullptr)
        {
            int v = neighbor->destIndex;
            int weight = neighbor->weight;

            if (!visited[v] && dist[u] != INF && dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                parent[v] = u;
            }
            neighbor = neighbor->next;
        }
    }

    // DISPLAY RESULT
    cout << "\n--- Shortest Delivery Route ---" << endl;
    if (dist[destIdx] == INF)
    {
        cout << " No route available from '" << src << "' to '" << dest << "'!" << endl;
    }
    else
    {
        // RECONSTRUCT PATH USING CUSTOM ARRAY
        int *path = new int[n];
        int pathLen = 0;
        for (int curr = destIdx; curr != -1; curr = parent[curr])
        {
            path[pathLen++] = curr;
        }

        cout << " Route          : ";
        for (int i = pathLen - 1; i >= 0; i--)
        {
            cout << network.getLocationName(path[i]);
            if (i > 0)
                cout << " -> ";
        }
        cout << endl;
        cout << " Total Distance : " << dist[destIdx] << " km" << endl;

        delete[] path;
    }

    delete[] dist;
    delete[] parent;
    delete[] visited;
}