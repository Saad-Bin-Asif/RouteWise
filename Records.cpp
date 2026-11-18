#include "Records.h"
#include <iostream>
using namespace std;
Customer::Customer()
{
    cout << " Enter Customer ID : ";
    cin >> customerID;
    cin.ignore();
    cout << " Enter Customer Name : ";
    getline(cin,customerName);
    cout << " Enter Customer Address : ";
    cin.ignore();
    getline(cin,customerAddress);
    cout << " Enter Phone Number ";
    cin.ignore();
    getline(cin, customerPhone);
}
Parcel::Parcel()
{
    cout << " Enter Tracking ID : ";
    cin >> trackingID;
    cout << " Enter Customer ID : ";
    cin >> customerID;
    cout << " Enter Source : ";
    cin.ignore();
    getline(cin,source);
    cout << " Enter Destination : ";
    cin.ignore();
    getline(cin,destination);
    cout << " Enter Weight : ";
    cin >> weight;
    cout << " Enter Priority : ";
    cin >> priority;
    deliveryStatus = false;
}