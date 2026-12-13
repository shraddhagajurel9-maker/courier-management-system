// courier.h  -- SHARED by all three members (do not change without telling the group)
#ifndef COURIER_H
#define COURIER_H

class Courier {
public:
    int   trackingID;
    char  senderName[50];
    char  senderContact[15];
    char  receiverName[50];
    char  receiverContact[15];
    char  pickupAddress[100];
    char  deliveryAddress[100];
    float weight;           // in kg
    float deliveryCharge;   // in NPR, filled by Billing
    char  deliveryStatus[20];

    Courier();              // constructor (defined in courier.cpp)
};

#endif