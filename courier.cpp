// courier.cpp
#include "courier.h"
#include <cstring>

// Constructor: every record starts empty and safe
Courier::Courier() {
    trackingID = 0;
    senderName[0] = senderContact[0] = receiverName[0] = '\0';
    receiverContact[0] = pickupAddress[0] = deliveryAddress[0] = '\0';
    weight = 0;
    deliveryCharge = 0;
    strcpy(deliveryStatus, "Booked");
}