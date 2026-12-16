// Blood Donor Finder - CS214 DSA Semester Project
// Owner: Member 1 (menus and wiring)
#include <iostream>
#include <string>
#include <limits>
#include <cstdio>
#include <cstdlib>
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

// ======================= input helpers =======================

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

// keeps asking until the answer is not empty
string readNonEmpty(const string& prompt) {
    string s = readLine(prompt);
    while (s.empty())
        s = readLine("This cannot be empty. " + prompt);
    return s;
}

bool readYesNo(const string& prompt) {
    string s = readLine(prompt + " (y/n): ");
    return s == "y" || s == "Y";
}

// asks until it gets a valid blood group such as B+ or AB-
string readBloodGroup(const string& prompt) {
    string g = readLine(prompt);
    while (GroupIndex::groupIndex(g) == -1)
        g = readLine("Invalid. Enter one of O- O+ A- A+ B- B+ AB- AB+: ");
    return g;
}

// asks until it gets a city that exists on the map
string readCity(App& app, const string& prompt) {
    string c = readLine(prompt);
    while (app.map.cityIndex(c) == -1) {
        cout << "Unknown city. Cities on the map:";
        for (int i = 0; i < app.map.getCityCount(); i++)
            cout << " " << app.map.getCityName(i);
        cout << endl;
        c = readLine(prompt);
    }
    return c;
}

// asks until it gets a valid date that is not in the future
Date readPastDate(const string& prompt) {
    cout << prompt << endl;
    while (true) {
        int d = readInt("  Day: ");
        int m = readInt("  Month: ");
        int y = readInt("  Year: ");
        Date date(d, m, y);
        if (d >= 1 && d <= 31 && m >= 1 && m <= 12 && y >= 1900 &&
            daysBetween(date, today()) >= 0)
            return date;
        cout << "Invalid date (it cannot be in the future). Try again." << endl;
    }
}

// true if the text is exactly `len` digits
bool allDigits(const string& s, int len) {
    if ((int)s.length() != len)
        return false;
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] < '0' || s[i] > '9')
            return false;
    return true;
}

void saveAll(App& app) {
    app.files.saveAll(app.map, app.donors, app.hospitals, app.requests);
}

// ======================= IDs =======================

// next free ID such as "D-005": one more than the biggest number in use
string nextDonorId(App& app) {
    int biggest = 0;
    for (DonorNode* n = app.donors.getHead(); n != nullptr; n = n->next) {
        int num = atoi(n->data.id.substr(2).c_str());
        if (num > biggest)
            biggest = num;
    }
    char buf[16];
    snprintf(buf, sizeof(buf), "D-%03d", biggest + 1);
    return buf;
}

string nextHospitalId(App& app) {
    int biggest = 0;
    for (HospitalNode* n = app.hospitals.getHead(); n != nullptr; n = n->next) {
        int num = atoi(n->data.id.substr(2).c_str());
        if (num > biggest)
            biggest = num;
    }
    char buf[16];
    snprintf(buf, sizeof(buf), "H-%03d", biggest + 1);
    return buf;
}

// ======================= donor add / remove =======================

// puts a donor into every structure that indexes donors
DonorNode* addDonor(App& app, const Donor& d) {
    DonorNode* node = app.donors.insertAtEnd(d);
    app.donorById.insert(d.id, node);
    app.donorsByGroup.add(node);
    app.regions.addDonor(d.city, d.area);
    return node;
}

// removes a donor from every structure: indexes FIRST, then the list
void removeDonor(App& app, DonorNode* node) {
    app.donorById.remove(node->data.id);
    app.donorsByGroup.remove(node);
    app.regions.removeDonor(node->data.city, node->data.area);
    app.donors.removeNode(node);
}

// ======================= registration =======================

