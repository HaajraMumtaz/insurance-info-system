#include "services/VehicleService.h"
#include "FileManager.h"

using namespace std;

bool VehicleService::add(const Vehicle& v) {
    auto list = FileManager::loadVehicles();
    list.push_back(v);
    FileManager::saveVehicles(list);
    return true;
}

Vehicle VehicleService::get(const string& vehicleId) {
    for (auto& v : FileManager::loadVehicles())
        if (v.vehicleId == vehicleId) return v;
    return Vehicle();
}

vector<Vehicle> VehicleService::getAll() {
    return FileManager::loadVehicles();
}

vector<Vehicle> VehicleService::getByCustomer(const string& customerId) {
    vector<Vehicle> result;
    for (auto& v : FileManager::loadVehicles())
        if (customerId.empty() || v.customerId == customerId)
            result.push_back(v);
    return result;
}

bool VehicleService::exists(const string& vehicleId) {
    for (auto& v : FileManager::loadVehicles())
        if (v.vehicleId == vehicleId) return true;
    return false;
}