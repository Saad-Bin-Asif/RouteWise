#include "CityNetwork.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ==== EdgeNode Constructor ====
EdgeNode::EdgeNode(int dest, int w)
{
    destIndex = dest;
    weight = w;
    next = nullptr;
}

// ==== CityNetwork Constructor ====
CityNetwork::CityNetwork(int capacity)
{
    maxLocations = capacity;
    numLocations = 0;

    locations = new string[maxLocations];
    adjList = new EdgeNode *[maxLocations];
    adjMatrix = new int *[maxLocations];

    for (int i = 0; i < maxLocations; i++)
    {
        adjList[i] = nullptr;
        adjMatrix[i] = new int[maxLocations];
        for (int j = 0; j < maxLocations; j++)
        {
            adjMatrix[i][j] = 0; // 0 means no direct road
        }
    }
}

// ==== Destructor (Clean Dynamic Memory Release) ====
CityNetwork::~CityNetwork()
{
    for (int i = 0; i < maxLocations; i++)
    {
        EdgeNode *curr = adjList[i];
        while (curr != nullptr)
        {
            EdgeNode *temp = curr;
            curr = curr->next;
            delete temp;
        }
        delete[] adjMatrix[i];
    }
    delete[] adjList;
    delete[] adjMatrix;
    delete[] locations;
}

// ==== Private Helpers ====
int CityNetwork::findLocationIndex(const string &name) const
{
    for (int i = 0; i < numLocations; i++)
    {
        if (locations[i] == name)
            return i;
    }
    return -1;
}

void CityNetwork::insertInAdjList(int srcIdx, int destIdx, int weight)
{
    // Agar road pehle se maujood hai to weight update kar do
    EdgeNode *curr = adjList[srcIdx];
    while (curr != nullptr)
    {
        if (curr->destIndex == destIdx)
        {
            curr->weight = weight;
            return;
        }
        curr = curr->next;
    }

    // Naya edge node head par insert karo
    EdgeNode *newNode = new EdgeNode(destIdx, weight);
    newNode->next = adjList[srcIdx];
    adjList[srcIdx] = newNode;
}

// ==== Public Operations ====
bool CityNetwork::addLocation(const string &name)
{
    if (findLocationIndex(name) != -1)
    {
        cout << " Location '" << name << "' already exists!" << endl;
        return false;
    }
    if (numLocations >= maxLocations)
    {
        cout << " Maximum location capacity reached!" << endl;
        return false;
    }

    locations[numLocations] = name;
    numLocations++;
    cout << " Location '" << name << "' added successfully." << endl;
    return true;
}

bool CityNetwork::addRoad(const string &src, const string &dest, int weight, bool bidirectional)
{
    if (weight <= 0)
    {
        cout << " Road weight/distance must be positive!" << endl;
        return false;
    }

    int u = findLocationIndex(src);
    int v = findLocationIndex(dest);

    if (u == -1 || v == -1)
    {
        cout << " Invalid source or destination location!" << endl;
        return false;
    }
    if (u == v)
    {
        cout << " Source and destination cannot be the same!" << endl;
        return false;
    }

    // Update Matrix & List for u -> v
    adjMatrix[u][v] = weight;
    insertInAdjList(u, v, weight);

    // Update Matrix & List for v -> u (if two-way road)
    if (bidirectional)
    {
        adjMatrix[v][u] = weight;
        insertInAdjList(v, u, weight);
    }

    cout << " Road added between '" << src << "' and '" << dest << "' (" << weight << " km)." << endl;
    return true;
}

void CityNetwork::displayAdjacencyList() const
{
    cout << "\n--- City Network (Adjacency List) ---" << endl;
    if (numLocations == 0)
    {
        cout << " Network is empty." << endl;
        return;
    }

    for (int i = 0; i < numLocations; i++)
    {
        cout << " " << locations[i] << " -> ";
        EdgeNode *curr = adjList[i];
        if (curr == nullptr)
        {
            cout << "No outgoing roads";
        }
        while (curr != nullptr)
        {
            cout << "[" << locations[curr->destIndex] << " : " << curr->weight << " km]";
            if (curr->next != nullptr)
                cout << " -> ";
            curr = curr->next;
        }
        cout << endl;
    }
}

void CityNetwork::displayAdjacencyMatrix() const
{
    cout << "\n--- City Network (Adjacency Matrix) ---" << endl;
    if (numLocations == 0)
    {
        cout << " Network is empty." << endl;
        return;
    }

    cout << setw(16) << " ";
    for (int i = 0; i < numLocations; i++)
    {
        cout << setw(14) << locations[i].substr(0, 12);
    }
    cout << endl;

    for (int i = 0; i < numLocations; i++)
    {
        cout << setw(16) << locations[i].substr(0, 14);
        for (int j = 0; j < numLocations; j++)
        {
            cout << setw(14) << adjMatrix[i][j];
        }
        cout << endl;
    }
}

void CityNetwork::displayNetwork() const
{
    displayAdjacencyList();
    displayAdjacencyMatrix();
}

// ==== Getters for Modules 6, 7, 8 ====
int CityNetwork::getLocationCount() const
{
    return numLocations;
}

int CityNetwork::getIndex(const string &name) const
{
    return findLocationIndex(name);
}

string CityNetwork::getLocationName(int index) const
{
    if (index >= 0 && index < numLocations)
        return locations[index];
    return "";
}

int **CityNetwork::getMatrix() const
{
    return adjMatrix;
}

EdgeNode *CityNetwork::getNeighbors(int index) const
{
    if (index >= 0 && index < numLocations)
        return adjList[index];
    return nullptr;
}