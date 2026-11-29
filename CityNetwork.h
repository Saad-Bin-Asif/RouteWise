#pragma once
#include <string>
using namespace std;

// Custom Linked List Node for Adjacency List
class EdgeNode
{
public:
    int destIndex;
    int weight;
    EdgeNode *next;

    EdgeNode(int dest, int w);
};

class CityNetwork
{
private:
    int maxLocations;
    int numLocations;
    string *locations;      // Dynamic array of location names
    int **adjMatrix;        // Dynamic 2D array for Adjacency Matrix
    EdgeNode **adjList;     // Dynamic array of linked-list heads for Adjacency List

    int findLocationIndex(const string &name) const;
    void insertInAdjList(int srcIdx, int destIdx, int weight);

public:
    CityNetwork(int capacity = 20);
    ~CityNetwork();

    bool addLocation(const string &name);
    bool addRoad(const string &src, const string &dest, int weight, bool bidirectional = true);

    void displayAdjacencyList() const;
    void displayAdjacencyMatrix() const;
    void displayNetwork() const;

    // Helpers for Module 6, 7 & 8 (BFS, DFS, Dijkstra, MST)
    int getLocationCount() const;
    int getIndex(const string &name) const;
    string getLocationName(int index) const;
    int **getMatrix() const;
    EdgeNode *getNeighbors(int index) const;
};