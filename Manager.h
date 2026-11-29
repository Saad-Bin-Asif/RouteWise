#pragma once

#include "HashTable.h"
#include "Queue.h"
#include"History.h"
#include"Undo.h"
#include"ParcelSearchTrees.h"
class Manager{
HashTable table;
CircularQueue normal;
PriorityQueue urgent;
History history;
BSTTree bst;
AVLTree avl;
Stack stack;
    public:
    void addParcel(Parcel* p);
    void dispatchParcel();
    void cancelParcel(int id);
    void searchParcel(int id);
    void UndoAction();
    void viewHistory() const;
    void displayParcelRecords();
    void searchInTrees();
    void compareBSTandAVL();
    

};


