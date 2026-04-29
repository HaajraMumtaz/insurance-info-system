#ifndef POLICYSERVICE_H
#define POLICYSERVICE_H

#include "Policy.h"
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Owns all policy-domain operations,
// including premium calculation logic.
// ─────────────────────────────────────────────
class PolicyService {
public:
    double          calculatePremium(double coverageAmount,
                                     const string& policyType,
                                     const string& vehicleType);

    bool            create(const Policy& p);
    Policy          get(const string& policyId);
    vector<Policy>  getByCustomer(const string& customerId);
    bool            exists(const string& policyId);
};

#endif // POLICYSERVICE_H