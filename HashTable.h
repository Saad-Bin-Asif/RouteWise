#pragma once
#include"Records.h"
#define Table_size 100
enum TableStatus{
    EMPTY=0,
    OCCUPIED,
    DELETED
};
class HashTable{
Parcel* parcels[Table_size]={nullptr};
TableStatus status[Table_size]={EMPTY};
int capacity;
int count;
public:
HashTable();
bool insertParcel(Parcel * temp);
Parcel* searchParcel(int id);
void deleteParcel(int id);
~HashTable();




};