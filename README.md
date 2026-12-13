# courier-management-system
2nd sem project
# Courier Management System

A console-based Courier Management System developed using C++ for BCA 2nd Semester.

## Group Members

1. Ashika Bhurtel – Booking and Customer Management
2. Diya Kumal – Tracking and Delivery Management
3. Shraddha Gajurel – Billing and File Management

## Technologies
- C++
- VS Code
- Git and GitHub
- File Handling

## Main Features
- Add New Courier
- View All Couriers
- Search and Track Courier
- Update Courier Details
- Update Delivery Status
- Delete Courier Record
- Calculate Delivery Charges
- Generate Booking Receipt
## Billing and File Management Module

This module calculates delivery charges, shows the total cost, generates the booking receipt, and handles all file storage for the project.

### Files

| File | Purpose |
|---|---|
| `Billing/Billing.h`, `Billing/Billing.cpp` | Charge calculation, cost display, booking receipt |
| `Billing/FileManager.h`, `Billing/FileManager.cpp` | Saving and loading records in `data/couriers.dat` |
| `Billing/test_billing.cpp` | Test program for this module |

### Billing

| Parcel weight | Delivery charge |
|---|---|
| Up to 1 kg | NPR 100 |
| Above 1 kg, up to 5 kg | NPR 150 |
| Above 5 kg | NPR 200 + NPR 30 for each extra kg (a part of a kg counts as a full kg) |

The charge is calculated automatically from the parcel weight and stored in the `deliveryCharge` field of the shared `Courier` record.

Functions in the `Billing` class:
- `calculateCharge(weight)`: returns the charge for a weight (returns -1 for an invalid weight)
- `applyCharge(c)`: calculates the charge and stores it in the courier record
- `displayCost(c)`: shows the total delivery cost
- `generateReceipt(c)`: prints the receipt with tracking ID, sender name, receiver name, parcel weight, delivery charge and booking status

### File Management

All courier records are stored in `data/couriers.dat`, one fixed-size `Courier` record after another. The data stays available after the program closes. Existing records are never overwritten by accident: new records are only added at the end, and a duplicate tracking ID is refused.

Functions in the `FileManager` class:
- `init()`: makes sure the data file exists (creates the `data` folder if needed)
- `getNextID()`: gives the next unused tracking ID (starting at 1001)
- `idExists(id)`: checks whether a tracking ID is already stored
- `saveCourier(c)`: adds a new record
- `findCourier(id, c)`: reads one record by tracking ID
- `loadAll()`: reads all records
- `updateCourier(c)`: replaces one existing record
- `saveAll(list)`: rewrites the whole file (used after a record is deleted)

### Testing

Compile and run the module test from the project root:

```
g++ -std=c++11 -I. -IBilling Billing/test_billing.cpp courier.cpp Billing/Billing.cpp Billing/FileManager.cpp -o test_billing.exe
.\test_billing.exe
```

The test checks the charges at the weight limits (0.5, 1, 1.01, 5, 5.5, 6, 10 kg and invalid weights), saving a record, refusing a duplicate, printing a receipt, finding and updating a record, and keeping the data after the program is run again.