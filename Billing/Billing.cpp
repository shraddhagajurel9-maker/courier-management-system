// Billing.cpp
#include "Billing.h"
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// Rates in one place, so they are easy to change and explain
const float UPTO_1KG_CHARGE   = 100;
const float UPTO_5KG_CHARGE   = 150;
const float ABOVE_5KG_BASE    = 200;
const float EXTRA_PER_KG      = 30;

float Billing::calculateCharge(float weight) {
    if (weight <= 0)
        return -1;                       // invalid weight

    if (weight <= 1)
        return UPTO_1KG_CHARGE;          // up to 1 kg
    if (weight <= 5)
        return UPTO_5KG_CHARGE;          // above 1 kg, up to 5 kg

    // Above 5 kg: 200 + 30 for every extra kg (a part of a kg counts as a full kg)
    int extraKg = (int)ceil(weight - 5);
    return ABOVE_5KG_BASE + extraKg * EXTRA_PER_KG;
}

bool Billing::applyCharge(Courier &c) {
    float charge = calculateCharge(c.weight);
    if (charge < 0)
        return false;
    c.deliveryCharge = charge;           // stored in the shared record
    return true;
}

void Billing::displayCost(const Courier &c) {
    cout << fixed << setprecision(2);
    cout << "Parcel weight      : " << c.weight << " kg\n";
    cout << "Total delivery cost: NPR " << c.deliveryCharge << "\n";
}

void Billing::generateReceipt(const Courier &c) {
    cout << fixed << setprecision(2);
    cout << "\n=====================================\n";
    cout << "        COURIER BOOKING RECEIPT      \n";
    cout << "=====================================\n";
    cout << left << setw(18) << "Tracking ID"     << ": " << c.trackingID    << "\n";
    cout << left << setw(18) << "Sender Name"     << ": " << c.senderName    << "\n";
    cout << left << setw(18) << "Receiver Name"   << ": " << c.receiverName  << "\n";
    cout << left << setw(18) << "Parcel Weight"   << ": " << c.weight << " kg\n";
    cout << left << setw(18) << "Delivery Charge" << ": NPR " << c.deliveryCharge << "\n";
    cout << left << setw(18) << "Booking Status"  << ": " << c.deliveryStatus << "\n";
    cout << "=====================================\n";
}