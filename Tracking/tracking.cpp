// Tracking.cpp - Tracking and Delivery Management module
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include "Tracking.h"
using namespace std;

// Common data file (shared with other members)
static const char* FILE_NAME = "data/couriers.dat";
// Temporary file used only while deleting; removed afterwards
static const char* TEMP_FILE = "data/temp.dat";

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
}

// ---------------------------------------------------------
// Helper: overwrite the record having this tracking ID
// with the updated object. All other records stay as they are.
// ---------------------------------------------------------
static bool replaceRecord(const char* id, const Courier &updated) {
    fstream file(FILE_NAME, ios::in | ios::out | ios::binary);
    if (!file) return false;

    Courier c;
    while (true) {
        streampos pos = file.tellg();                 // position of this record
        if (!file.read((char*)&c, sizeof(c))) break;  // end of file
        if (strcmp(c.getTrackingID(), id) == 0) {
            file.seekp(pos);                          // go back to its start
            file.write((const char*)&updated, sizeof(updated));
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// ---------------------------------------------------------
// 1. Search courier by tracking ID
// ---------------------------------------------------------
bool searchCourier(const char* id, Courier &result) {
    ifstream file(FILE_NAME, ios::binary);
    if (!file) return false;                          // file missing or empty

    Courier c;
    while (file.read((char*)&c, sizeof(c))) {
        if (strcmp(c.getTrackingID(), id) == 0) {
            result = c;                               // give record back to caller
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// ---------------------------------------------------------
// 2. Display sender and receiver details
// ---------------------------------------------------------
void displaySenderReceiverDetails(const Courier &c) {
    cout << "\n--- Sender Details ---\n";
    cout << "Name    : " << c.getSenderName() << endl;
    cout << "Contact : " << c.getSenderContact() << endl;
    cout << "\n--- Receiver Details ---\n";
    cout << "Name    : " << c.getReceiverName() << endl;
    cout << "Contact : " << c.getReceiverContact() << endl;
}

// ---------------------------------------------------------
// 3. Display parcel information
// ---------------------------------------------------------
void displayParcelInfo(const Courier &c) {
    cout << "\n--- Parcel Information ---\n";
    cout << "Tracking ID      : " << c.getTrackingID() << endl;
    cout << "Pickup Address   : " << c.getPickupAddress() << endl;
    cout << "Delivery Address : " << c.getDeliveryAddress() << endl;
    cout << "Weight           : " << c.getWeight() << " kg" << endl;
    cout << "Delivery Charge  : " << c.getDeliveryCharge() << endl;
}

// ---------------------------------------------------------
// 4. Show current delivery status
// ---------------------------------------------------------
void showDeliveryStatus(const Courier &c) {
    cout << "\nCurrent Status : " << c.getDeliveryStatus() << endl;
}

// ---------------------------------------------------------
// Track a courier: search + show everything
// ---------------------------------------------------------
void trackCourier(const char* id) {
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
//    (press Enter to keep the old value; tracking ID and
//     charge are not editable here)
// ---------------------------------------------------------
bool updateCourierInfo(const char* id) {
    Courier c;
    if (!searchCourier(id, c)) {
        cout << "\nNo courier found with tracking ID: " << id << endl;
        return false;
    }

    cout << "\nLeave a field empty and press Enter to keep the old value.\n";
    char text[100];

    cout << "\nSender Name [" << c.getSenderName() << "]: ";
    readText("", text, 100);
    if (strlen(text) > 0) c.setSenderName(text);

    cout << "Sender Contact [" << c.getSenderContact() << "]: ";
    readText("", text, 100);
    if (strlen(text) > 0) c.setSenderContact(text);

    cout << "Receiver Name [" << c.getReceiverName() << "]: ";
    readText("", text, 100);
    if (strlen(text) > 0) c.setReceiverName(text);

    cout << "Receiver Contact [" << c.getReceiverContact() << "]: ";
    readText("", text, 100);
    if (strlen(text) > 0) c.setReceiverContact(text);

    cout << "Pickup Address [" << c.getPickupAddress() << "]: ";
    readText("", text, 100);
    if (strlen(text) > 0) c.setPickupAddress(text);

    cout << "Delivery Address [" << c.getDeliveryAddress() << "]: ";
    readText("", text, 100);
    if (strlen(text) > 0) c.setDeliveryAddress(text);

    cout << "Weight in kg [" << c.getWeight() << "]: ";
    readText("", text, 100);
    if (strlen(text) > 0 && atof(text) > 0) c.setWeight((float)atof(text));

    if (replaceRecord(id, c)) {
        cout << "\nCourier information updated successfully.\n";
        return true;
    }
    cout << "\nError: could not save the changes.\n";
    return false;
}

// ---------------------------------------------------------
// 6. Update delivery status
// ---------------------------------------------------------
bool updateDeliveryStatus(const char* id) {
    Courier c;
    if (!searchCourier(id, c)) {
        cout << "\nNo courier found with tracking ID: " << id << endl;
        return false;
    }

    // A finished courier should not be changed again
    if (strcmp(c.getDeliveryStatus(), "Delivered") == 0 ||
        strcmp(c.getDeliveryStatus(), "Cancelled") == 0) {
        cout << "\nStatus is already '" << c.getDeliveryStatus()
             << "'. It cannot be changed.\n";
        return false;
    }

    cout << "\nCurrent Status: " << c.getDeliveryStatus() << endl;
    cout << "Select new status:\n";
    for (int i = 0; i < STATUS_COUNT; i++)
        cout << "  " << i + 1 << ". " << statusList[i] << endl;
    cout << "Enter choice (1-" << STATUS_COUNT << "): ";

    char text[20];
    cin.getline(text, 20);
    int choice = atoi(text);

    if (choice < 1 || choice > STATUS_COUNT) {
        cout << "\nInvalid choice. Status not changed.\n";
        return false;
    }

    c.setDeliveryStatus(statusList[choice - 1]);

    if (replaceRecord(id, c)) {
        cout << "\nStatus updated to: " << statusList[choice - 1] << endl;
        return true;
    }
    cout << "\nError: could not save the new status.\n";
    return false;
}

// ---------------------------------------------------------
// 7. Delete courier record
//    Copies every OTHER record to a temp file, then replaces
//    the original file. The original is touched only after
//    the copy is complete.
// ---------------------------------------------------------
bool deleteCourier(const char* id) {
    Courier c;
    if (!searchCourier(id, c)) {
        cout << "\nNo courier found with tracking ID: " << id << endl;
        return false;
    }

    // Ask for confirmation
    char answer[10];
    cout << "\nDelete courier " << id << "? (y/n): ";
    cin.getline(answer, 10);
    if (answer[0] != 'y' && answer[0] != 'Y') {
        cout << "Delete cancelled.\n";
        return false;
    }

    ifstream in(FILE_NAME, ios::binary);
    ofstream out(TEMP_FILE, ios::binary);
    if (!in || !out) {
        cout << "\nError: could not open files. Nothing deleted.\n";
        return false;
    }

    // Copy all records except the one to delete
    while (in.read((char*)&c, sizeof(c))) {
        if (strcmp(c.getTrackingID(), id) != 0)
            out.write((char*)&c, sizeof(c));
    }
    in.close();
    out.close();

    // Replace the old file with the temp file
    if (remove(FILE_NAME) != 0) {
        cout << "\nError: could not replace data file. Nothing deleted.\n";
        remove(TEMP_FILE);
        return false;
    }
    rename(TEMP_FILE, FILE_NAME);

    cout << "\nCourier record deleted successfully.\n";
    return true;
}

// ---------------------------------------------------------
// Menu for this module (main program only calls this)
// ---------------------------------------------------------
void trackingMenu() {
    int choice;
    char id[30];
    char text[10];

    do {
        cout << "\n===== TRACKING & DELIVERY MANAGEMENT =====\n";
        cout << "1. Track / Search Courier\n";
        cout << "2. Update Courier Information\n";
        cout << "3. Update Delivery Status\n";
        cout << "4. Delete Courier Record\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin.getline(text, 10);
        choice = atoi(text);

        if (choice >= 1 && choice <= 4) {
            cout << "Enter Tracking ID: ";
            cin.getline(id, 30);
        }

        switch (choice) {
            case 1: trackCourier(id);        break;
            case 2: updateCourierInfo(id);   break;
            case 3: updateDeliveryStatus(id);break;
            case 4: deleteCourier(id);       break;
            case 0: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}