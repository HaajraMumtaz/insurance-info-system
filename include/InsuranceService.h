#ifndef INSURANCESERVICE_H
#define INSURANCESERVICE_H

#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Domain includes
// ─────────────────────────────────────────────
#include "Customer.h"
#include "Vehicle.h"
#include "Policy.h"
#include "Claim.h"
#include "Inspection.h"
#include "Workshop.h"
#include "Staff.h"

// ─────────────────────────────────────────────
// BUSINESS LAYER
// ─────────────────────────────────────────────
class InsuranceService {
public:

    // ── AUTH ─────────────────────────
    Staff login(const string& staffId, const string& password);

    // ── CUSTOMER ─────────────────────
    bool addCustomer(const Customer& c);
    Customer getCustomer(const string& customerId);
    vector<Customer> getAllCustomers();
    bool customerExists(const string& customerId);

    // ── VEHICLE ──────────────────────
    bool addVehicle(const Vehicle& v);
    vector<Vehicle> getVehiclesByCustomer(const string& customerId);
    Vehicle getVehicle(const string& vehicleId);
    bool vehicleExists(const string& vehicleId);

    // ── POLICY ───────────────────────
    double calculatePremium(double coverageAmount,
                            const string& policyType,
                            const string& vehicleType);

    bool createPolicy(const Policy& p);
    Policy getPolicy(const string& policyId);
    vector<Policy> getPoliciesByCustomer(const string& customerId);
    bool policyExists(const string& policyId);
    vector<Vehicle> getAllVehicles();
    // ── CLAIM ────────────────────────
    bool fileClaim(const Claim& c);
    vector<Claim> getPendingClaims();
    vector<Claim> getClaimsByCustomer(const string& customerId);
    Claim getClaim(const string& claimId);

    // ── INSPECTION ───────────────────
    bool submitInspection(const Inspection& ins);
    bool inspectionExists(const string& claimId);
    Inspection getInspectionByClaimId(const string& claimId);
    vector<Inspection> getAllInspections();

    // ── APPROVAL ─────────────────────
    bool approveClaim(const string& claimId, const string& note);
    bool rejectClaim(const string& claimId, const string& note);

    // ── WORKSHOP ─────────────────────
    bool registerWorkshop(const Workshop& w);
    bool isWorkshopRegistered(const string& workshopId);
    vector<Workshop> getAllWorkshops();
    Workshop getWorkshop(const string& workshopId);

    // ── STAFF ────────────────────────
    bool addStaff(const Staff& s);
    vector<Staff> getStaffByRole(const string& role);

    // ── REPORTS ──────────────────────
    vector<Customer> reportNewCustomersByMonth(const string& yearMonth);
    vector<Claim> reportPendingClaims();
    vector<Inspection> reportAllInspections();
    void saveAll();
private:
    string newCustomerId();
    string newVehicleId();
    string newPolicyId();
    string newClaimId();
    string newInspectionId();
    string newWorkshopId();
    string newStaffId();
};

#endif // INSURANCESERVICE_H