void registerDonor(App& app) {
    cout << "\n--- Register as Donor ---\n";
    Donor d;
    d.name = readNonEmpty("Full name: ");

    d.cnic = readLine("CNIC (13 digits, no dashes): ");
    while (!allDigits(d.cnic, 13))
        d.cnic = readLine("CNIC must be exactly 13 digits: ");
    for (DonorNode* n = app.donors.getHead(); n != nullptr; n = n->next) {
        if (n->data.cnic == d.cnic) {
            cout << "A donor with this CNIC is already registered." << endl;
            return;
        }
    }

    d.age = readInt("Age: ");
    if (d.age < 18 || d.age > 60) {
        cout << "Donors must be between 18 and 60 years old." << endl;
        return;
    }

    d.phone = readNonEmpty("Phone: ");
    d.bloodGroup = readBloodGroup("Blood group (e.g. B+): ");
    d.city = readCity(app, "City: ");
    d.area = readNonEmpty("Area (e.g. Hayatabad): ");
    d.password = readNonEmpty("Choose a password: ");

    if (readYesNo("Have you donated blood before?"))
        d.lastDonation = readPastDate("Date of your last donation:");

    d.id = nextDonorId(app);
    addDonor(app, d);

    Action a;
    a.type = ADD_DONOR;
    a.donorId = d.id;
    app.undo.push(a);

    saveAll(app);
    cout << "Registered! Your donor ID is " << d.id << ". Use it to log in." << endl;
}

void registerHospital(App& app) {
    cout << "\n--- Register as Hospital ---\n";
    Hospital h;
    h.name = readNonEmpty("Hospital name: ");
    h.city = readCity(app, "City: ");
    h.password = readNonEmpty("Choose a password: ");
    h.approved = false;
    h.id = nextHospitalId(app);

    app.hospitals.insert(h);
    saveAll(app);
    cout << "Registered! Your hospital ID is " << h.id
         << ". You can log in once the Admin approves it." << endl;
}

// ======================= donor menu =======================

void updateProfile(App& app, DonorNode* me) {
    cout << "\n1. Phone  2. City and area  3. Password  0. Back\n";
    int choice = readInt("Change: ");
    if (choice == 1) {
        me->data.phone = readNonEmpty("New phone: ");
    } else if (choice == 2) {
        app.regions.removeDonor(me->data.city, me->data.area);
        me->data.city = readCity(app, "New city: ");
        me->data.area = readNonEmpty("New area: ");
        app.regions.addDonor(me->data.city, me->data.area);
    } else if (choice == 3) {
        me->data.password = readNonEmpty("New password: ");
    } else {
        return;
    }
    saveAll(app);
    cout << "Profile updated." << endl;
}

void checkEligibility(DonorNode* me) {
    Donor& d = me->data;
    if (!d.available) {
        cout << "You are marked unavailable. Turn availability on to receive requests." << endl;
    } else if (d.isEligible(today())) {
        cout << "You are eligible to donate today." << endl;
    } else {
        cout << "Not eligible yet: your last donation was on " << d.lastDonation.toString()
             << ". You can donate again from " << d.nextEligibleDate().toString() << "." << endl;
    }
}

// pending requests this donor's blood can help with
void requestsICanHelp(App& app, DonorNode* me) {
    int n = app.requests.pendingCount();
    if (n == 0) {
        cout << "There are no pending requests." << endl;
        return;
    }
    Request* pending = new Request[n];
    n = app.requests.getPending(pending, n);

    int shown = 0;
    for (int i = 0; i < n; i++) {
        if (!canDonate(me->data.bloodGroup, pending[i].bloodGroup))
            continue;
        Hospital* h = app.hospitals.findById(pending[i].hospitalId);
        cout << "Request " << pending[i].requestId << ": " << pending[i].bloodGroup
             << " needed at " << (h ? h->name : pending[i].hospitalId)
             << ", " << pending[i].city
             << (pending[i].emergency ? "  [EMERGENCY]" : "") << endl;
        shown++;
    }
    if (shown == 0)
        cout << "No pending request matches your blood group." << endl;
    delete[] pending;
}

