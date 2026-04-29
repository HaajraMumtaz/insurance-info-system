#ifndef STAFFSERVICE_H
#define STAFFSERVICE_H

#include "Staff.h"
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Owns all staff-domain operations,
// including authentication.
// ─────────────────────────────────────────────
class StaffService {
public:
    // Auth belongs here — it operates on Staff records
    Staff         login(const string& staffId, const string& password);

    bool          add(const Staff& s);
    vector<Staff> getByRole(const string& role);
};

#endif // STAFFSERVICE_H