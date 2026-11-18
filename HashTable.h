#pragma once
#include"Records.h"
#define Table_size 100
class HashTable{
Parcel* parcels[Table_size]={nullptr};
int capacity;
int count;
public:
HashTable(){};
void insertParcel(Parcel * temp);
Parcel* searchParcel(int id);


};