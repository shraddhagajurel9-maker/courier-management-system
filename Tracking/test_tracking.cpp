// Testing only - NOT part of the final project
#include <iostream>
#include <cstring>
#include "tracking.h"
#include "Billing/Billing.h"
#include "Billing/FileManager.h"
using namespace std;

// Adds 2 sample records so you can test without the booking module
void addSampleData() {
    Courier a, b;

    a.trackingID = FileManager::getNextID();
    strcpy(a.senderName, "Ram Sharma");    strcpy(a.senderContact, "9800000001");
    strcpy(a.receiverName, "Sita Rai");    strcpy(a.receiverContact, "9800000002");
    strcpy(a.pickupAddress, "Biratnagar"); strcpy(a.deliveryAddress, "Kathmandu");
    a.weight = 2.5;
    Billing::applyCharge(a);               // charge comes from Billing
    FileManager::saveCourier(a);

    b.trackingID = FileManager::getNextID();
    strcpy(b.senderName, "Hari Thapa");    strcpy(b.senderContact, "9800000003");
    strcpy(b.receiverName, "Gita Karki");  strcpy(b.receiverContact, "9800000004");
    strcpy(b.pickupAddress, "Dharan");     strcpy(b.deliveryAddress, "Pokhara");
    b.weight = 1.0;
    Billing::applyCharge(b);
    strcpy(b.deliveryStatus, "In Transit");
    FileManager::saveCourier(b);
}

int main() {
    FileManager::init();
    // addSampleData();   // un-comment ONCE, then comment again
    trackingMenu();
    return 0;
}