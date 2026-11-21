#include "HashTable.h"
#include <iostream>
using namespace std;
HashTable::HashTable()
{

    count = 0;
    capacity = Table_size;
}
bool HashTable::insertParcel(Parcel *temp)
{
    if( temp ==nullptr)
    return false;
    if (capacity == count)
    {
        cout << " HashTable is Full!";
        return false;
    }
    int index = (temp->trackingID % capacity);

    // CHECKING IS DUBLICATE TRACKING ID EXIST OR NOT
    bool isDeletedFound = false;
    int reserveIndex = -1;
    int visited=0;
    while (status[index] != EMPTY&& visited<capacity)
    {
        if (isDeletedFound == false && status[index] == DELETED)
        {
            reserveIndex = index;
            isDeletedFound = true;
        }
        if (status[index] == OCCUPIED && temp->trackingID == parcels[index]->trackingID)
        {
            cout << " Dublicate Tracking ID! " << endl;
            return false;
        }

        index = (index + 1) % capacity;
        visited++;
    }
    if (isDeletedFound == true)
        index = reserveIndex;
    parcels[index] = temp;
    status[index] = OCCUPIED;
    count++;
    
    return true;
}
Parcel *HashTable::searchParcel(int id)
{
    int index = (id % capacity);
    int visited = 0;
    while (visited < capacity && status[index] != EMPTY)
    {
        if (status[index] == OCCUPIED && parcels[index]->trackingID == id)
        {
            cout << " Package Found! ";
            return parcels[index];
        }
        index = (index + 1) % capacity;
        visited++;
    }
    cout << " Parcel against Tracking Id : " << id << " does not found!" << endl;
    return nullptr;
}
void HashTable::deleteParcel(int id)
{
    int index = (id % capacity);
    int visited = 0;
    while (status[index] != EMPTY && visited < capacity)
    {
        if (status[index] == OCCUPIED && parcels[index]->trackingID == id)
        {
            delete parcels[index];
            parcels[index] = nullptr;
            status[index] = DELETED;
            count--;
            cout << " Parcel (" << id << ") is Deleted!" << endl;
            return;
        }
        index = (index + 1) % capacity;
        visited++;
    }
    cout << " Parcel Not Found! " << endl;
    return;
}
HashTable::~HashTable()
{
    for (int i = 0; i < capacity; i++)
    {
        if (status[i] == OCCUPIED && parcels[i] != nullptr)
        {
            delete parcels[i];
            parcels[i] = nullptr;
            status[i] = EMPTY;
        }
    }
}