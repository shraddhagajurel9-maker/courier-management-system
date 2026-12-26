// tracking.cpp - Tracking and Delivery Management module
// Uses the shared Courier record, Billing (charge) and FileManager (file access).
#include <iostream>
#include<string>
#include <cstring>
#include <cstdlib>
#include <vector>
#include "tracking.h"
#include "Billing/Billing.h"
#include "Billing/FileManager.h"
using namespace std;

// The 5 allowed delivery statuses
static const int STATUS_COUNT = 5;
static const char* statusList[STATUS_COUNT] = {
    "Booked", "In Transit", "Out for Delivery", "Delivered", "Cancelled"
};

// ---------------------------------------------------------
// Helper: show a prompt and read a line of text.
// If the user just presses Enter, buffer becomes empty.
// ---------------------------------------------------------
static void readText(const char* prompt, char* buffer, int size) {
    cout << prompt;
    cin.getline(buffer, size);
    if (!cin) {                 // line too long or input closed: recover
        cin.clear();
        if (cin.rdbuf()->in_avail() > 0) cin.ignore(1000, '\n');
        buffer[size - 1] = '\0';
    }
}

// ---------------------------------------------------------
// Helper: read a whole number (tracking ID or menu choice)
// Returns 0 when the input is not a number.
// ---------------------------------------------------------
static int readInt(const char* prompt) {
    char text[30];
    readText(prompt, text, 30);
    return atoi(text);
}

// ---------------------------------------------------------
// Helper: copy text into a fixed-size field without overflow
// ---------------------------------------------------------
static void copyText(char* dest, int destSize, const char* src) {
    strncpy(dest, src, destSize - 1);
    dest[destSize - 1] = '\0';
}

// ---------------------------------------------------------
// 1. Search courier by tracking ID (file access is FileManager's job)
// ---------------------------------------------------------
bool searchCourier(int id, Courier &result) {
    return FileManager::findCourier(id, result);
}

// ---------------------------------------------------------
// 2. Display sender and receiver details
// ---------------------------------------------------------
void displaySenderReceiverDetails(const Courier &c) {
    cout << "\n--- Sender Details ---\n";
    cout << "Name    : " << c.senderName << endl;
    cout << "Contact : " << c.senderContact << endl;
    cout << "\n--- Receiver Details ---\n";
    cout << "Name    : " << c.receiverName << endl;
    cout << "Contact : " << c.receiverContact << endl;
}

// ---------------------------------------------------------
// 3. Display parcel information
// ---------------------------------------------------------
void displayParcelInfo(const Courier &c) {
    cout << "\n--- Parcel Information ---\n";
    cout << "Tracking ID      : " << c.trackingID << endl;
    cout << "Pickup Address   : " << c.pickupAddress << endl;
    cout << "Delivery Address : " << c.deliveryAddress << endl;
    cout << "Weight           : " << c.weight << " kg" << endl;
    cout << "Delivery Charge  : NPR " << c.deliveryCharge << endl;
}

// ---------------------------------------------------------
// 4. Show current delivery status
// ---------------------------------------------------------
void showDeliveryStatus(const Courier &c) {
    cout << "\nCurrent Status : " << c.deliveryStatus << endl;
}

// ---------------------------------------------------------
// Track a courier: search + show everything
// ---------------------------------------------------------
void trackCourier(int id) {
    Courier c;
    if (!searchCourier(id, c)) {
        cout << "\nNo courier found with tracking ID: " << id << endl;
        return;
    }
    displaySenderReceiverDetails(c);
    displayParcelInfo(c);
    showDeliveryStatus(c);
}

