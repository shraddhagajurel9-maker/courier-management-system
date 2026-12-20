// Tracking.h - Tracking and Delivery Management module
#ifndef TRACKING_H
#define TRACKING_H

#include "Courier.h"   // shared Courier class (not modified)

// ---------- Functions the main program can call ----------
void trackingMenu();                                    // full menu for this module
bool searchCourier(const char* id, Courier &result);    // find by tracking ID
void trackCourier(const char* id);                      // show all details of one courier
void displaySenderReceiverDetails(const Courier &c);
void displayParcelInfo(const Courier &c);
void showDeliveryStatus(const Courier &c);
bool updateCourierInfo(const char* id);                 // edit sender/receiver/address/weight
bool updateDeliveryStatus(const char* id);              // change status
bool deleteCourier(const char* id);                     // remove record

#endif