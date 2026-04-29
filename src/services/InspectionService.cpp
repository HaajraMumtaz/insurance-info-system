#include "services/InspectionService.h"
#include "FileManager.h"

using namespace std;

bool InspectionService::submit(const Inspection& ins) {
    auto list = FileManager::loadInspections();
    list.push_back(ins);
    FileManager::saveInspections(list);
    return true;
}

bool InspectionService::existsForClaim(const string& claimId) {
    for (auto& i : FileManager::loadInspections())
        if (i.claimId == claimId) return true;
    return false;
}

Inspection InspectionService::getByClaim(const string& claimId) {
    for (auto& i : FileManager::loadInspections())
        if (i.claimId == claimId) return i;
    return Inspection();
}

vector<Inspection> InspectionService::getAll() {
    return FileManager::loadInspections();
}