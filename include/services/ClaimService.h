#ifndef CLAIMSERVICE_H
#define CLAIMSERVICE_H

#include "claim.h"
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Owns all claim-domain operations, including
// approval/rejection (they mutate claim state).
// ─────────────────────────────────────────────
class ClaimService {
public:
    bool          file(const Claim& c);
    Claim         get(const string& claimId);
    vector<Claim> getByCustomer(const string& customerId);
    vector<Claim> getPending();

    // Approval lives here — it is a claim state change
    bool          approve(const string& claimId, const string& note);
    bool          reject(const string& claimId, const string& note);
};

#endif // CLAIMSERVICE_H