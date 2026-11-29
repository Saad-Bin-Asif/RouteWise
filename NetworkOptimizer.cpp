#include "NetworkOptimizer.h"
#include <iostream>
using namespace std;

// ==== PRIM'S MINIMUM SPANNING TREE (MST) ====
void NetworkOptimizer::buildMinimumSpanningTree(const CityNetwork &network)
{
    int n = network.getLocationCount();
    if (n == 0)
    {
        cout << " City network is empty!" << endl;
        return;
    }

    int **matrix = network.getMatrix();
    const int INF = 1000000000;

    int *parent = new int[n];
    int *key = new int[n];
    bool *inMST = new bool[n];

    // INITIALIZE KEYS & MST TRACKER
    for (int i = 0; i < n; i++)
    {
        key[i] = INF;
        inMST[i] = false;
        parent[i] = -1;
    }
    key[0] = 0;

    // CONSTRUCT MST WITH V VERTICES
    for (int count = 0; count < n - 1; count++)
    {
        // PICK MINIMUM KEY VERTEX NOT YET IN MST
        int u = -1;
        int minKey = INF;
        for (int v = 0; v < n; v++)
        {
            if (!inMST[v] && key[v] < minKey)
            {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1)
            break;

        inMST[u] = true;

        // UPDATE KEY VALUES OF ADJACENT VERTICES (UNDIRECTED CONSIDERATION)
        for (int v = 0; v < n; v++)
        {
            int weight = 0;
            if (matrix[u][v] > 0)
                weight = matrix[u][v];
            else if (matrix[v][u] > 0)
                weight = matrix[v][u];

            if (weight > 0 && !inMST[v] && weight < key[v])
            {
                parent[v] = u;
                key[v] = weight;
            }
        }
    }

    // DISPLAY MST CONNECTIONS & TOTAL COST
    cout << "\n--- Optimized Delivery Network (Minimum Spanning Tree) ---" << endl;
    int totalCost = 0;
    int edgesIncluded = 0;

    for (int i = 1; i < n; i++)
    {
        if (parent[i] != -1)
        {
            cout << " " << network.getLocationName(parent[i])
                 << " <---> " << network.getLocationName(i)
                 << " (" << key[i] << " km)" << endl;
            totalCost += key[i];
            edgesIncluded++;
        }
    }

    if (edgesIncluded < n - 1)
    {
        cout << " Warning: Network is disconnected! Full MST could not connect all locations." << endl;
    }
    cout << " Total Minimum Network Cost : " << totalCost << " km" << endl;

    delete[] parent;
    delete[] key;
    delete[] inMST;
}