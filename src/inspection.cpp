#include "../include/Inspection.h"
#include <sstream>
#include <iostream>
#include <iomanip>

using namespace std;

// Format: inspectionId,claimId,surveyorId,inspectionDate,reportText,estimatedCost,workshopId,recommendation
string Inspection::toCSV() const {
    ostringstream ss;
    ss << inspectionId    << "," << claimId        << "," << surveyorId << ","
       << inspectionDate  << "," << reportText     << ","
       << fixed << setprecision(2)
       << estimatedCost   << "," << workshopId     << "," << recommendation;
    return ss.str();
}

Inspection Inspection::fromCSV(const string& line) {
    stringstream ss(line);
    string token;
    Inspection ins;

    getline(ss, ins.inspectionId,   ',');
    getline(ss, ins.claimId,        ',');
    getline(ss, ins.surveyorId,     ',');
    getline(ss, ins.inspectionDate, ',');
    getline(ss, ins.reportText,     ',');

    getline(ss, token, ',');
    ins.estimatedCost = stod(token);

    getline(ss, ins.workshopId,     ',');
    getline(ss, ins.recommendation, ',');

    return ins;
}

void Inspection::display() const {
    cout << "  Inspection ID : " << inspectionId   << "\n"
         << "  Claim ID      : " << claimId        << "\n"
         << "  Surveyor ID   : " << surveyorId     << "\n"
         << "  Date          : " << inspectionDate << "\n"
         << "  Report        : " << reportText     << "\n"
         << "  Est. Cost     : PKR " << estimatedCost << "\n"
         << "  Workshop ID   : " << workshopId     << "\n"
         << "  Recommendation: " << recommendation << "\n";
}