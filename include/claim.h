#ifndef CLAIM_H
#define CLAIM_H

#include <string>

// ─────────────────────────────────────────────
//  Claim — filed when vehicle is damaged
//  Status lifecycle: Pending → UnderReview → Approved / Rejected
// ─────────────────────────────────────────────
class Claim {
public:
    std::string claimId;
    std::string policyId;
    std::string customerId;
    std::string description;     // brief damage description
    std::string filedDate;
    double      claimAmount;     // amount customer is claiming
    std::string status;          // "Pending" / "UnderReview" / "Approved" / "Rejected"
    std::string managerNote;     // reason for approval/rejection

    Claim() : claimAmount(0) {}

    Claim(const std::string& cid,
          const std::string& pid,
          const std::string& custId,
          const std::string& desc,
          const std::string& date,
          double amount)
        : claimId(cid), policyId(pid), customerId(custId),
          description(desc), filedDate(date),
          claimAmount(amount), status("Pending"), managerNote("") {}

    std::string toCSV() const;
    static Claim fromCSV(const std::string& line);
    void display() const;
};

#endif 