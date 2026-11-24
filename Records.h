#pragma once
#include <string>
using namespace std;
struct Customer{
int customerID;
string customerName;
string customerPhone;
string customerAddress;
Customer();
};
struct Parcel{
    int trackingID;
    int customerID;
    string source;
    string destination;
    float weight;
    int priority;
    bool deliveryStatus;
    Parcel();
    void inputDetails();
    // Parcel(Parcel* p);

};