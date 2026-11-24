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
            stack.push(*p, ADD); // pushes its copy in stack for undo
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
        stack.push(*p, ADD); // pushes its copy in stack for undo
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
        stack.push(*p, DISPATCH); // PUSHES WHOLE OBJECT IN STACK WITH STATUS DISPATCHED FOR UNDO
        history.addInHistory(*p); // ADDED THE OBJECT IN HISTORY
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
        stack.push(*p, DISPATCH); // PUSHES WHOLE OBJECT IN STACK WITH STATUS DISPATCHED FOR UNDO
        history.addInHistory(*p); // ADDED THE OBJECT IN HISTORY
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
        stack.push(*p, CANCEL); // PUSHED DELETING OBJECT ON STACK FOR UNDO
        table.deleteParcel(id);

        cout << " Cancelled successfully!" << endl;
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
void Manager::UndoAction()
{
    ParcelData *pData = stack.pop();
    if (pData == nullptr)
    {
        cout << " No Action is Available for Undo" << endl;
        return;
    }
    // UNDO ADD ACTION BY DELETEING IT
    if (pData->action == ADD)
    {
        int id = pData->parcel.trackingID;
        table.deleteParcel(id);
        cout << " Add action is Undo" << endl;
    }
    // CHANGE DISPATCH BACK TO UN-DISPATCH
    else if (pData->action == DISPATCH)
    {
        int id = pData->parcel.trackingID;
        Parcel *p = (table.searchParcel(id));
        if (p == nullptr)
        {
            cout << "Nothing to Undo" << endl;
            delete pData;
            return;
        }
        if (p->priority == 1)
        {
            normal.enqueue(p->trackingID);
        }
        else
        {
            urgent.enqueue(p->trackingID, p->priority);
        }
        p->deliveryStatus = false;
        history.removeHistory(id);
        cout << " Delivery Status is Undo back to UN-Dispatch " << endl;
    }
    // UNDO DELETED PARCEL AND ADD IT AGAIN IN HASHTABLE
    else if (pData->action == CANCEL)
    {
        Parcel *p = new Parcel(pData->parcel);
        table.insertParcel(p);
        // CHECKS DOES QUEUE CONTAINS THIS ID OR NOT
       
            if (p->priority == 1)
            {
                if(normal.contains(p->trackingID)==false)
                normal.enqueue(p->trackingID);
            }
            else
            {
                if(urgent.contains(p->trackingID)==false)
                urgent.enqueue(p->trackingID, p->priority);
            }
        
        cout << " Deleted Parcel is Added back to Hastable " << endl;
    }

    delete pData;
}
void Manager::viewHistory() const
{
    if (history.displayHistory() == false)
    {
        cout << " No History is Availale";
    };
}
