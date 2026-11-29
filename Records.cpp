#include "Records.h"
#include <iostream>
#include <stdexcept>
#include "InputHelper.h"
using namespace std;
Customer::Customer()
{
    customerID = 0;
}
Parcel::Parcel(){}
bool Parcel::inputDetails()
{
    try
    {
        // TRACKING ID
        while (true)
        {
            try
            {
                trackingID = readPositiveInteger(" Enter Tracking ID : ");
                break;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        // CUSTOMER ID
        while (true)
        {
            try
            {
                customerID = readPositiveInteger(" Enter Customer ID : ");
                break;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        // SOURCE
        while (true)
        {
            try
            {
                source = readText(" Enter Source : ", 2, 50);
                break;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        // DESTINATION
        while (true)
        {
            try
            {
                destination = readText(" Enter Destination : ", 2, 50);
                break;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        // WEIGHT
        while (true)
        {
            try
            {
                weight = readPositiveFloat(" Enter Weight : ");
                break;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        // PARCEL TYPE (1-3)
        cout << " Select Parcel Type : " << endl;
        cout << " 1. Normal " << endl;
        cout << " 2. Urgent " << endl;
        cout << " 3. Very Urgent " << endl;
        while (true)
        {
            try
            {
                int choice = readInteger(" Enter Type(1-3) : ");
                if (choice < 1 || choice > 3)
                    throw invalid_argument("Parcel type must be 1, 2 or 3.");
                priority = choice;
                break;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        deliveryStatus = false;
        return true;
    }
    catch (const ios_base::failure &)
    {
        cout << "\n Input stream closed. Parcel entry cancelled." << endl;
        return false;
    }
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