#ifndef POLICY_H
#define POLICY_H

#include <string>

// ─────────────────────────────────────────────
//  Policy — an insurance contract
// ─────────────────────────────────────────────
class Policy {
public:
    std::string policyId;
    std::string customerId;
    std::string vehicleId;
    std::string startDate;
    std::string endDate;
    double      premiumAmount;    // yearly premium (PKR)
    double      coverageAmount;   // max payout
    std::string policyType;       // "Comprehensive" / "Third-Party"
    std::string status;           // "Active" / "Expired" / "Cancelled"

    Policy() : premiumAmount(0), coverageAmount(0) {}

    Policy(const std::string& pid,
           const std::string& cid,
           const std::string& vid,
           const std::string& start,
           const std::string& end,
           double premium,
           double coverage,
           const std::string& type,
           const std::string& stat = "Active")
        : policyId(pid), customerId(cid), vehicleId(vid),
          startDate(start), endDate(end), premiumAmount(premium),
          coverageAmount(coverage), policyType(type), status(stat) {}

    std::string toCSV() const;
    static Policy fromCSV(const std::string& line);
    void display() const;
};

#endif // POLICY_H