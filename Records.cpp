#include "Records.h"
#include <iostream>
using namespace std;
Customer::Customer()
{
    cout << " Enter Customer ID : ";
    cin >> customerID;
    cin.ignore();
    cout << " Enter Customer Name : ";
    getline(cin, customerName);
    cout << " Enter Customer Address : ";
    cin.ignore();
    getline(cin, customerAddress);
    cout << " Enter Phone Number ";
    cin.ignore();
    getline(cin, customerPhone);
}
Parcel::Parcel(){}
void Parcel::inputDetails(){
    cout << " Enter Tracking ID : ";
    cin >> trackingID;
    cout << " Enter Customer ID : ";
    cin >> customerID;
    cout << " Enter Source : ";
    cin.ignore();
    getline(cin, source);
    cout << " Enter Destination : ";
    getline(cin, destination);
    cout << " Enter Weight : ";
    cin >> weight;
    bool isValid = false;
    int choice;
    while (!isValid)
    {
        cout << " Select Parcel Type : "<<endl;
        cout << " 1. Normal " << endl;
        cout << " 2. Urgent " << endl;
        cout << " 3. very Urgent " << endl;
        cout << " Enter Type(1-3) : ";
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            priority = 1;
            isValid = true;
            break;
        }
        case 2:
        {
            priority = 2;
            isValid = true;
            break;
        }
        case 3:
        {
            priority = 3;
            isValid = true;
            break;
        }
        default:
        {
            cout << " Invalid Choice! " << endl;
        }
        }
    }
    deliveryStatus = false;
}
// Parcel::Parcel(Parcel * p){
//     customerID=p->customerID;
//     deliveryStatus=p->deliveryStatus;
//     destination=p->destination;
//     priority=p->priority;
//     source=p->source;
//     trackingID=p->trackingID;
//     weight=p->weight;
// }