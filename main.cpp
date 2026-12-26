// main.cpp -- joins the Booking, Tracking and Billing modules through one menu
#include <iostream>
#include <limits>
#include "courier.h"
#include "Billing/Billing.h"
#include "Billing/FileManager.h"
#include "Tracking/tracking.h"
#include "Booking/Booking.h"
using namespace std;

// Throws away the rest of the typed line, so a later getline() does not read an empty line.
// Every module that uses getline() depends on this being called after cin >> value.
static void clearLine() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Billing option 1: show the delivery cost for a weight (does not save anything)
void checkCharge() {
    Courier c;
    cout << "Enter parcel weight (kg): ";
    cin >> c.weight;
    clearLine();
    if (!Billing::applyCharge(c)) {
        cout << "Invalid weight. It must be more than 0.\n";
        return;
    }
    Billing::displayCost(c);
}

// Billing option 2: print the receipt of a saved booking
void printReceipt() {
    int id = 0;
    Courier c;
    cout << "Enter tracking ID: ";
    cin >> id;
    clearLine();
    if (FileManager::findCourier(id, c))
        Billing::generateReceipt(c);
    else
        cout << "No courier found with tracking ID " << id << ".\n";
}

int main() {
    FileManager::init();        // makes sure data/couriers.dat exists
    int choice = -1;

    do {
        cout << "\n===== COURIER MANAGEMENT SYSTEM =====\n";
        cout << "1. Book new courier\n";            // Booking (done)
        cout << "2. View all couriers\n";           // Booking (done)
        cout << "3. Track courier\n";               // Tracking member
        cout << "4. Update courier / status\n";     // Tracking member
        cout << "5. Delete courier\n";              // Tracking member
        cout << "6. Calculate delivery charge\n";   // Billing (done)
        cout << "7. Print booking receipt\n";       // Billing (done)
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {                     // letters typed instead of a number
            if (cin.eof()) break;                   // input closed
            choice = -1;
        }
        clearLine();

        switch (choice) {
            case 1:  bookCourier();      break;
            case 2:  viewAllCouriers(); break;
            case 3:
            case 4:
            case 5:  trackingMenu(); break;         // Tracking menu has track / update / status / delete
            case 6:  checkCharge();  break;
            case 7:  printReceipt(); break;
            case 0:  cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}