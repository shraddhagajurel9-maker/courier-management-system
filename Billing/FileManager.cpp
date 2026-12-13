// FileManager.cpp
#include "FileManager.h"
#include <fstream>
#include <cstdlib>
using namespace std;

const char *FileManager::FILE_NAME = "data/couriers.dat";

// Make sure data/couriers.dat exists. If the data folder is missing, create it.
// ios::app never erases an existing file, so old records are safe.
void FileManager::init() {
    ofstream f(FILE_NAME, ios::binary | ios::app);
    if (!f) {                           // could not open: the data folder is probably missing
        system("mkdir data");
        ofstream f2(FILE_NAME, ios::binary | ios::app);
    }
}

vector<Courier> FileManager::loadAll() {
    vector<Courier> list;
    ifstream f(FILE_NAME, ios::binary);
    Courier c;
    while (f.read((char *)&c, sizeof(Courier)))
        list.push_back(c);
    return list;
}

bool FileManager::findCourier(int id, Courier &out) {
    ifstream f(FILE_NAME, ios::binary);
    Courier c;
    while (f.read((char *)&c, sizeof(Courier))) {
        if (c.trackingID == id) {
            out = c;
            return true;
        }
    }
    return false;
}

bool FileManager::idExists(int id) {
    Courier temp;
    return findCourier(id, temp);
}

int FileManager::getNextID() {
    int maxID = 1000;                                   // first ID will be 1001
    ifstream f(FILE_NAME, ios::binary);
    Courier c;
    while (f.read((char *)&c, sizeof(Courier)))
        if (c.trackingID > maxID)
            maxID = c.trackingID;
    return maxID + 1;
}

bool FileManager::saveCourier(const Courier &c) {
    if (idExists(c.trackingID))
        return false;                                   // refuse duplicates
    ofstream f(FILE_NAME, ios::binary | ios::app);      // append at end only
    if (!f)
        return false;
    f.write((const char *)&c, sizeof(Courier));
    return true;
}

bool FileManager::updateCourier(const Courier &c) {
    fstream f(FILE_NAME, ios::binary | ios::in | ios::out);
    if (!f)
        return false;
    Courier temp;
    while (f.read((char *)&temp, sizeof(Courier))) {
        if (temp.trackingID == c.trackingID) {
            f.seekp(-(streamoff)sizeof(Courier), ios::cur);   // go back one record
            f.write((const char *)&c, sizeof(Courier));
            return true;
        }
    }
    return false;                                       // ID not found, nothing changed
}

bool FileManager::saveAll(const vector<Courier> &list) {
    ofstream f(FILE_NAME, ios::binary | ios::trunc);    // intentional full rewrite
    if (!f)
        return false;
    for (size_t i = 0; i < list.size(); i++)
        f.write((const char *)&list[i], sizeof(Courier));
    return true;
}