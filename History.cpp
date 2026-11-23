#include "History.h"
#include <iostream>
using namespace std;
HistoryNode::HistoryNode(Parcel p)
{
    parcel = p;
    next = nullptr;
}

History::History()
{
    root = nullptr;
}
void History::addInHistory(Parcel p)
{

    if (root == nullptr)
    {
        root = new HistoryNode(p);
        return;
    }
    HistoryNode *temp = root;
    while (temp->next != nullptr)
    {
        temp = temp->next;
    }
    temp->next = new HistoryNode(p);
    return;
}
bool History::removeHistory(int trackingID)
{
    if (root == nullptr)
    {
        return false;
    }
    if (root->parcel.trackingID == trackingID)
    {
        HistoryNode *temp = root;
        root = root->next;
        delete temp;
        return true;
    }
    HistoryNode *temp = root;
    while (temp->next != nullptr)
    {
        if (temp->next->parcel.trackingID == trackingID)
        {
            HistoryNode *d = temp->next;
            temp->next = temp->next->next;
            delete d;
            return true;
        }
        temp = temp->next;
    }
    return false;
}
bool History::displayHistory() const
{
    if (root == nullptr)
    {
        return false;
    }
    int i = 1;
    HistoryNode *temp = root;
    while (temp != nullptr)
    {
        cout << "==== Details of Parcel No : " << i << " ====" << endl;
        cout << " Customer ID : " << temp->parcel.customerID << endl;
        cout << " Tracking ID : " << temp->parcel.trackingID << endl;

        cout << "Destination : " << temp->parcel.destination << endl;
        cout << " Source : " << temp->parcel.source << endl;

        if (temp->parcel.priority == 1)
        {
            cout << " Parcel Type : Normal" << endl;
        }
        else if (temp->parcel.priority == 2)
        {
            cout << " Parcel Type : Urgent" << endl;
        }
        else
        {
            cout << " Parcel Type : Very Urgent" << endl;
        }

        cout << "Weight : " << temp->parcel.weight << endl;
        if (temp->parcel.deliveryStatus == true)
        {
            cout << " Status : Dispatched " << endl;
        }
        else
        {
            cout << " Status : UnDispatched" << endl;
        }
        temp=temp->next;
        i++;
    }
    return true;
}
History::~History(){
    HistoryNode * temp= root;
    while(root!=nullptr){
        root=root->next;
        delete temp;
        temp= root;

    }
}
