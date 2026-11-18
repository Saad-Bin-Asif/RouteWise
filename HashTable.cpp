#include "HashTable.h"
#include<iostream>
using namespace std;
HashTable::HashTable()
{
    
    count = 0;
    capacity = Table_size;
}
void HashTable::insertParcel(Parcel* temp)
{
    if(capacity==count){
        cout<<" HashTable is Full!";
        return;
    }
    int index=(temp->trackingID%capacity);
    while(parcels[index]!=nullptr){
        index=(index+1)%capacity;

    }
    parcels[index]=temp;
    count++;

}
Parcel* HashTable::searchParcel(int id){
    int index=(id%capacity);
    int visited=0;
    while( visited<capacity && parcels[index]!=nullptr){
        if(parcels[index]->trackingID==id){
            cout<<" Package Found! ";
            return parcels[index];
        }
        index=(index+1)%capacity;
        visited++;
    }
    cout<<" Parcel against Tracking Id : "<< id<< " does not found!"<< endl;
    return nullptr;
}
