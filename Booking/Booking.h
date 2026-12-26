// booking.h - Booking and Customer Management module
#ifndef BOOKING_H
#define BOOKING_H

#include "courier.h"   // shared Courier class (not modified)

// ---------- Functions the main program can call ----------
void bookCourier();       // asks for all details, calculates the charge, saves, prints receipt
void viewAllCouriers();   // shows every saved courier in one table

#endif