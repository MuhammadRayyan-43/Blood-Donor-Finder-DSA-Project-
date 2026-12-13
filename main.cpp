// Blood Donor Finder - CS214 DSA Semester Project
// Owner: Member 1 (menus and wiring). Teammates add their menu functions here.
#include <iostream>
#include <string>
#include <limits>
#include "Config.h"
#include "Date.h"
#include "Donor.h"
#include "DonorList.h"
#include "HashMap.h"
#include "Request.h"
#include "Queues.h"
#include "ContactRotation.h"
#include "Compatibility.h"
#include "CityGraph.h"
#include "LocationTree.h"
#include "Stacks.h"
#include "Sorting.h"
#include "FileManager.h"
using namespace std;

const string ADMIN_ID = "admin";
const string ADMIN_PASSWORD = "admin123";

// Every data structure in the program lives here, created once in main().
struct App {
    DonorList donors;          // M1: doubly linked list of all donors
    DonorHashMap donorById;    // M1: ID -> donor
    GroupIndex donorsByGroup;  // M1: blood group -> donors
    HospitalList hospitals;    // M2: singly linked list
    RequestManager requests;   // M2: emergency + normal queues
    CityGraph map;             // M3: cities and roads
    LocationTree regions;      // M3: Pakistan -> province -> city -> area
    UndoStack undo;            // M4: undo last action
    FileManager files;         // M4: load / save data/
};

// ---------- input helpers ----------
int readInt(const string& prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

void notReady(const string& feature) {
    cout << "[" << feature << "] not implemented yet.\n";
}

// ---------- registration and login (Member 1) ----------
void registerDonor(App& app) {
    // TODO (Member 1): read details, validate (age 18-60, unique CNIC),
    // create ID, insert into donors, donorById, donorsByGroup, regions,
    // push an ADD_DONOR action, then save.
    notReady("Register donor");
}

void registerHospital(App& app) {
    // TODO (Member 1 + Member 2): create a pending hospital
    notReady("Register hospital");
}

// ---------- donor menu ----------
void donorMenu(App& app, DonorNode* me) {
    int choice;
    do {
        cout << "\n--- Donor Menu ---\n"
             << "1. View / update profile\n"
             << "2. Toggle availability\n"
             << "3. Check eligibility\n"
             << "4. View requests sent to me\n"
             << "5. View my donation history\n"
             << "6. Undo last action\n"
             << "0. Logout\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: notReady("Profile"); break;              // M1
            case 2: notReady("Availability"); break;         // M1
            case 3: notReady("Eligibility"); break;          // M1
            case 4: notReady("Requests"); break;             // M2
            case 5: notReady("History"); break;              // M4
            case 6: notReady("Undo"); break;                 // M4
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ---------- hospital menu ----------
void hospitalMenu(App& app, Hospital* me) {
    int choice;
    do {
        cout << "\n--- Hospital Menu ---\n"
             << "1. Search compatible donors\n"
             << "2. Post blood request\n"
             << "3. Process next request\n"
             << "4. Find nearest donors in other cities\n"
             << "5. Confirm a donation\n"
             << "6. Cancel a request\n"
             << "7. Undo last action\n"
             << "0. Logout\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: notReady("Search compatible"); break;    // M3
            case 2: notReady("Post request"); break;         // M2
            case 3: notReady("Process request"); break;      // M2
            case 4: notReady("Nearest donors"); break;       // M3
            case 5: notReady("Confirm donation"); break;     // M4
            case 6: notReady("Cancel request"); break;       // M2
            case 7: notReady("Undo"); break;                 // M4
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ---------- admin menu ----------
void adminMenu(App& app) {
    int choice;
    do {
        cout << "\n--- Admin Menu ---\n"
             << "1. Approve / block hospitals\n"
             << "2. Delete a donor or hospital\n"
             << "3. Reports (sorted donors, top donors)\n"
             << "4. Donors per region\n"
             << "5. View all requests\n"
             << "6. View / edit map\n"
             << "7. Undo last action\n"
             << "0. Logout\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: notReady("Approve hospitals"); break;    // M2
            case 2: notReady("Delete user"); break;          // M1
            case 3: notReady("Reports"); break;              // M4
            case 4: notReady("Donors per region"); break;    // M3
            case 5: notReady("All requests"); break;         // M2
            case 6: notReady("Map"); break;                  // M3
            case 7: notReady("Undo"); break;                 // M4
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ---------- login ----------
void login(App& app) {
    string id = readLine("ID: ");
    string password = readLine("Password: ");

    if (id == ADMIN_ID && password == ADMIN_PASSWORD) {
        adminMenu(app);
        return;
    }

    DonorNode* donor = app.donorById.search(id);
    if (donor != nullptr && donor->data.password == password) {
        donorMenu(app, donor);
        return;
    }

    Hospital* hospital = app.hospitals.findById(id);
    if (hospital != nullptr && hospital->password == password) {
        if (!hospital->approved) {
            cout << "Your hospital is waiting for Admin approval.\n";
            return;
        }
        hospitalMenu(app, hospital);
        return;
    }

    cout << "Wrong ID or password.\n";
}

int main() {
    App app;
    app.files.loadAll(app.map, app.regions, app.donors, app.donorById,
                      app.donorsByGroup, app.hospitals, app.requests);

    int choice;
    do {
        cout << "\n===== BLOOD DONOR FINDER =====\n"
             << "1. Register as Donor\n"
             << "2. Register as Hospital\n"
             << "3. Login\n"
             << "0. Exit\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: registerDonor(app); break;
            case 2: registerHospital(app); break;
            case 3: login(app); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    app.files.saveAll(app.map, app.donors, app.hospitals, app.requests);
    cout << "Data saved. Goodbye!\n";
    return 0;
}
