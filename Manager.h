#pragma once
#include "HashTable.h"
#include "Queue.h"
class Manager{
HashTable table;
CircularQueue normal;
PriorityQueue urgent;
    public:
    void addParcel(Parcel* p);
    void dispatchParcel();
    void cancelParcel(int id);
    void searchParcel(int id);

};


