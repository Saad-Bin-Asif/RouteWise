#include <iostream>
#include<cstdlib>
#include "Manager.h"
using namespace std;
int main()
{
    int choice;
    Manager manager;
    do
    {
        system("clear");
        
        cout << "===ROUTE WISE DELIVERY SYSTEM===" << endl;
        cout << " 1. Add Parcel " << endl;
        cout << " 2. Dispatch Parcel " << endl;
        cout << " 3. Cancel Parcel " << endl;
        cout << " 4. Search Parcel " << endl;
        cout << " 5. View History " << endl;
        cout << " 6. Undo" << endl;
        cout << " 7. Exit" << endl;
        cout << " Select (1-7) : ";
        cin >> choice;
        system("clear");
        switch (choice)
        {
        case 1:
        {
            Parcel *p = new Parcel;
            p->inputDetails();
            manager.addParcel(p);
            break;
        }
        case 2:
        {
            manager.dispatchParcel();
            break;
        }
        case 3:
        {
            int id;
            cout << " Enter ID : ";
            cin >> id;
            manager.cancelParcel(id);
            break;
        }
        case 4:
        {
            int id;
            cout << " Enter ID : ";
            cin >> id;
            manager.searchParcel(id);
            break;
        }
        case 5:
        {
            cout << "======== HISTORY ========" << endl;
            manager.viewHistory();
            break;
        }
        case 6:
        {
            manager.UndoAction();
            break;
        }
        case 7:
        {
            cout << " Exiting...!" << endl;
            break;
        }
        default:
        {
            cout << " Invalid Choice! " << endl;
        }
        }

    } while (choice != 7);
    return 0;
}
