#include "services/ClaimService.h"
#include "FileManager.h"

using namespace std;

bool ClaimService::file(const Claim& c) {
    auto list = FileManager::loadClaims();
    list.push_back(c);
    FileManager::saveClaims(list);
    return true;
}

Claim ClaimService::get(const string& claimId) {
    for (auto& c : FileManager::loadClaims())
        if (c.claimId == claimId) return c;
    return Claim();
}

vector<Claim> ClaimService::getByCustomer(const string& customerId) {
    vector<Claim> res;
    for (auto& c : FileManager::loadClaims())
        if (c.customerId == customerId) res.push_back(c);
    return res;
}

vector<Claim> ClaimService::getPending() {
    vector<Claim> res;
    for (auto& c : FileManager::loadClaims())
        if (c.status == "Pending") res.push_back(c);
    return res;
}

bool ClaimService::approve(const string& claimId, const string& note) {
    auto list = FileManager::loadClaims();
    bool found = false;
    for (auto& c : list)
        if (c.claimId == claimId) { c.status = "Approved"; c.managerNote = note; found = true; }
    if (found) FileManager::saveClaims(list);
    return found;
}

bool ClaimService::reject(const string& claimId, const string& note) {
    auto list = FileManager::loadClaims();
    bool found = false;
    for (auto& c : list)
        if (c.claimId == claimId) { c.status = "Rejected"; c.managerNote = note; found = true; }
    if (found) FileManager::saveClaims(list);
    return found;
}