// ---------------------------------------------------------
// 5. Update courier information
//    (press Enter to keep the old value; tracking ID is not
//     editable. If the weight changes, the charge is
//     recalculated by Billing so the receipt stays correct.)
// ---------------------------------------------------------
bool updateCourierInfo(int id) {
    Courier c;
    if (!searchCourier(id, c)) {
        cout << "\nNo courier found with tracking ID: " << id << endl;
        return false;
    }

    cout << "\nLeave a field empty and press Enter to keep the old value.\n";
    char text[100];

    readText((string("\nSender Name [") + c.senderName + "]: ").c_str(), text, 100);
    if (strlen(text) > 0) copyText(c.senderName, sizeof(c.senderName), text);

    readText((string("Sender Contact [") + c.senderContact + "]: ").c_str(), text, 100);
    if (strlen(text) > 0) copyText(c.senderContact, sizeof(c.senderContact), text);

    readText((string("Receiver Name [") + c.receiverName + "]: ").c_str(), text, 100);
    if (strlen(text) > 0) copyText(c.receiverName, sizeof(c.receiverName), text);

    readText((string("Receiver Contact [") + c.receiverContact + "]: ").c_str(), text, 100);
    if (strlen(text) > 0) copyText(c.receiverContact, sizeof(c.receiverContact), text);

    readText((string("Pickup Address [") + c.pickupAddress + "]: ").c_str(), text, 100);
    if (strlen(text) > 0) copyText(c.pickupAddress, sizeof(c.pickupAddress), text);

    readText((string("Delivery Address [") + c.deliveryAddress + "]: ").c_str(), text, 100);
    if (strlen(text) > 0) copyText(c.deliveryAddress, sizeof(c.deliveryAddress), text);

    cout << "Weight in kg [" << c.weight << "]: ";
    readText("", text, 100);
    bool weightChanged = false;
    if (strlen(text) > 0 && atof(text) > 0) {
        c.weight = (float)atof(text);
        weightChanged = true;
    }

    if (weightChanged)
        Billing::applyCharge(c);            // new weight -> new delivery charge

    if (FileManager::updateCourier(c)) {
        cout << "\nCourier information updated successfully.\n";
        if (weightChanged)
            cout << "Delivery charge recalculated: NPR " << c.deliveryCharge << endl;
        return true;
    }
    cout << "\nError: could not save the changes.\n";
    return false;
}

// ---------------------------------------------------------
// 6. Update delivery status
// ---------------------------------------------------------
bool updateDeliveryStatus(int id) {
    Courier c;
    if (!searchCourier(id, c)) {
        cout << "\nNo courier found with tracking ID: " << id << endl;
        return false;
    }

    // A finished courier should not be changed again
    if (strcmp(c.deliveryStatus, "Delivered") == 0 ||
        strcmp(c.deliveryStatus, "Cancelled") == 0) {
        cout << "\nStatus is already '" << c.deliveryStatus
             << "'. It cannot be changed.\n";
        return false;
    }

    cout << "\nCurrent Status: " << c.deliveryStatus << endl;
    cout << "Select new status:\n";
    for (int i = 0; i < STATUS_COUNT; i++)
        cout << "  " << i + 1 << ". " << statusList[i] << endl;

    int choice = readInt("Enter choice (1-5): ");
    if (choice < 1 || choice > STATUS_COUNT) {
        cout << "\nInvalid choice. Status not changed.\n";
        return false;
    }

    copyText(c.deliveryStatus, sizeof(c.deliveryStatus), statusList[choice - 1]);

    if (FileManager::updateCourier(c)) {
        cout << "\nStatus updated to: " << statusList[choice - 1] << endl;
        return true;
    }
    cout << "\nError: could not save the new status.\n";
    return false;
}

// ---------------------------------------------------------
// 7. Delete courier record
//    Loads all records, leaves out the one to delete, and
//    rewrites the file through FileManager::saveAll.
// ---------------------------------------------------------
bool deleteCourier(int id) {
    Courier c;
    if (!searchCourier(id, c)) {
        cout << "\nNo courier found with tracking ID: " << id << endl;
        return false;
    }

    // Ask for confirmation
    char answer[10];
    readText(("\nDelete courier " + to_string(id) + "? (y/n): ").c_str(), answer, 10);
    if (answer[0] != 'y' && answer[0] != 'Y') {
        cout << "Delete cancelled.\n";
        return false;
    }

    vector<Courier> all = FileManager::loadAll();
    vector<Courier> keep;
    for (size_t i = 0; i < all.size(); i++)
        if (all[i].trackingID != id)
            keep.push_back(all[i]);

    if (!FileManager::saveAll(keep)) {
        cout << "\nError: could not rewrite the data file. Nothing deleted.\n";
        return false;
    }

    cout << "\nCourier record deleted successfully.\n";
    return true;
}

// ---------------------------------------------------------
// Menu for this module (main program only calls this)
// ---------------------------------------------------------
void trackingMenu() {
    int choice;

    do {
        cout << "\n===== TRACKING & DELIVERY MANAGEMENT =====\n";
        cout << "1. Track / Search Courier\n";
        cout << "2. Update Courier Information\n";
        cout << "3. Update Delivery Status\n";
        cout << "4. Delete Courier Record\n";
        cout << "0. Back\n";
        choice = readInt("Enter choice: ");
        if (!cin) return;                       // input closed

        if (choice >= 1 && choice <= 4) {
            int id = readInt("Enter Tracking ID: ");
            switch (choice) {
                case 1: trackCourier(id);         break;
                case 2: updateCourierInfo(id);    break;
                case 3: updateDeliveryStatus(id); break;
                case 4: deleteCourier(id);        break;
            }
        } else if (choice != 0) {
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}