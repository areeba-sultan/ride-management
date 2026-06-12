#include <iostream>
#include <string>
#include <iomanip>
#ifdef _WIN32
    #include <windows.h>
#endif
using namespace std;

// ─────────────────────────────────────────────
//  UTILITY
// ─────────────────────────────────────────────
#ifdef _WIN32
void setColor(int color) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color); }
#else
void setColor(int color) {
    switch(color) {
        case 14: cout << "\033[1;33m"; break;
        case 11: cout << "\033[1;36m"; break;
        case 10: cout << "\033[1;32m"; break;
        case 12: cout << "\033[1;31m"; break;
        case 13: cout << "\033[1;35m"; break;
        case  7: cout << "\033[0m";    break;
        default: cout << "\033[0m";
    }
}
#endif

void resetColor() { setColor(7); }

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine(char ch = '-', int len = 55) {
    setColor(11);
    for (int i = 0; i < len; i++) cout << ch;
    cout << endl;
    resetColor();
}

void printHeader(const string& title) {
    clearScreen();
    printLine('=');
    setColor(14);
    cout << setw((55 + title.length()) / 2) << title << endl;
    resetColor();
    printLine('=');
    cout << endl;
}

void pressEnter() {
    setColor(13);
    cout << "\n  Press Enter to continue...";
    resetColor();
    cin.ignore();
    cin.get();
}

// ─────────────────────────────────────────────
//  RIDE NODE
// ─────────────────────────────────────────────
class Ride {
public:
    string rideID;
    string riderArea;      // area instead of start/end

    // Rider Info
    string riderName;
    string riderPhone;
    string riderCNIC;

    // Vehicle Info
    string vehicleType;
    string vehicleModel;
    string vehiclePlate;
    string vehicleColor;

    Ride* next;

    Ride(string id, string area,
         string rName, string rPhone, string rCNIC,
         string vType, string vModel, string vPlate, string vColor)
    {
        rideID       = id;
        riderArea    = area;
        riderName    = rName;
        riderPhone   = rPhone;
        riderCNIC    = rCNIC;
        vehicleType  = vType;
        vehicleModel = vModel;
        vehiclePlate = vPlate;
        vehicleColor = vColor;
        next         = nullptr;
    }
};

// ─────────────────────────────────────────────
//  LINKED LIST
// ─────────────────────────────────────────────
class LinkedList {
private:
    Ride* head;

    void printRide(Ride* r) {
        printLine();
        setColor(14);
        cout << "  Ride ID     : "; resetColor(); cout << r->rideID    << endl;
        cout << "  Area        : "; resetColor(); cout << r->riderArea << endl;
        cout << endl;
        setColor(11);
        cout << "  [RIDER DETAILS]" << endl; resetColor();
        cout << "  Name        : " << r->riderName  << endl;
        cout << "  Phone       : " << r->riderPhone << endl;
        cout << "  CNIC        : " << r->riderCNIC  << endl;
        cout << endl;
        setColor(11);
        cout << "  [VEHICLE DETAILS]" << endl; resetColor();
        cout << "  Type        : " << r->vehicleType  << endl;
        cout << "  Model       : " << r->vehicleModel << endl;
        cout << "  Plate No    : " << r->vehiclePlate << endl;
        cout << "  Color       : " << r->vehicleColor << endl;
        printLine();
    }

public:
    LinkedList() { head = nullptr; }

    void addRide(string id, string area,
                 string rName, string rPhone, string rCNIC,
                 string vType, string vModel, string vPlate, string vColor)
    {
        Ride* temp = head;
        while (temp) {
            if (temp->rideID == id) {
                setColor(12);
                cout << "\n  [ERROR] Ride ID already exists!\n";
                resetColor();
                return;
            }
            temp = temp->next;
        }
        Ride* newRide = new Ride(id, area, rName, rPhone, rCNIC, vType, vModel, vPlate, vColor);
        if (!head) {
            head = newRide;
        } else {
            Ride* t = head;
            while (t->next) t = t->next;
            t->next = newRide;
        }
        setColor(10);
        cout << "\n  [SUCCESS] Ride added successfully!\n";
        resetColor();
    }

    void displayRides() {
        if (!head) {
            setColor(12); cout << "\n  No rides available.\n"; resetColor();
            return;
        }
        Ride* temp = head;
        int count = 1;
        while (temp) {
            setColor(14); cout << "\n  RIDE #" << count++ << endl; resetColor();
            printRide(temp);
            temp = temp->next;
        }
    }

    void searchRide(string id) {
        Ride* temp = head;
        while (temp) {
            if (temp->rideID == id) {
                setColor(10); cout << "\n  [FOUND] Ride Details:\n"; resetColor();
                printRide(temp);
                return;
            }
            temp = temp->next;
        }
        setColor(12); cout << "\n  [NOT FOUND] Ride ID: " << id << " Not Found.\n"; resetColor();
    }

