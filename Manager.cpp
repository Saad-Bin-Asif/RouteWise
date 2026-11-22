#include "Manager.h"
#include <iostream>
using namespace std;
void Manager::addParcel(Parcel *p)
{
    if (p->priority == 1)
    {
        if (normal.isFull() == true)
        {
            cout << " Space is Not Available! (Normal Queue)" << endl;
            delete p;
            return;
        }
        else
        {
            if (table.insertParcel(p) == false)
            {
                delete p;
                return;
            }
            normal.enqueue(p->trackingID);
            cout << " Parcel of Tracking ID : " << p->trackingID << " is Added!" << endl;
        }
    }
    else
    {
        if (urgent.isFull())
        {
            cout << " Space is not Available! (Priority Queue)" << endl;
            delete p;
            return;
        }
        if (table.insertParcel(p) == false)
        {
            delete p;
            return;
        }
        urgent.enqueue(p->trackingID, p->priority);
        cout << " Parcel of Tracking ID : " << p->trackingID << " is Added!" << endl;
    }
}
void Manager::dispatchParcel()
{
    while (!urgent.isEmpty())
    {
        int id = urgent.dequeue();
        Parcel *p = table.searchParcel(id);
        if (p == nullptr || p->deliveryStatus == true)
            continue;
        p->deliveryStatus = true;
        cout << "Parcel(ID :  " << id << ") has been dispatched" << endl;
        return;
    }
    while (!normal.isEmpty())
    {
        int id = normal.dequeue();
        Parcel *p = table.searchParcel(id);
        if (p == nullptr || p->deliveryStatus == true)
            continue;
        p->deliveryStatus = true;
        cout << "Parcel(ID :  " << id << ") has been dispatched" << endl;
        return;
    }
    cout << " NO pending Parcels available to dispatch!" << endl;
}
void Manager::cancelParcel(int id)
{
    Parcel *p = table.searchParcel(id);
    if (p != nullptr && p->deliveryStatus != true)
    {
        table.deleteParcel(id);
        cout<< " Cancelled successfully!"<<endl;
    }
    else if (p == nullptr)
    {
        cout << " Parcel Not Found! " << endl;
    }
    else
    {
        cout << " Parcel is Dispatched. So now it  cannot be cancelled. " << endl;
    }
}
void Manager::searchParcel(int id)
{
    Parcel *p = table.searchParcel(id);
    if (p != nullptr)
    {
        cout << " Customer ID : " << p->customerID << endl;
        cout << " Tracking ID : " << p->trackingID << endl;
        cout << " Source : " << p->source << endl;
        cout << " Destination : " << p->destination << endl;
        cout << " Weight :  " << p->weight << endl;
        // PARCEL TYPES 
        if (p->priority == 1)
        {
            cout << " Parcel Type : Normal" << endl;
        }
        else if (p->priority == 2)
        {
            cout << " Parcel Type : Urgent" << endl;
        }
        else
        {
            cout << " Parcel Type : Very Urgent" << endl;
        }
        // DELIVERY STATUS
        if (p->deliveryStatus == false)
            cout << " Delivery Status : NOT Dispatched " << endl;
        else
            cout << " Delivery Status : Dispatched " << endl;
    }
    else
        cout << " Parcel not Found! " << endl;
}