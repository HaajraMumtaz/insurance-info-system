#include "../include/InsuranceService.h"
#include "../include/FileManager.h"
#include "../include/Utils.h"
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

// ─────────────────────────────────────────────
// ID GENERATORS (derive next number from disk)
// ─────────────────────────────────────────────
string InsuranceService::newCustomerId() {
    auto list = FileManager::loadCustomers();
    vector<string> ids;
    for (auto& c : list) ids.push_back(c.customerId);
    return Utils::makeId("C", FileManager::nextId(ids));
}
string InsuranceService::newVehicleId() {
    auto list = FileManager::loadVehicles();
    vector<string> ids;
    for (auto& v : list) ids.push_back(v.vehicleId);
    return Utils::makeId("V", FileManager::nextId(ids));
}
string InsuranceService::newPolicyId() {
    auto list = FileManager::loadPolicies();
    vector<string> ids;
    for (auto& p : list) ids.push_back(p.policyId);
    return Utils::makeId("P", FileManager::nextId(ids));
}
string InsuranceService::newClaimId() {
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
string InsuranceService::newInspectionId() {
    auto list = FileManager::loadInspections();
    vector<string> ids;
    for (auto& i : list) ids.push_back(i.inspectionId);
    return Utils::makeId("I", FileManager::nextId(ids));
}
string InsuranceService::newWorkshopId() {
    auto list = FileManager::loadWorkshops();
    vector<string> ids;
    for (auto& w : list) ids.push_back(w.workshopId);
    return Utils::makeId("W", FileManager::nextId(ids));
}
string InsuranceService::newStaffId() {
    auto list = FileManager::loadStaff();
    vector<string> ids;
    for (auto& s : list) ids.push_back(s.staffId);
    return Utils::makeId("S", FileManager::nextId(ids));
}

// ─────────────────────────────────────────────
// AUTH
// ─────────────────────────────────────────────
Staff InsuranceService::login(const string& staffId, const string& password) {
    cout<<"here";
    for (auto& s : FileManager::loadStaff()) {
        if (s.staffId == staffId && s.password == password) {
           
            return s;
        }
        //  cout << "shouldve been " << s.staffId << " " << s.password
        //          << " is " << staffId << " " << password << endl;
    }
    return Staff(); // return empty/default if no match found
}

// ─────────────────────────────────────────────
// CUSTOMER
// ─────────────────────────────────────────────
bool InsuranceService::addCustomer(const Customer& c) {
    auto list = FileManager::loadCustomers();
    list.push_back(c);
    FileManager::saveCustomers(list);
    return true;
}
vector<Vehicle> InsuranceService::getAllVehicles() {
    return FileManager::loadVehicles();
}
Customer InsuranceService::getCustomer(const string& customerId) {
    for (auto& c : FileManager::loadCustomers())
        if (c.customerId == customerId) return c;
    return Customer();
}
vector<Customer> InsuranceService::getAllCustomers() {
    return FileManager::loadCustomers();
}
bool InsuranceService::customerExists(const string& customerId) {
    for (auto& c : FileManager::loadCustomers())
        if (c.customerId == customerId) return true;
    return false;
}

// ─────────────────────────────────────────────
// VEHICLE
// ─────────────────────────────────────────────
bool InsuranceService::addVehicle(const Vehicle& v) {
    auto list = FileManager::loadVehicles();
    list.push_back(v);
    FileManager::saveVehicles(list);
    return true;
}
vector<Vehicle> InsuranceService::getVehiclesByCustomer(const string& customerId) {
    vector<Vehicle> result;
    for (auto& v : FileManager::loadVehicles())
        if (customerId.empty() || v.customerId == customerId)
            result.push_back(v);
    return result;
}
Vehicle InsuranceService::getVehicle(const string& vehicleId) {
    for (auto& v : FileManager::loadVehicles())
        if (v.vehicleId == vehicleId) return v;
    return Vehicle();
}
bool InsuranceService::vehicleExists(const string& vehicleId) {
    for (auto& v : FileManager::loadVehicles())
        if (v.vehicleId == vehicleId) return true;
    return false;
}

// ─────────────────────────────────────────────
// POLICY
// ─────────────────────────────────────────────
double InsuranceService::calculatePremium(double coverageAmount,
                                          const string& policyType,
                                          const string& vehicleType) {
    double rate = 0.05;
    if (policyType == "Comprehensive") rate = 0.07;
    if (vehicleType == "Truck")        rate += 0.02;
    if (vehicleType == "Motorcycle")   rate -= 0.01;
    return coverageAmount * rate;
}
bool InsuranceService::createPolicy(const Policy& p) {
    auto list = FileManager::loadPolicies();
    list.push_back(p);
    FileManager::savePolicies(list);
    return true;
}
Policy InsuranceService::getPolicy(const string& policyId) {
    for (auto& p : FileManager::loadPolicies())
        if (p.policyId == policyId) return p;
    return Policy();
}
vector<Policy> InsuranceService::getPoliciesByCustomer(const string& customerId) {
    vector<Policy> res;
    for (auto& p : FileManager::loadPolicies())
        if (p.customerId == customerId) res.push_back(p);
    return res;
}
bool InsuranceService::policyExists(const string& policyId) {
    for (auto& p : FileManager::loadPolicies())
        if (p.policyId == policyId) return true;
    return false;
}

// ─────────────────────────────────────────────
// CLAIM
// ─────────────────────────────────────────────
bool InsuranceService::fileClaim(const Claim& c) {
    auto list = FileManager::loadClaims();
    list.push_back(c);
    FileManager::saveClaims(list);
    return true;
}
vector<Claim> InsuranceService::getPendingClaims() {
    vector<Claim> res;
    for (auto& c : FileManager::loadClaims())
        if (c.status == "Pending") res.push_back(c);
    return res;
}
vector<Claim> InsuranceService::getClaimsByCustomer(const string& customerId) {
    vector<Claim> res;
    for (auto& c : FileManager::loadClaims())
        if (c.customerId == customerId) res.push_back(c);
    return res;
}
Claim InsuranceService::getClaim(const string& claimId) {
    for (auto& c : FileManager::loadClaims())
        if (c.claimId == claimId) return c;
    return Claim();
}

// ─────────────────────────────────────────────
// INSPECTION
// ─────────────────────────────────────────────
bool InsuranceService::submitInspection(const Inspection& ins) {
    auto list = FileManager::loadInspections();
    list.push_back(ins);
    FileManager::saveInspections(list);
    return true;
}
bool InsuranceService::inspectionExists(const string& claimId) {
    for (auto& i : FileManager::loadInspections())
        if (i.claimId == claimId) return true;
    return false;
}
Inspection InsuranceService::getInspectionByClaimId(const string& claimId) {
    for (auto& i : FileManager::loadInspections())
        if (i.claimId == claimId) return i;
    return Inspection();
}
vector<Inspection> InsuranceService::getAllInspections() {
    return FileManager::loadInspections();
}

// ─────────────────────────────────────────────
// APPROVAL
// ─────────────────────────────────────────────
bool InsuranceService::approveClaim(const string& claimId, const string& note) {
    auto list = FileManager::loadClaims();
    bool found = false;
    for (auto& c : list)
        if (c.claimId == claimId) { c.status = "Approved"; c.managerNote = note; found = true; }
    if (found) FileManager::saveClaims(list);
    return found;
}
bool InsuranceService::rejectClaim(const string& claimId, const string& note) {
    auto list = FileManager::loadClaims();
    bool found = false;
    for (auto& c : list)
        if (c.claimId == claimId) { c.status = "Rejected"; c.managerNote = note; found = true; }
    if (found) FileManager::saveClaims(list);
    return found;
}

// ─────────────────────────────────────────────
// WORKSHOP
// ─────────────────────────────────────────────
bool InsuranceService::registerWorkshop(const Workshop& w) {
    auto list = FileManager::loadWorkshops();
    list.push_back(w);
    FileManager::saveWorkshops(list);
    return true;
}
bool InsuranceService::isWorkshopRegistered(const string& workshopId) {
    for (auto& w : FileManager::loadWorkshops())
        if (w.workshopId == workshopId && w.isRegistered) return true;
    return false;
}
vector<Workshop> InsuranceService::getAllWorkshops() {
    return FileManager::loadWorkshops();
}
Workshop InsuranceService::getWorkshop(const string& workshopId) {
    for (auto& w : FileManager::loadWorkshops())
        if (w.workshopId == workshopId) return w;
    return Workshop();
}

// ─────────────────────────────────────────────
// STAFF
// ─────────────────────────────────────────────
bool InsuranceService::addStaff(const Staff& s) {
    auto list = FileManager::loadStaff();
    list.push_back(s);
    FileManager::saveStaff(list);
    return true;
}
vector<Staff> InsuranceService::getStaffByRole(const string& role) {
    vector<Staff> res;
    for (auto& s : FileManager::loadStaff())
        if (s.role == role) res.push_back(s);
    return res;
}

// ─────────────────────────────────────────────
// REPORTS
// ─────────────────────────────────────────────
vector<Customer> InsuranceService::reportNewCustomersByMonth(const string& ym) {
    vector<Customer> res;
    for (auto& c : FileManager::loadCustomers())
        if (Utils::yearMonth(c.joinDate) == ym) res.push_back(c);
    return res;
}
vector<Claim> InsuranceService::reportPendingClaims() { return getPendingClaims(); }
vector<Inspection> InsuranceService::reportAllInspections() { return FileManager::loadInspections(); }

void InsuranceService::saveAll() {
    // Since your system already saves data after every operation,
    // this function is just for completeness

    // You can optionally re-save everything again:

    FileManager::saveCustomers(FileManager::loadCustomers());
    FileManager::saveVehicles(FileManager::loadVehicles());
    FileManager::savePolicies(FileManager::loadPolicies());
    FileManager::saveClaims(FileManager::loadClaims());
    FileManager::saveInspections(FileManager::loadInspections());
    FileManager::saveWorkshops(FileManager::loadWorkshops());
    FileManager::saveStaff(FileManager::loadStaff());
}