// test_billing.cpp -- OUR OWN test driver (not part of the final submission)
#include <iostream>
#include <cstring>
#include "courier.h"
#include "Billing.h"
#include "FileManager.h"
using namespace std;

int main() {
    FileManager::init();

    // 1. Billing boundary tests
    float w[] = {0.5, 1, 1.01, 5, 5.5, 6, 10, 0, -2};
    for (int i = 0; i < 9; i++)
        cout << "weight " << w[i] << " -> " << Billing::calculateCharge(w[i]) << "\n";

    // 2. Save + receipt
    Courier c;
    c.trackingID = FileManager::getNextID();
    strcpy(c.senderName, "Ram");
    strcpy(c.receiverName, "Sita");
    c.weight = 6.5;
    Billing::applyCharge(c);
    cout << "save: " << FileManager::saveCourier(c) << "\n";
    cout << "duplicate save (expect 0): " << FileManager::saveCourier(c) << "\n";
    Billing::displayCost(c);
    Billing::generateReceipt(c);

    // 3. Retrieve, update, count
    Courier r;
    cout << "find: " << FileManager::findCourier(c.trackingID, r) << " " << r.senderName << "\n";
    strcpy(r.deliveryStatus, "Delivered");
    cout << "update: " << FileManager::updateCourier(r) << "\n";
    FileManager::findCourier(c.trackingID, r);
    cout << "status now: " << r.deliveryStatus << "\n";
    cout << "records: " << FileManager::loadAll().size() << "\n";
    return 0;
}