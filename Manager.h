#pragma once

#include "HashTable.h"
#include "Queue.h"
#include "History.h"
#include "Undo.h"
#include "ParcelSearchTrees.h"
#include <string>
#include "CityNetwork.h"
#include "CustomerList.h"
#include "NetworkExploration.h"
#include "ShortestRoute.h"
#include "NetworkOptimizer.h"
class Manager
{
    HashTable table;
    CircularQueue normal;
    PriorityQueue urgent;
    History history;
    BSTTree bst;
    AVLTree avl;
    Stack stack;
    CityNetwork network;
    CustomerList customers;

public:
    void registerCustomer();
    void addParcel(Parcel *p);
    void dispatchParcel();
    void cancelParcel(int id);
    void searchParcel(int id);
    void UndoAction();
    void viewHistory() const;
    void displayParcelRecords();
    void searchInTrees();
    void compareBSTandAVL();
    void addCityLocation(const string &name);
    void addCityRoad(const string &src, const string &dest, int weight, bool bidirectional = true);
    void displayCityNetwork() const;
    // ==== MODULE 6: NETWORK EXPLORATION ====
    void bfsTraversal(const string &startLocation) const;
    void dfsTraversal(const string &startLocation) const;
    void checkDestinationReachable(const string &src, const string &dest) const;
    // ==== MODULE 7: SHORTEST ROUTE ====
    void findShortestRoute(const string &src, const string &dest) const;
    // ==== MODULE 8: MINIMUM SPANNING TREE ====
    void optimizeNetworkMST() const;
};