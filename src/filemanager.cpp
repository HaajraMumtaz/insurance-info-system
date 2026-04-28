#include "../include/FileManager.h"
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// ─────────────────────────────
// create file if it doesn't exist
// ─────────────────────────────
static void touchFile(const string& path) {
    ifstream f(path);
    if (!f.is_open()) {
        ofstream create(path);
        create.close();
    }
}

// ─────────────────────────────
// init files
// ─────────────────────────────
void FileManager::initDataFiles() {

    touchFile(FILE_CUSTOMERS);
    touchFile(FILE_VEHICLES);
    touchFile(FILE_POLICIES);
    touchFile(FILE_CLAIMS);
    touchFile(FILE_INSPECTIONS);
    touchFile(FILE_WORKSHOPS);
    touchFile(FILE_STAFF);
}

// ─────────────────────────────
// CUSTOMERS
// ─────────────────────────────
vector<Customer> FileManager::loadCustomers() {
    vector<Customer> list;
    ifstream file(FILE_CUSTOMERS);
    string line;

    while (getline(file, line)) {
        if (!line.empty())
            list.push_back(Customer::fromCSV(line));
    }
    return list;
}

void FileManager::saveCustomers(const vector<Customer>& list) {
    ofstream file(FILE_CUSTOMERS, ios::trunc);

    for (const auto& c : list)
        file << c.toCSV() << "\n";
}

// ─────────────────────────────
// VEHICLES
// ─────────────────────────────
vector<Vehicle> FileManager::loadVehicles() {
    vector<Vehicle> list;
    ifstream file(FILE_VEHICLES);
    string line;

    while (getline(file, line)) {
        if (!line.empty())
            list.push_back(Vehicle::fromCSV(line));
    }
    return list;
}

void FileManager::saveVehicles(const vector<Vehicle>& list) {
    ofstream file(FILE_VEHICLES, ios::trunc);

    for (const auto& v : list)
        file << v.toCSV() << "\n";
}

// ─────────────────────────────
// POLICIES
// ─────────────────────────────
vector<Policy> FileManager::loadPolicies() {
    vector<Policy> list;
    ifstream file(FILE_POLICIES);
    string line;

    while (getline(file, line)) {
        if (!line.empty())
            list.push_back(Policy::fromCSV(line));
    }
    return list;
}

void FileManager::savePolicies(const vector<Policy>& list) {
    ofstream file(FILE_POLICIES, ios::trunc);

    for (const auto& p : list)
        file << p.toCSV() << "\n";
}

// ─────────────────────────────
// CLAIMS
// ─────────────────────────────
vector<Claim> FileManager::loadClaims() {
    vector<Claim> list;
    ifstream file(FILE_CLAIMS);
    string line;

    while (getline(file, line)) {
        if (!line.empty())
            list.push_back(Claim::fromCSV(line));
    }
    return list;
}

void FileManager::saveClaims(const vector<Claim>& list) {
    ofstream file(FILE_CLAIMS, ios::trunc);

    for (const auto& c : list)
        file << c.toCSV() << "\n";
}

// ─────────────────────────────
// INSPECTIONS
// ─────────────────────────────
vector<Inspection> FileManager::loadInspections() {
    vector<Inspection> list;
    ifstream file(FILE_INSPECTIONS);
    string line;

    while (getline(file, line)) {
        if (!line.empty())
            list.push_back(Inspection::fromCSV(line));
    }
    return list;
}

void FileManager::saveInspections(const vector<Inspection>& list) {
    ofstream file(FILE_INSPECTIONS, ios::trunc);

    for (const auto& i : list)
        file << i.toCSV() << "\n";
}

// ─────────────────────────────
// WORKSHOPS
// ─────────────────────────────
vector<Workshop> FileManager::loadWorkshops() {
    vector<Workshop> list;
    ifstream file(FILE_WORKSHOPS);
    string line;

    while (getline(file, line)) {
        if (!line.empty())
            list.push_back(Workshop::fromCSV(line));
    }
    return list;
}

void FileManager::saveWorkshops(const vector<Workshop>& list) {
    ofstream file(FILE_WORKSHOPS, ios::trunc);

    for (const auto& w : list)
        file << w.toCSV() << "\n";
}

// ─────────────────────────────
// STAFF
// ─────────────────────────────
vector<Staff> FileManager::loadStaff() {
    vector<Staff> list;
    ifstream file(FILE_STAFF);
    string line;

    while (getline(file, line)) {
        if (!line.empty())
            list.push_back(Staff::fromCSV(line));
    }
    return list;
}

void FileManager::saveStaff(const vector<Staff>& list) {
    ofstream file(FILE_STAFF, ios::trunc);

    for (const auto& s : list)
        file << s.toCSV() << "\n";
}

// ─────────────────────────────
// NEXT ID
// ─────────────────────────────
int FileManager::nextId(const vector<string>& ids) {
    int maxNum = 0;

    for (const auto& id : ids) {
        if (id.size() > 1) {
            try {
                int num = stoi(id.substr(1));
                maxNum = max(maxNum, num);
            } catch (...) {}
        }
    }

    return maxNum + 1;
}