#include "services/IdGenerator.h"
#include "FileManager.h"
#include "Utils.h"
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

string IdGenerator::nextCustomerId() {
    auto list = FileManager::loadCustomers();
    vector<string> ids;
    for (auto& c : list) ids.push_back(c.customerId);
    return Utils::makeId("C", FileManager::nextId(ids));
}

string IdGenerator::nextVehicleId() {
    auto list = FileManager::loadVehicles();
    vector<string> ids;
    for (auto& v : list) ids.push_back(v.vehicleId);
    return Utils::makeId("V", FileManager::nextId(ids));
}

string IdGenerator::nextPolicyId() {
    auto list = FileManager::loadPolicies();
    vector<string> ids;
    for (auto& p : list) ids.push_back(p.policyId);
    return Utils::makeId("P", FileManager::nextId(ids));
}

string IdGenerator::nextClaimId() {
    auto list = FileManager::loadClaims();
    int maxNum = 0;
    for (auto& c : list) {
        if (c.claimId.size() > 2) {
            try { maxNum = max(maxNum, stoi(c.claimId.substr(2))); } catch (...) {}
        }
    }
    ostringstream ss;
    ss << "CL" << setw(3) << setfill('0') << (maxNum + 1);
    return ss.str();
}

string IdGenerator::nextInspectionId() {
    auto list = FileManager::loadInspections();
    vector<string> ids;
    for (auto& i : list) ids.push_back(i.inspectionId);
    return Utils::makeId("I", FileManager::nextId(ids));
}

string IdGenerator::nextWorkshopId() {
    auto list = FileManager::loadWorkshops();
    vector<string> ids;
    for (auto& w : list) ids.push_back(w.workshopId);
    return Utils::makeId("W", FileManager::nextId(ids));
}

string IdGenerator::nextStaffId() {
    auto list = FileManager::loadStaff();
    vector<string> ids;
    for (auto& s : list) ids.push_back(s.staffId);
    return Utils::makeId("S", FileManager::nextId(ids));
}