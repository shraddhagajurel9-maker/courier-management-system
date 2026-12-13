// Billing.h  -- Billing module (charge calculation, cost display, receipt)
#ifndef BILLING_H
#define BILLING_H

#include "courier.h"

class Billing {
public:
    // Returns the charge for a weight (kg). Returns -1 if weight is invalid.
    static float calculateCharge(float weight);

    // Calculates the charge and stores it inside the courier record.
    // Returns true on success, false if the weight is invalid.
    static bool applyCharge(Courier &c);

    // Shows the total delivery cost on screen.
    static void displayCost(const Courier &c);

    // Prints the booking receipt on screen.
    static void generateReceipt(const Courier &c);
};

#endif