// booking.cpp - Booking and Customer Management module
// Uses the shared Courier record, Billing (charge + receipt) and FileManager (file access).
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <cstdlib>
#include <vector>
#include "Booking.h"
#include "Billing/Billing.h"
#include "Billing/FileManager.h"
using namespace std;

// ---------------------------------------------------------
// Helper: remove spaces at the start and end of a text
// ---------------------------------------------------------
static string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// ---------------------------------------------------------
// Helper: true if the text is only digits (a phone number)
// ---------------------------------------------------------
static bool onlyDigits(const string &s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

// ---------------------------------------------------------
// Helper: ask until the user types a non-empty text that fits the field.
// isPhone = true also checks that it is a 7-14 digit number.
// Returns false only when the input is closed (Ctrl+Z / Ctrl+D).
// ---------------------------------------------------------
static bool askField(const char *prompt, char *dest, int size, bool isPhone) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return false;          // input closed
        line = trim(line);

        if (line.empty()) {
            cout << "  This field cannot be empty. Try again.\n";
        } else if ((int)line.size() >= size) {
            cout << "  Too long (maximum " << size - 1 << " characters). Try again.\n";
        } else if (isPhone && (!onlyDigits(line) || line.size() < 7)) {
            cout << "  Enter digits only (at least 7). Try again.\n";
        } else {
            strcpy(dest, line.c_str());                 // safe: length checked above
            return true;
        }
    }
}

// ---------------------------------------------------------
// Helper: shorten a text so it fits a table column
// ---------------------------------------------------------
static string fit(const char *text, size_t width) {
    string s = text;
    if (s.size() > width) s = s.substr(0, width - 1) + ".";
    return s;
}

// ---------------------------------------------------------
// 1. Book a new courier
//    The tracking ID, the charge and the "Booked" status are all
//    filled automatically (FileManager / Billing / Courier constructor).
// ---------------------------------------------------------
void bookCourier() {
    Courier c;
    c.trackingID = FileManager::getNextID();            // next free ID, starts at 1001

    cout << "\n===== BOOK NEW COURIER =====\n";
    cout << "Tracking ID (automatic): " << c.trackingID << "\n\n";

    cout << "--- Sender ---\n";
    if (!askField("Sender Name       : ", c.senderName,      sizeof(c.senderName),      false)) return;
    if (!askField("Sender Contact    : ", c.senderContact,   sizeof(c.senderContact),   true))  return;

    cout << "\n--- Receiver ---\n";
    if (!askField("Receiver Name     : ", c.receiverName,    sizeof(c.receiverName),    false)) return;
    if (!askField("Receiver Contact  : ", c.receiverContact, sizeof(c.receiverContact), true))  return;

    cout << "\n--- Parcel ---\n";
    if (!askField("Pickup Address    : ", c.pickupAddress,   sizeof(c.pickupAddress),   false)) return;
    if (!askField("Delivery Address  : ", c.deliveryAddress, sizeof(c.deliveryAddress), false)) return;

    // Weight: keep asking until Billing accepts it (must be more than 0)
    while (true) {
        cout << "Parcel Weight (kg): ";
        string line;
        if (!getline(cin, line)) return;                // input closed
        line = trim(line);

        char *end = 0;
        double w = strtod(line.c_str(), &end);
        if (line.empty() || *end != '\0' || w <= 0) {
            cout << "  Invalid weight. Enter a number more than 0.\n";
            continue;
        }
        c.weight = (float)w;
        if (Billing::applyCharge(c))                    // charge is stored in c.deliveryCharge
            break;
        cout << "  Invalid weight. Enter a number more than 0.\n";
    }

    cout << "\n";
    Billing::displayCost(c);

    // Confirm before saving
    string answer;
    cout << "\nConfirm booking? (y/n): ";
    if (!getline(cin, answer)) return;
    answer = trim(answer);
    if (answer.empty() || (answer[0] != 'y' && answer[0] != 'Y')) {
        cout << "Booking cancelled. Nothing was saved.\n";
        return;
    }

    if (!FileManager::saveCourier(c)) {
        cout << "\nError: could not save the booking.\n";
        return;
    }

    cout << "\nCourier booked successfully! Tracking ID: " << c.trackingID << "\n";
    Billing::generateReceipt(c);
}

// ---------------------------------------------------------
// 2. View all couriers in a table
// ---------------------------------------------------------
void viewAllCouriers() {
    vector<Courier> all = FileManager::loadAll();

    if (all.empty()) {
        cout << "\nNo couriers have been booked yet.\n";
        return;
    }

    cout << "\n===== ALL COURIERS (" << all.size() << ") =====\n";
    cout << left
         << setw(7)  << "ID"
         << setw(19) << "Sender"
         << setw(19) << "Receiver"
         << setw(9)  << "Weight"
         << setw(11) << "Charge"
         << "Status\n";
    cout << string(78, '-') << "\n";

    cout << fixed << setprecision(2);
    for (size_t i = 0; i < all.size(); i++) {
        const Courier &c = all[i];
        cout << left
             << setw(7)  << c.trackingID
             << setw(19) << fit(c.senderName, 18)
             << setw(19) << fit(c.receiverName, 18)
             << setw(9)  << c.weight
             << setw(11) << c.deliveryCharge
             << c.deliveryStatus << "\n";
    }
    cout << string(78, '-') << "\n";
    cout << "Weight is in kg, Charge is in NPR.\n";
}