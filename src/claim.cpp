#include "../include/Claim.h"
#include <sstream>
#include <iostream>
#include <iomanip>

using namespace std;

// Format: claimId,policyId,customerId,description,filedDate,claimAmount,status,managerNote
string Claim::toCSV() const {
    ostringstream ss;
    ss << claimId      << "," << policyId     << "," << customerId   << ","
       << description  << "," << filedDate    << ","
       << fixed << setprecision(2)
       << claimAmount  << "," << status       << "," << managerNote;
    return ss.str();
}

Claim Claim::fromCSV(const string& line) {
    stringstream ss(line);
    string token;
    Claim c;

    getline(ss, c.claimId,      ',');
    getline(ss, c.policyId,     ',');
    getline(ss, c.customerId,   ',');
    getline(ss, c.description,  ',');
    getline(ss, c.filedDate,    ',');

    getline(ss, token, ',');
    c.claimAmount = stod(token);

    getline(ss, c.status,       ',');
    getline(ss, c.managerNote,  ',');

    return c;
}

void Claim::display() const {
    cout << "  Claim ID    : " << claimId     << "\n"
         << "  Policy ID   : " << policyId    << "\n"
         << "  Customer ID : " << customerId  << "\n"
         << "  Description : " << description << "\n"
         << "  Filed Date  : " << filedDate   << "\n"
         << "  Amount      : PKR " << claimAmount << "\n"
         << "  Status      : " << status      << "\n";
    if (!managerNote.empty())
        cout << "  Manager Note: " << managerNote << "\n";
}