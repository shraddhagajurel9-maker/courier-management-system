// tracking.h - Tracking and Delivery Management module
#ifndef TRACKING_H
#define TRACKING_H

#include "courier.h"   // shared Courier class (not modified)

// ---------- Functions the main program can call ----------
void trackingMenu();                                    // full menu for this module
bool searchCourier(int id, Courier &result);            // find by tracking ID
void trackCourier(int id);                              // show all details of one courier
void displaySenderReceiverDetails(const Courier &c);
void displayParcelInfo(const Courier &c);
void showDeliveryStatus(const Courier &c);
bool updateCourierInfo(int id);                         // edit sender/receiver/address/weight
bool updateDeliveryStatus(int id);                      // change status
bool deleteCourier(int id);                             // remove record

#endif