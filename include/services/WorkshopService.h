#ifndef WORKSHOPSERVICE_H
#define WORKSHOPSERVICE_H

#include "Workshop.h"
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────
// Owns all workshop-domain operations.
// ─────────────────────────────────────────────
class WorkshopService {
public:
    bool              registerWorkshop(const Workshop& w);
    bool              isRegistered(const string& workshopId);
    Workshop          get(const string& workshopId);
    vector<Workshop>  getAll();
};

#endif // WORKSHOPSERVICE_H