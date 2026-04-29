#ifndef INSURANCESERVICE_H
#define INSURANCESERVICE_H

#include <vector>
#include <string>
using namespace std;

// Domain models
#include "Customer.h"
#include "Vehicle.h"
#include "Policy.h"
#include "Claim.h"
#include "Inspection.h"
#include "Workshop.h"
#include "Staff.h"

// Domain services
#include "services/CustomerService.h"
#include "services/VehicleService.h"
#include "services/PolicyService.h"
#include "services/ClaimService.h"
#include "services/InspectionService.h"
#include "services/WorkshopService.h"
#include "services/StaffService.h"
#include "services/ReportService.h"
#include "services/IdGenerator.h"

// ─────────────────────────────────────────────
// FACADE — thin pass-through to domain services.
// No logic lives here; it only delegates.
// Keeps existing menu/UI code unchanged.
// ─────────────────────────────────────────────
class InsuranceService {
public:

    // ── ID GENERATION ────────────────────────
    string newCustomerId()   { return IdGenerator::nextCustomerId();   }
    string newVehicleId()    { return IdGenerator::nextVehicleId();    }
    string newPolicyId()     { return IdGenerator::nextPolicyId();     }
    string newClaimId()      { return IdGenerator::nextClaimId();      }
    string newInspectionId() { return IdGenerator::nextInspectionId(); }
    string newWorkshopId()   { return IdGenerator::nextWorkshopId();   }
    string newStaffId()      { return IdGenerator::nextStaffId();      }

    // ── AUTH ─────────────────────────────────
    Staff login(const string& staffId, const string& password)
        { return staffSvc.login(staffId, password); }

    // ── CUSTOMER ─────────────────────────────
    bool             addCustomer(const Customer& c)          { return customerSvc.add(c); }
    Customer         getCustomer(const string& id)           { return customerSvc.get(id); }
    vector<Customer> getAllCustomers()                        { return customerSvc.getAll(); }
    bool             customerExists(const string& id)        { return customerSvc.exists(id); }

    // ── VEHICLE ──────────────────────────────
    bool            addVehicle(const Vehicle& v)                         { return vehicleSvc.add(v); }
    Vehicle         getVehicle(const string& id)                         { return vehicleSvc.get(id); }
    vector<Vehicle> getAllVehicles()                                      { return vehicleSvc.getAll(); }
    vector<Vehicle> getVehiclesByCustomer(const string& customerId)      { return vehicleSvc.getByCustomer(customerId); }
    bool            vehicleExists(const string& id)                      { return vehicleSvc.exists(id); }

    // ── POLICY ───────────────────────────────
    double          calculatePremium(double amt, const string& type, const string& vtype)
                        { return policySvc.calculatePremium(amt, type, vtype); }
    bool            createPolicy(const Policy& p)                        { return policySvc.create(p); }
    Policy          getPolicy(const string& id)                          { return policySvc.get(id); }
    vector<Policy>  getPoliciesByCustomer(const string& customerId)      { return policySvc.getByCustomer(customerId); }
    bool            policyExists(const string& id)                       { return policySvc.exists(id); }

    // ── CLAIM ────────────────────────────────
    bool          fileClaim(const Claim& c)                          { return claimSvc.file(c); }
    Claim         getClaim(const string& id)                         { return claimSvc.get(id); }
    vector<Claim> getClaimsByCustomer(const string& customerId)      { return claimSvc.getByCustomer(customerId); }
    vector<Claim> getPendingClaims()                                 { return claimSvc.getPending(); }
    bool          approveClaim(const string& id, const string& note) { return claimSvc.approve(id, note); }
    bool          rejectClaim(const string& id, const string& note)  { return claimSvc.reject(id, note); }

    // ── INSPECTION ───────────────────────────
    bool               submitInspection(const Inspection& ins)       { return inspectionSvc.submit(ins); }
    bool               inspectionExists(const string& claimId)       { return inspectionSvc.existsForClaim(claimId); }
    Inspection         getInspectionByClaimId(const string& claimId) { return inspectionSvc.getByClaim(claimId); }
    vector<Inspection> getAllInspections()                            { return inspectionSvc.getAll(); }

    // ── WORKSHOP ─────────────────────────────
    bool             registerWorkshop(const Workshop& w)       { return workshopSvc.registerWorkshop(w); }
    bool             isWorkshopRegistered(const string& id)    { return workshopSvc.isRegistered(id); }
    Workshop         getWorkshop(const string& id)             { return workshopSvc.get(id); }
    vector<Workshop> getAllWorkshops()                          { return workshopSvc.getAll(); }

    // ── STAFF ────────────────────────────────
    bool          addStaff(const Staff& s)             { return staffSvc.add(s); }
    vector<Staff> getStaffByRole(const string& role)   { return staffSvc.getByRole(role); }

    // ── REPORTS ──────────────────────────────
    vector<Customer>   reportNewCustomersByMonth(const string& ym) { return reportSvc.newCustomersByMonth(ym); }
    vector<Claim>      reportPendingClaims()                       { return reportSvc.pendingClaims(); }
    vector<Inspection> reportAllInspections()                      { return reportSvc.allInspections(); }

    // ── PERSIST ──────────────────────────────
    void saveAll();

private:
    CustomerService   customerSvc;
    VehicleService    vehicleSvc;
    PolicyService     policySvc;
    ClaimService      claimSvc;
    InspectionService inspectionSvc;
    WorkshopService   workshopSvc;
    StaffService      staffSvc;
    ReportService     reportSvc;
};

#endif // INSURANCESERVICE_H