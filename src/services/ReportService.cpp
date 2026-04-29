#include "services/ReportService.h"
#include "FileManager.h"
#include "Utils.h"

using namespace std;

vector<Customer> ReportService::newCustomersByMonth(const string& yearMonth) {
    vector<Customer> res;
    for (auto& c : FileManager::loadCustomers())
        if (Utils::yearMonth(c.joinDate) == yearMonth) res.push_back(c);
    return res;
}

vector<Claim> ReportService::pendingClaims() {
    vector<Claim> res;
    for (auto& c : FileManager::loadClaims())
        if (c.status == "Pending") res.push_back(c);
    return res;
}

vector<Inspection> ReportService::allInspections() {
    return FileManager::loadInspections();
}