    void deleteRide(string id) {
        if (!head) {
            setColor(12); cout << "\n  Ride not found.\n"; resetColor();
            return;
        }
        if (head->rideID == id) {
            Ride* temp = head;
            head = head->next;
            delete temp;
            setColor(10); cout << "\n  [SUCCESS] Ride " << id << " Deleted.\n"; resetColor();
            return;
        }
        Ride* temp = head;
        Ride* prev = nullptr;
        while (temp && temp->rideID != id) { prev = temp; temp = temp->next; }
        if (!temp) {
            setColor(12); cout << "\n  [NOT FOUND] Ride ID: " << id << " Does not exsist.\n"; resetColor();
            return;
        }
        prev->next = temp->next;
        delete temp;
        setColor(10); cout << "\n  [SUCCESS] Ride " << id << " Deleted.\n"; resetColor();
    }

    int count() {
        int c = 0; Ride* t = head;
        while (t) { c++; t = t->next; }
        return c;
    }
};

// ─────────────────────────────────────────────
//  APP
// ─────────────────────────────────────────────
class UberApp {
private:
    LinkedList rideList;

    bool adminLogin() {
        printHeader("  ADMIN LOGIN  ");
        string pass;
        cout << "  Password: ";
        cin >> pass; cin.ignore();
        if (pass == "admin123") {
            setColor(10); cout << "\n  Login successful! Welcome Admin.\n"; resetColor();
            pressEnter();
            return true;
        }
        setColor(12); cout << "\n  Wrong password!\n"; resetColor();
        pressEnter();
        return false;
    }

    void addRideMenu() {
        printHeader("  ADD NEW RIDE  ");
        string id, area, rName, rPhone, rCNIC, vType, vModel, vPlate, vColor;

        setColor(11); cout << "  [RIDE INFO]" << endl; resetColor();
        cout << "  Ride ID         : "; getline(cin, id);
        cout << "  Rider Area      : "; getline(cin, area);

        cout << endl;
        setColor(11); cout << "  [RIDER DETAILS]" << endl; resetColor();
        cout << "  Rider Name      : "; getline(cin, rName);
        cout << "  Phone Number    : "; getline(cin, rPhone);
        cout << "  CNIC            : "; getline(cin, rCNIC);

        cout << endl;
        setColor(11); cout << "  [VEHICLE DETAILS]" << endl; resetColor();
        cout << "  Vehicle Type    : "; getline(cin, vType);
        cout << "  Vehicle Model   : "; getline(cin, vModel);
        cout << "  Plate Number    : "; getline(cin, vPlate);
        cout << "  Vehicle Color   : "; getline(cin, vColor);

        rideList.addRide(id, area, rName, rPhone, rCNIC, vType, vModel, vPlate, vColor);
        pressEnter();
    }

    void displayAllMenu() {
        printHeader("  ALL RIDES  ");
        rideList.displayRides();
        pressEnter();
    }

    void searchMenu() {
        printHeader("  SEARCH RIDE  ");
        string id;
        cout << "  Enter Ride ID: "; getline(cin, id);
        rideList.searchRide(id);
        pressEnter();
    }

    void deleteMenu() {
        printHeader("  DELETE RIDE  ");
        string id;
        cout << "  Enter Ride ID to delete: "; getline(cin, id);
        setColor(12); cout << "\n  Are you sure? (y/n): "; resetColor();
        char c; cin >> c; cin.ignore();
        if (c == 'y' || c == 'Y')
            rideList.deleteRide(id);
        else {
            setColor(13); cout << "\n  Delete cancel.\n"; resetColor();
        }
        pressEnter();
    }

    void adminMenu() {
        int choice;
        do {
            printHeader("  ADMIN PANEL  ");
            setColor(11); cout << "  Total Rides: "; setColor(14); cout << rideList.count() << endl << endl; resetColor();
            cout << "  [1]  Add Ride"          << endl;
            cout << "  [2]  Display All Rides" << endl;
            cout << "  [3]  Search Ride"       << endl;
            cout << "  [4]  Delete Ride"       << endl;
            cout << "  [5]  Logout"            << endl;
            printLine();
            setColor(14); cout << "  Enter Choice: "; resetColor();
            cin >> choice; cin.ignore();

            switch (choice) {
                case 1: addRideMenu();    break;
                case 2: displayAllMenu(); break;
                case 3: searchMenu();     break;
                case 4: deleteMenu();     break;
                case 5:
                    setColor(10); cout << "\n  Logged out.\n"; resetColor();
                    pressEnter(); break;
                default:
                    setColor(12); cout << "\n  Invalid choice.\n"; resetColor();
                    pressEnter();
            }
        } while (choice != 5);
    }

public:
    void run() {
        while (true) {
            printHeader("  RIDE MANAGEMENT SYSTEM  ");
            setColor(11); cout << "  [1]  Admin Login" << endl;
            cout << "  [2]  Exit"        << endl;
            printLine();
            setColor(14); cout << "  Enter Choice: "; resetColor();
            int ch; cin >> ch; cin.ignore();

            if (ch == 1) {
                if (adminLogin()) adminMenu();
            } else if (ch == 2) {
                printHeader("  GOODBYE  ");
                setColor(10); cout << "  Thank you! Program is Ended.\n\n"; resetColor();
                break;
            } else {
                setColor(12); cout << "\n  Invalid choice.\n"; resetColor();
                pressEnter();
            }
        }
    }
};

int main() {
    UberApp app;
    app.run();
    return 0;
}
