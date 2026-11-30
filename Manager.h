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
    // === MODULE 1 & 2 : HEASH TABLE---HEAP(NORMAL--PRIORITY QUEUE)
    void registerCustomer();
    bool isTrackingIDExists(int id);
    void addParcel(Parcel *p);
    void dispatchParcel();
    void cancelParcel(int id);
    void searchParcel(int id);
    // ===MODULE 3: DELIVERY HISTORY AND UNDO===
    void UndoAction();
    void viewHistory() const;
    // ===MODULE 4: PARCEL SEARCH TREES ===
    void displayParcelRecords();
    void searchInTrees();
    void compareBSTandAVL();
    // ====MODULE 5: CITY DELIVERY NETWORK ===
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