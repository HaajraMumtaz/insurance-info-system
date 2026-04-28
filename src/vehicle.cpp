#include "../include/Vehicle.h"
#include <sstream>
#include <iostream>

using namespace std;

// Format: vehicleId,customerId,make,model,year,plateNumber,vehicleType
string Vehicle::toCSV() const {
    return vehicleId   + "," + customerId  + "," +
           make        + "," + model       + "," +
           to_string(year) + "," + plateNumber + "," + vehicleType;
}

Vehicle Vehicle::fromCSV(const string& line) {
    stringstream ss(line);
    string token;
    Vehicle v;

    getline(ss, v.vehicleId,    ',');
    getline(ss, v.customerId,   ',');
    getline(ss, v.make,         ',');
    getline(ss, v.model,        ',');
    getline(ss, token,          ',');
    v.year = stoi(token);
    getline(ss, v.plateNumber,  ',');
    getline(ss, v.vehicleType,  ',');

    return v;
}

void Vehicle::display() const {
    cout << "  Vehicle ID  : " << vehicleId   << "\n"
         << "  Owner ID    : " << customerId  << "\n"
         << "  Make/Model  : " << make << " " << model << "\n"
         << "  Year        : " << year        << "\n"
         << "  Plate No.   : " << plateNumber << "\n"
         << "  Type        : " << vehicleType << "\n";
}