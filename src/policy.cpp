#include "../include/Policy.h"
#include <sstream>
#include <iostream>
#include <iomanip>

using namespace std;

// Format: policyId,customerId,vehicleId,startDate,endDate,premium,coverage,type,status
string Policy::toCSV() const {
    ostringstream ss;
    ss << policyId   << "," << customerId  << "," << vehicleId << ","
       << startDate  << "," << endDate     << ","
       << fixed << setprecision(2)
       << premiumAmount << "," << coverageAmount << ","
       << policyType << "," << status;
    return ss.str();
}

Policy Policy::fromCSV(const string& line) {
    stringstream ss(line);
    string token;
    Policy p;

    getline(ss, p.policyId,   ',');
    getline(ss, p.customerId, ',');
    getline(ss, p.vehicleId,  ',');
    getline(ss, p.startDate,  ',');
    getline(ss, p.endDate,    ',');

    getline(ss, token, ',');
    p.premiumAmount = stod(token);

    getline(ss, token, ',');
    p.coverageAmount = stod(token);

    getline(ss, p.policyType, ',');
    getline(ss, p.status,     ',');

    return p;
}

void Policy::display() const {
    cout << "  Policy ID   : " << policyId      << "\n"
         << "  Customer ID : " << customerId    << "\n"
         << "  Vehicle ID  : " << vehicleId     << "\n"
         << "  Type        : " << policyType    << "\n"
         << "  Start Date  : " << startDate     << "\n"
         << "  End Date    : " << endDate       << "\n"
         << "  Premium     : PKR " << premiumAmount   << "\n"
         << "  Coverage    : PKR " << coverageAmount  << "\n"
         << "  Status      : " << status        << "\n";
}