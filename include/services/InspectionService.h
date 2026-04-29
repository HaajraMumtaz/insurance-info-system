#ifndef INSPECTIONSERVICE_H
#define INSPECTIONSERVICE_H

#include "Inspection.h"
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Owns all inspection-domain operations.
// ─────────────────────────────────────────────
class InspectionService {
public:
    bool                 submit(const Inspection& ins);
    bool                 existsForClaim(const string& claimId);
    Inspection           getByClaim(const string& claimId);
    vector<Inspection>   getAll();
};

#endif // INSPECTIONSERVICE_H