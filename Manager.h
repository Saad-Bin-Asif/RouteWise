#pragma once

#include "HashTable.h"
#include "Queue.h"
#include"History.h"
#include"Undo.h"
class Manager{
HashTable table;
CircularQueue normal;
PriorityQueue urgent;
History history;
Stack stack;
    public:
    void addParcel(Parcel* p);
    void dispatchParcel();
    void cancelParcel(int id);
    void searchParcel(int id);
    void UndoAction();
    void viewHistory() const;
};


