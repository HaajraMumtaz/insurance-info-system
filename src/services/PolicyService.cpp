#include "services/PolicyService.h"
#include "FileManager.h"

using namespace std;

double PolicyService::calculatePremium(double coverageAmount,
                                       const string& policyType,
                                       const string& vehicleType) {
    double rate = 0.05;
    if (policyType == "Comprehensive") rate = 0.07;
    if (vehicleType == "Truck")        rate += 0.02;
    if (vehicleType == "Motorcycle")   rate -= 0.01;
    return coverageAmount * rate;
}

bool PolicyService::create(const Policy& p) {
    auto list = FileManager::loadPolicies();
    list.push_back(p);
    FileManager::savePolicies(list);
    return true;
}

Policy PolicyService::get(const string& policyId) {
    for (auto& p : FileManager::loadPolicies())
        if (p.policyId == policyId) return p;
    return Policy();
}

vector<Policy> PolicyService::getByCustomer(const string& customerId) {
    vector<Policy> res;
    for (auto& p : FileManager::loadPolicies())
        if (p.customerId == customerId) res.push_back(p);
    return res;
}

bool PolicyService::exists(const string& policyId) {
    for (auto& p : FileManager::loadPolicies())
        if (p.policyId == policyId) return true;
    return false;
}