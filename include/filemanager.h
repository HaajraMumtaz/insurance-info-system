#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>

// ─────────────────────────────
// Domain includes
// ─────────────────────────────
#include "Customer.h"
#include "Vehicle.h"
#include "Policy.h"
#include "Claim.h"
#include "Inspection.h"
#include "Workshop.h"
#include "Staff.h"

// ─────────────────────────────
// File paths (safe inline constants)
// ─────────────────────────────
static const std::string FILE_CUSTOMERS   = "data/customers.txt";
static const std::string FILE_VEHICLES    = "data/vehicles.txt";
static const std::string FILE_POLICIES    = "data/policies.txt";
static const std::string FILE_CLAIMS      = "data/claims.txt";
static const std::string FILE_INSPECTIONS = "data/inspections.txt";
static const std::string FILE_WORKSHOPS   = "data/workshops.txt";
static const std::string FILE_STAFF       = "data/staff.txt";

// ─────────────────────────────
// File Manager (DATA LAYER)
// ─────────────────────────────
class FileManager {
public:

    static std::vector<Customer>   loadCustomers();
    static void                    saveCustomers(const std::vector<Customer>& list);

    static std::vector<Vehicle>    loadVehicles();
    static void                    saveVehicles(const std::vector<Vehicle>& list);

    static std::vector<Policy>     loadPolicies();
    static void                    savePolicies(const std::vector<Policy>& list);

    static std::vector<Claim>      loadClaims();
    static void                    saveClaims(const std::vector<Claim>& list);

    static std::vector<Inspection> loadInspections();
    static void                    saveInspections(const std::vector<Inspection>& list);

    static std::vector<Workshop>   loadWorkshops();
    static void                    saveWorkshops(const std::vector<Workshop>& list);

    static std::vector<Staff>      loadStaff();
    static void                    saveStaff(const std::vector<Staff>& list);

    static int  nextId(const std::vector<std::string>& ids);
    static void initDataFiles();
};

#endif // FILEMANAGER_H