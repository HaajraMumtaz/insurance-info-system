#ifndef VEHICLESERVICE_H
#define VEHICLESERVICE_H

#include "Vehicle.h"
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Owns all vehicle-domain operations.
// ─────────────────────────────────────────────
class VehicleService {
public:
    bool            add(const Vehicle& v);
    Vehicle         get(const string& vehicleId);
    vector<Vehicle> getAll();
    vector<Vehicle> getByCustomer(const string& customerId);
    bool            exists(const string& vehicleId);
};

#endif // VEHICLESERVICE_H