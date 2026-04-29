#include "InsuranceService.h"
#include "FileManager.h"

using namespace std;

// ─────────────────────────────────────────────
// saveAll — re-persists every store.
// All other methods are inlined in the header
// since they are pure one-line delegations.
// ─────────────────────────────────────────────
void InsuranceService::saveAll() {
    FileManager::saveCustomers(FileManager::loadCustomers());
    FileManager::saveVehicles(FileManager::loadVehicles());
    FileManager::savePolicies(FileManager::loadPolicies());
    FileManager::saveClaims(FileManager::loadClaims());
    FileManager::saveInspections(FileManager::loadInspections());
    FileManager::saveWorkshops(FileManager::loadWorkshops());
    FileManager::saveStaff(FileManager::loadStaff());
}