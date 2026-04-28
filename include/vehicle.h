#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  Vehicle — owned by a Customer
// ─────────────────────────────────────────────
class Vehicle {
public:
    string vehicleId;     // e.g. "V001"
    string customerId;    // owner
    string make;          // e.g. "Toyota"
    string model;         // e.g. "Corolla"
    int     year;         // manufacture year
    string plateNumber;   // registration plate
    string vehicleType;   // "Car" / "Motorcycle" / "Truck"

    Vehicle() : year(0) {}

    Vehicle(const string& vid,
            const string& cid,
            const string& mk,
            const string& mdl,
            int yr,
            const string& plate,
            const string& type)
        : vehicleId(vid), customerId(cid), make(mk),
          model(mdl), year(yr), plateNumber(plate),
          vehicleType(type) {}

    string toCSV() const;
    static Vehicle fromCSV(const string& line);
    void display() const;
};

#endif // VEHICLE_H