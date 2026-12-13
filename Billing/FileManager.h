// FileManager.h  -- the ONLY code that touches data/couriers.dat
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include "courier.h"

class FileManager {
public:
    static const char *FILE_NAME;                       // "data/couriers.dat"

    static void  init();                                // makes data folder + empty file if missing
    static int   getNextID();                           // next unused tracking ID (starts at 1001)
    static bool  idExists(int id);
    static bool  saveCourier(const Courier &c);         // ADD one record (never overwrites)
    static bool  findCourier(int id, Courier &out);     // read one record by tracking ID
    static std::vector<Courier> loadAll();              // read every record
    static bool  updateCourier(const Courier &c);       // replace ONE record in place (same ID)
    static bool  saveAll(const std::vector<Courier> &list); // rewrite whole file (used after delete)
};

#endif