void donorMenu(App& app, DonorNode* me) {
    int choice;
    do {
        cout << "\n--- Donor Menu (" << me->data.name << ") ---\n"
             << "1. View profile\n"
             << "2. Update profile\n"
             << "3. Toggle availability\n"
             << "4. Check eligibility\n"
             << "5. Requests I can help with\n"
             << "6. My donation history\n"
             << "0. Logout\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: me->data.display(); break;
            case 2: updateProfile(app, me); break;
            case 3:
                me->data.available = !me->data.available;
                saveAll(app);
                cout << "You are now " << (me->data.available ? "available." : "unavailable.") << endl;
                break;
            case 4: checkEligibility(me); break;
            case 5: requestsICanHelp(app, me); break;
            case 6:
                if (me->data.history.isEmpty())
                    cout << "No donations recorded yet." << endl;
                else
                    me->data.history.displayAll();
                break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ======================= hospital menu =======================

void printDonorLine(DonorNode* n) {
    cout << n->data.id << "  " << n->data.name << "  " << n->data.bloodGroup
         << "  " << n->data.phone << "  " << n->data.city << " / " << n->data.area << endl;
}

void searchInMyCity(App& app, Hospital* me) {
    string group = readBloodGroup("Patient's blood group: ");
    DonorNode* results[MAX_RESULTS];
    int n = searchCompatible(app.donorsByGroup, group, me->city, today(), results, MAX_RESULTS);
    if (n == 0) {
        cout << "No eligible donors in " << me->city << ". Try 'Find nearest donors'." << endl;
        return;
    }
    cout << n << " eligible donor(s) in " << me->city << ":" << endl;
    for (int i = 0; i < n; i++) {
        cout << "  ";
        printDonorLine(results[i]);
    }
}

void findNearest(App& app, Hospital* me) {
    string group = readBloodGroup("Patient's blood group: ");
    DonorNode* results[MAX_RESULTS];
    int km[MAX_RESULTS];
    int n = app.map.nearestDonors(app.donorsByGroup, group, me->city, today(),
                                  results, km, MAX_RESULTS);
    if (n == 0) {
        cout << "No eligible compatible donors anywhere on the map." << endl;
        return;
    }
    cout << "Nearest eligible donors to " << me->city << ":" << endl;
    for (int i = 0; i < n; i++) {
        cout << "  " << km[i] << " km  ";
        printDonorLine(results[i]);
    }
}

void postRequest(App& app, Hospital* me) {
    Request r;
    r.hospitalId = me->id;
    r.city = me->city;
    r.bloodGroup = readBloodGroup("Blood group needed: ");
    r.unitsNeeded = readInt("Units needed: ");
    if (r.unitsNeeded < 1) {
        cout << "Units must be at least 1." << endl;
        return;
    }
    r.emergency = readYesNo("Is this an emergency?");

    int id = app.requests.postRequest(r);
    if (id == -1)
        return;

    Action a;
    a.type = POST_REQUEST;
    a.requestId = id;
    app.undo.push(a);

    saveAll(app);
    cout << "Request " << id << " posted" << (r.emergency ? " as an EMERGENCY." : ".") << endl;
}

// copies a pending request into `out`; false if no pending request has that ID
bool findPending(App& app, int id, Request& out) {
    int n = app.requests.pendingCount();
    Request* pending = new Request[n];
    n = app.requests.getPending(pending, n);
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (pending[i].requestId == id) {
            out = pending[i];
            found = true;
        }
    }
    delete[] pending;
    return found;
}

void myRequests(App& app, Hospital* me) {
    int n = app.requests.pendingCount();
    Request* pending = new Request[n];
    n = app.requests.getPending(pending, n);
    int shown = 0;
    for (int i = 0; i < n; i++) {
        if (pending[i].hospitalId == me->id) {
            cout << "Request " << pending[i].requestId << ": " << pending[i].unitsNeeded
                 << " unit(s) of " << pending[i].bloodGroup
                 << (pending[i].emergency ? "  [EMERGENCY]" : "") << endl;
            shown++;
        }
    }
    if (shown == 0)
        cout << "You have no pending requests." << endl;
    delete[] pending;
}

void cancelMyRequest(App& app, Hospital* me) {
    int id = readInt("Request ID to cancel: ");
    Request r;
    if (!findPending(app, id, r) || r.hospitalId != me->id) {
        cout << "You have no pending request with that ID." << endl;
        return;
    }
    if (r.emergency) {
        cout << "Emergency requests cannot be cancelled." << endl;
        return;
    }
    app.requests.cancelRequest(id);
    saveAll(app);
    cout << "Request " << id << " cancelled." << endl;
}

void hospitalMenu(App& app, Hospital* me) {
    int choice;
    do {
        cout << "\n--- Hospital Menu (" << me->name << ", " << me->city << ") ---\n"
             << "1. Search compatible donors in my city\n"
             << "2. Find nearest donors (other cities)\n"
             << "3. Post blood request\n"
             << "4. View my pending requests\n"
             << "5. Cancel a request\n"
             << "0. Logout\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: searchInMyCity(app, me); break;
            case 2: findNearest(app, me); break;
            case 3: postRequest(app, me); break;
            case 4: myRequests(app, me); break;
            case 5: cancelMyRequest(app, me); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ======================= admin menu =======================

void approveHospitals(App& app) {
    app.hospitals.displayPending();
    string id = readLine("Hospital ID to approve or block (blank to go back): ");
    if (id.empty())
        return;
    Hospital* h = app.hospitals.findById(id);
    if (h == nullptr) {
        cout << "No hospital with that ID." << endl;
        return;
    }
    h->approved = readYesNo("Approve " + h->name + "? ('n' blocks it)");
    saveAll(app);
    cout << h->name << (h->approved ? " approved." : " blocked.") << endl;
}

// takes the next request (emergency first) and contacts donors one by one
void processNextRequest(App& app) {
    Request r;
    if (!app.requests.processNext(r)) {
        cout << "No pending requests." << endl;
        return;
    }
    Hospital* h = app.hospitals.findById(r.hospitalId);
    cout << "\nRequest " << r.requestId << ": " << r.unitsNeeded - r.unitsReceived
         << " unit(s) of " << r.bloodGroup << " for " << (h ? h->name : r.hospitalId)
         << ", " << r.city << (r.emergency ? "  [EMERGENCY]" : "") << endl;

    DonorNode* results[MAX_RESULTS];
    int km[MAX_RESULTS];
    int n = app.map.nearestDonors(app.donorsByGroup, r.bloodGroup, r.city, today(),
                                  results, km, MAX_RESULTS);
    ContactRotation rotation;
    for (int i = 0; i < n; i++)
        rotation.add(results[i]);

    while (r.unitsReceived < r.unitsNeeded && !rotation.isEmpty()) {
        DonorNode* d = rotation.nextDonor();
        cout << "\nContact: " << d->data.name << " (" << d->data.bloodGroup << "), "
             << d->data.phone << ", " << d->data.city << endl;
        cout << "1. Donated  2. Declined  3. No answer, next  0. Stop\n";
        int choice = readInt("Result: ");
        if (choice == 1) {
            Donation don;
            don.date = today();
            don.hospitalId = r.hospitalId;
            don.units = 1;
            d->data.history.push(don);
            d->data.lastDonation = today();
            r.unitsReceived++;
            rotation.remove(d);
            cout << "Recorded. " << r.unitsReceived << "/" << r.unitsNeeded << " units." << endl;
        } else if (choice == 2) {
            rotation.remove(d);
        } else if (choice == 0) {
            break;
        }
    }

    if (r.unitsReceived >= r.unitsNeeded) {
        app.requests.markFulfilled(r);
        cout << "Request " << r.requestId << " fulfilled." << endl;
    } else {
        app.requests.restore(r);
        cout << "Request " << r.requestId << " still needs "
             << r.unitsNeeded - r.unitsReceived << " unit(s); it is back in the queue." << endl;
    }
    saveAll(app);
}

void deleteUser(App& app) {
    string id = readLine("ID of the donor or hospital to delete: ");

    DonorNode* node = app.donorById.search(id);
    if (node != nullptr) {
        if (!readYesNo("Delete donor " + node->data.name + "?"))
            return;
        Action a;
        a.type = DELETE_DONOR;
        a.donorCopy = new Donor(node->data);   // a copy, so undo can bring it back
        app.undo.push(a);
        removeDonor(app, node);
        saveAll(app);
        cout << "Donor deleted." << endl;
        return;
    }

    if (app.hospitals.findById(id) != nullptr) {
        if (!readYesNo("Delete hospital " + id + "?"))
            return;
        app.hospitals.remove(id);
        saveAll(app);
        cout << "Hospital deleted." << endl;
        return;
    }

    cout << "No donor or hospital with that ID." << endl;
}

void reports(App& app) {
    cout << "\n1. Donors by name  2. By blood group  3. By last donation  4. Top donors\n";
    int choice = readInt("Report: ");
    if (choice == 1)      reportSorted(app.donors, BY_NAME);
    else if (choice == 2) reportSorted(app.donors, BY_BLOOD_GROUP);
    else if (choice == 3) reportSorted(app.donors, BY_LAST_DONATION);
    else if (choice == 4) topDonors(app.donors, 5);
}

void regionsMenu(App& app) {
    app.regions.display();
    string place = readLine("Count donors in a place (blank to go back): ");
    if (!place.empty())
        cout << place << ": " << app.regions.donorsIn(place) << " donor(s)" << endl;
}

void mapMenu(App& app) {
    app.map.displayMap();
    cout << "\n1. Add city  2. Add road  0. Back\n";
    int choice = readInt("Choice: ");
    if (choice == 1) {
        string province = readNonEmpty("Province: ");
        string city = readNonEmpty("City name: ");
        if (app.map.cityIndex(city) != -1) {
            cout << "That city is already on the map." << endl;
            return;
        }
        app.map.addCity(city, province);
        app.regions.addCity(province, city);
    } else if (choice == 2) {
        string a = readCity(app, "From city: ");
        string b = readCity(app, "To city: ");
        int km = readInt("Distance in km: ");
        if (km <= 0) {
            cout << "Distance must be positive." << endl;
            return;
        }
        app.map.addRoad(a, b, km);
    } else {
        return;
    }
    saveAll(app);
    cout << "Map updated." << endl;
}

void undoLast(App& app) {
    if (app.undo.isEmpty()) {
        cout << "Nothing to undo." << endl;
        return;
    }
    Action a = app.undo.pop();
    if (a.type == ADD_DONOR) {
        DonorNode* node = app.donorById.search(a.donorId);
        if (node != nullptr) {
            removeDonor(app, node);
            cout << "Undone: registration of " << a.donorId << "." << endl;
        }
    } else if (a.type == DELETE_DONOR) {
        addDonor(app, *a.donorCopy);
        cout << "Undone: deletion of " << a.donorCopy->id << "." << endl;
        delete a.donorCopy;
    } else if (a.type == POST_REQUEST) {
        if (app.requests.cancelRequest(a.requestId))
            cout << "Undone: request " << a.requestId << " removed." << endl;
        else
            cout << "Request " << a.requestId << " can't be undone (emergency or already processed)." << endl;
    }
    saveAll(app);
}

void adminMenu(App& app) {
    int choice;
    do {
        cout << "\n--- Admin Menu ---\n"
             << "1. Approve / block hospitals\n"
             << "2. Process next request (contact donors)\n"
             << "3. View all pending requests\n"
             << "4. Delete a donor or hospital\n"
             << "5. Reports\n"
             << "6. Donors per region\n"
             << "7. View / edit map\n"
             << "8. Undo last action\n"
             << "9. List all donors\n"
             << "0. Logout\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: approveHospitals(app); break;
            case 2: processNextRequest(app); break;
            case 3: app.requests.displayAll(); break;
            case 4: deleteUser(app); break;
            case 5: reports(app); break;
            case 6: regionsMenu(app); break;
            case 7: mapMenu(app); break;
            case 8: undoLast(app); break;
            case 9: app.donors.displayAll(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ======================= login =======================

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

// ======================= main =======================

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

    saveAll(app);

    // free the donor copies still held by undo actions
    while (!app.undo.isEmpty()) {
        Action a = app.undo.pop();
        if (a.type == DELETE_DONOR)
            delete a.donorCopy;
    }

    cout << "Data saved. Goodbye!\n";
    return 0;
}