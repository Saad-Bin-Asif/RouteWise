#include "NetworkExploration.h"
#include <iostream>
using namespace std;

// ==== BREADTH-FIRST SEARCH (BFS) ====
void NetworkExploration::BFS(const CityNetwork &network, const string &startLocation)
{
    int startIdx = network.getIndex(startLocation);
    if (startIdx == -1)
    {
        cout << " Start location '" << startLocation << "' not found in network!" << endl;
        return;
    }

    int n = network.getLocationCount();
    bool *visited = new bool[n];
    int *queueArr = new int[n]; // CUSTOM ARRAY QUEUE
    for (int i = 0; i < n; i++)
        visited[i] = false;

    int front = 0, rear = 0;
    visited[startIdx] = true;
    queueArr[rear++] = startIdx;

    cout << "\n--- BFS Traversal starting from '" << startLocation << "' ---" << endl;
    cout << " ";

    while (front < rear)
    {
        int curr = queueArr[front++];
        cout << network.getLocationName(curr);

        // ENQUEUE UNVISITED NEIGHBORS
        EdgeNode *neighbor = network.getNeighbors(curr);
        while (neighbor != nullptr)
        {
            int adjIdx = neighbor->destIndex;
            if (!visited[adjIdx])
            {
                visited[adjIdx] = true;
                queueArr[rear++] = adjIdx;
            }
            neighbor = neighbor->next;
        }

        if (front < rear)
            cout << " -> ";
    }
    cout << endl;

    delete[] visited;
    delete[] queueArr;
}

// ==== DEPTH-FIRST SEARCH (DFS) ====
void NetworkExploration::DFS(const CityNetwork &network, const string &startLocation)
{
    int startIdx = network.getIndex(startLocation);
    if (startIdx == -1)
    {
        cout << " Start location '" << startLocation << "' not found in network!" << endl;
        return;
    }

    int n = network.getLocationCount();
    bool *visited = new bool[n];
    int *stackArr = new int[n]; // CUSTOM ARRAY STACK
    for (int i = 0; i < n; i++)
        visited[i] = false;

    int top = -1;
    stackArr[++top] = startIdx;

    cout << "\n--- DFS Traversal starting from '" << startLocation << "' ---" << endl;
    cout << " ";
    bool firstPrinted = true;

    while (top >= 0)
    {
        int curr = stackArr[top--];

        if (!visited[curr])
        {
            visited[curr] = true;
            if (!firstPrinted)
                cout << " -> ";
            cout << network.getLocationName(curr);
            firstPrinted = false;

            // PUSH UNVISITED NEIGHBORS
            EdgeNode *neighbor = network.getNeighbors(curr);
            while (neighbor != nullptr)
            {
                if (!visited[neighbor->destIndex])
                {
                    stackArr[++top] = neighbor->destIndex;
                }
                neighbor = neighbor->next;
            }
        }
    }
    cout << endl;

    delete[] visited;
    delete[] stackArr;
}

// ==== DESTINATION REACHABILITY CHECK ====
bool NetworkExploration::checkReachability(const CityNetwork &network, const string &src, const string &dest)
{
    int srcIdx = network.getIndex(src);
    int destIdx = network.getIndex(dest);

    if (srcIdx == -1 || destIdx == -1)
    {
        cout << " Invalid source or destination location!" << endl;
        return false;
    }

    if (srcIdx == destIdx)
    {
        cout << " Destination '" << dest << "' is reachable from '" << src << "' (Same Location)." << endl;
        return true;
    }

    int n = network.getLocationCount();
    bool *visited = new bool[n];
    int *queueArr = new int[n];
    for (int i = 0; i < n; i++)
        visited[i] = false;

    int front = 0, rear = 0;
    visited[srcIdx] = true;
    queueArr[rear++] = srcIdx;

    bool reachable = false;

    while (front < rear)
    {
        int curr = queueArr[front++];
        if (curr == destIdx)
        {
            reachable = true;
            break;
        }

        EdgeNode *neighbor = network.getNeighbors(curr);
        while (neighbor != nullptr)
        {
            int adjIdx = neighbor->destIndex;
            if (!visited[adjIdx])
            {
                visited[adjIdx] = true;
                queueArr[rear++] = adjIdx;
            }
            neighbor = neighbor->next;
        }
    }

    if (reachable)
        cout << " YES! Destination '" << dest << "' is REACHABLE from '" << src << "'." << endl;
    else
        cout << " NO! Destination '" << dest << "' is NOT REACHABLE from '" << src << "'." << endl;

    delete[] visited;
    delete[] queueArr;
    return reachable;
}