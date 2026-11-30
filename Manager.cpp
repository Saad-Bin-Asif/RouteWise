#include "Manager.h"
#include <iostream>
#include <stdexcept>
#include "InputHelper.h"
using namespace std;
// ==== MODULE 1: REGISTER CUSTOMER ====
// EACH FIELD IS ASKED AGAIN UNTIL THE USER ENTERS A VALID VALUE
void Manager::registerCustomer()
{
    Customer c;
    try
    {
        cout << "=== REGISTER CUSTOMER ===" << endl;

        // CUSTOMER ID: POSITIVE NUMBER AND NOT ALREADY USED
        bool valid = false;
        while (!valid)
        {
            try
            {
                c.customerID = readPositiveInteger(" Enter Customer ID : ");
                if (customers.searchCustomer(c.customerID) != nullptr)
                    throw invalid_argument("Customer ID already exists.");
                valid = true;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        // CUSTOMER NAME
        valid = false;
        while (!valid)
        {
            try
            {
                c.customerName = readName(" Enter Customer Name : ");
                valid = true;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        // PHONE NUMBER
        valid = false;
        while (!valid)
        {
            try
            {
                c.customerPhone = readPhone(" Enter Phone Number : ");
                valid = true;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        // ADDRESS
        valid = false;
        while (!valid)
        {
            try
            {
                c.customerAddress = readAddress(" Enter Customer Address : ");
                valid = true;
            }
            catch (const logic_error &e)
            {
                cout << " Error: " << e.what() << " Try again." << endl;
            }
        }

        customers.addCustomer(c);
        cout << " Customer (ID : " << c.customerID << ") registered successfully!" << endl;
    }
    catch (const ios_base::failure &)
    {
        cout << "\n Input stream closed. Registration cancelled." << endl;
    }
    catch (const exception &e)
    {
        cout << " Registration failed: " << e.what() << endl;
    }
}
bool Manager::isTrackingIDExists(int id)
{
    return table.searchParcel(id) != nullptr;
}
void Manager::addParcel(Parcel *p)
{
    if (customers.searchCustomer(p->customerID) == nullptr)
    {
        cout << " Customer ID " << p->customerID << " is not registered! Register customer first." << endl;
        delete p;
        return;
    }
    if (network.getLocationCount() < 2)
    {
        cout << " City Network has fewer than 2 locations! Add locations and roads first." << endl;
        delete p;
        return;
    }
    if (network.getIndex(p->source) == -1 || network.getIndex(p->destination) == -1)
    {
        cout << " Invalid Source or Destination! Add locations to City Network first." << endl;
        delete p;
        return;
    }
    if (!NetworkExploration::checkReachability(network, p->source, p->destination))
    {
        delete p;
        return;
    }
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
            bst.insertTrackingID(p->trackingID); // ADD TRACKING ID IN BST TREE
            avl.insertTrackingID(p->trackingID); // ADD TRACKING ID IN AVL TREE
            stack.push(*p, ADD);                 // pushes its copy in stack for undo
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
        bst.insertTrackingID(p->trackingID); // ADD TRACKING ID IN BST TREE
        avl.insertTrackingID(p->trackingID); // ADD TRACKING ID IN AVL TREE
        stack.push(*p, ADD);                 // pushes its copy in stack for undo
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
        bst.removeID(id);
        avl.removeID(id);
        if (p->priority == 1)
            normal.remove(id);
        else
            urgent.remove(id);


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
        bst.removeID(id); // DELETE FROM BST
        avl.removeID(id); // DELETE FROM AVL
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
        bst.insertTrackingID(p->trackingID); // INSERT BACK IN BST
        avl.insertTrackingID(p->trackingID); // INSERT BACK IN AVL
                                             // CHECKS DOES QUEUE CONTAINS THIS ID OR NOT
        if (p->priority == 1)
        {
            if (normal.contains(p->trackingID) == false)
                normal.enqueue(p->trackingID);
        }
        else
        {
            if (urgent.contains(p->trackingID) == false)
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
        cout << " No History is Available!" << endl;
    }
}
void Manager::displayParcelRecords()
{
    cout << "===Parcel Record===\n";
    avl.InOrderTraversal();
    cout << endl;
}
void Manager::searchInTrees()
{
    int choice;
    int id;

    do
    {
        system("read -p \"Press Enter to continue...\" dummy");
        system("clear");
        cout << "1. Search in BST \n";
        cout << "2. Search in AVL \n";
        cout << "3. Exit\n";
        cout << "Select (1-2) : ";
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            cout << " Enter Tracking ID : ";
            cin >> id;
            bst.searchTrackingID(id);
            break;
        }
        case 2:
        {
            cout << " Enter Tracking ID : ";
            cin >> id;
            avl.searchTrackingID(id);
            break;
        }
        case 3:
        {
            cout << " Exiting....\n";
        }
        default:
        {
            cout << " Invalid Choice!...\n";
        }
        }
    } while (choice != 3);
}
void Manager::compareBSTandAVL(){
    cout<<" Height of BST Tree : "<<bst.getHeight();
    cout<< " Height of AVL Tree : "<<avl.getHeight();
    cout<<" =====AVL TREE====="<<endl;
    avl.displayVisual();
    cout<<" ====BST TREE====="<<endl;
    bst.displayVisual();
}

//     ====CITY NETWORK====
void Manager::addCityLocation(const string &name)
{
    network.addLocation(name);
}
void Manager::addCityRoad(const string &src, const string &dest, int weight, bool bidirectional)
{
    network.addRoad(src, dest, weight, bidirectional);
}
void Manager::displayCityNetwork() const
{
    network.displayNetwork();
}
// ==== MODULE 6: NETWORK EXPLORATION ====
void Manager::bfsTraversal(const string &startLocation) const
{
    NetworkExploration::BFS(network, startLocation);
}

void Manager::dfsTraversal(const string &startLocation) const
{
    NetworkExploration::DFS(network, startLocation);
}

void Manager::checkDestinationReachable(const string &src, const string &dest) const
{
    NetworkExploration::checkReachability(network, src, dest);
}
// ==== MODULE 7: SHORTEST ROUTE ====
void Manager::findShortestRoute(const string &src, const string &dest) const
{
    ShortestRoute::findShortestPath(network, src, dest);
}
// ==== MODULE 8: MINIMUM SPANNING TREE ====
void Manager::optimizeNetworkMST() const
{
    NetworkOptimizer::buildMinimumSpanningTree(network);
}