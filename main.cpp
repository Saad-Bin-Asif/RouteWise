#include <iostream>
#include <cstdlib>
#include <string>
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
        cout << " 7. Display Parcel Records " << endl;
        cout << " 8. Search Parcel (In Tree)" << endl;
        cout << " 9. Compare BST and AVL " << endl;
        cout << " 10. Add City Location " << endl;
        cout << " 11. Add City Road " << endl;
        cout << " 12. Display City Network " << endl;
        cout << " 13. Exit" << endl;
        cout << " Select (1-13) : ";

        cin >> choice;
        system("clear");
        switch (choice)
        {
        case 1:
        {
            Parcel *p = new Parcel;
            p->inputDetails();
            manager.addParcel(p);
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 2:
        {
            manager.dispatchParcel();
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 3:
        {
            int id;
            cout << " Enter ID : ";
            cin >> id;
            manager.cancelParcel(id);
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 4:
        {
            int id;
            cout << " Enter ID : ";
            cin >> id;
            manager.searchParcel(id);
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 5:
        {
            cout << "======== HISTORY ========" << endl;
            manager.viewHistory();
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 6:
        {
            manager.UndoAction();
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 7:
        {
            manager.displayParcelRecords();
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 8:
        {
            manager.searchInTrees();
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 9:
        {
            manager.compareBSTandAVL();
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 10:
        {
            string locName;
            cout << " Enter Location Name : ";
            cin.ignore();
            getline(cin, locName);
            manager.addCityLocation(locName);
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 11:
        {
            string src, dest;
            int weight;
            char twoWay;
            cin.ignore();
            cout << " Enter Source Location : ";
            getline(cin, src);
            cout << " Enter Destination Location : ";
            getline(cin, dest);
            cout << " Enter Distance / Weight (km) : ";
            cin >> weight;
            cout << " Is Road Two-Way? (y/n) : ";
            cin >> twoWay;
            bool bidirectional = (twoWay == 'y' || twoWay == 'Y');
            manager.addCityRoad(src, dest, weight, bidirectional);
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 12:
        {
            manager.displayCityNetwork();
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        case 13:
        {
            cout << " Exiting...!" << endl;
            system("read -p \"Press Enter to continue...\" dummy");
            break;
        }
        default:
        {
            cout << " Invalid Choice! " << endl;
            system("read -p \"Press Enter to continue...\" dummy");
        }
        }

    } while (choice != 13);
    return 0;
}