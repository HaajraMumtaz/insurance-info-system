#include "../include/Workshop.h"
#include <sstream>
#include <iostream>

using namespace std;

// Format: workshopId,name,address,phone,isRegistered(1/0)
string Workshop::toCSV() const {
    return workshopId + "," + name + "," + address + "," +
           phone + "," + (isRegistered ? "1" : "0");
}

Workshop Workshop::fromCSV(const string& line) {
    stringstream ss(line);
    string token;
    Workshop w;

    getline(ss, w.workshopId, ',');
    getline(ss, w.name,       ',');
    getline(ss, w.address,    ',');
    getline(ss, w.phone,      ',');
    getline(ss, token,        ',');
    w.isRegistered = (token == "1");

    return w;
}

void Workshop::display() const {
    cout << "  Workshop ID : " << workshopId  << "\n"
         << "  Name        : " << name        << "\n"
         << "  Address     : " << address     << "\n"
         << "  Phone       : " << phone       << "\n"
         << "  Status      : " << (isRegistered ? "Registered" : "Not Registered") << "\n";
}