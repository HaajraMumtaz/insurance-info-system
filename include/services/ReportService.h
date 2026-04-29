#ifndef REPORTSERVICE_H
#define REPORTSERVICE_H

#include "Customer.h"
#include "Claim.h"
#include "Inspection.h"
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Owns all reporting queries.
// Reads data but never mutates it.
// ─────────────────────────────────────────────
class ReportService {
public:
    vector<Customer>   newCustomersByMonth(const string& yearMonth);
    vector<Claim>      pendingClaims();
    vector<Inspection> allInspections();
};

#endif // REPORTSERVICE_H