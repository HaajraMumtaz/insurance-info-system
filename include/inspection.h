#ifndef INSPECTION_H
#define INSPECTION_H

#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  Inspection — surveyor's assessment of a claim
// ─────────────────────────────────────────────
class Inspection {
public:
    string inspectionId;
    string claimId;
    string surveyorId;
    string inspectionDate;
    string reportText;
    double estimatedCost;
    string workshopId;
    string recommendation;

    Inspection() : estimatedCost(0) {}

    Inspection(const string& iid,
               const string& cid,
               const string& sid,
               const string& date,
               const string& report,
               double cost,
               const string& wid,
               const string& rec)
        : inspectionId(iid), claimId(cid), surveyorId(sid),
          inspectionDate(date), reportText(report),
          estimatedCost(cost), workshopId(wid), recommendation(rec) {}

    string toCSV() const;
    static Inspection fromCSV(const string& line);
    void display() const;
};

#endif // INSPECTION_H