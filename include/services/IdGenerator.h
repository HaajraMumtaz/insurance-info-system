#ifndef IDGENERATOR_H
#define IDGENERATOR_H

#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Centralised ID factory — one place for all
// auto-increment logic across every domain.
// ─────────────────────────────────────────────
class IdGenerator {
public:
    static string nextCustomerId();
    static string nextVehicleId();
    static string nextPolicyId();
    static string nextClaimId();
    static string nextInspectionId();
    static string nextWorkshopId();
    static string nextStaffId();
};

#endif // IDGENERATOR_H