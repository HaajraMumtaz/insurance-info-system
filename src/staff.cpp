#include "../include/Staff.h"
#include <sstream>
#include <iostream>

using namespace std;

// Format: staffId,name,phone,email,role,password,joinDate
string Staff::toCSV() const {
    return staffId  + "," + name     + "," + phone + "," +
           email    + "," + role     + "," + password + "," + joinDate;
}

Staff Staff::fromCSV(const string& line) {
    stringstream ss(line);
    Staff s;

    getline(ss, s.staffId,   ',');
    getline(ss, s.name,      ',');
    getline(ss, s.phone,     ',');
    getline(ss, s.email,     ',');
    getline(ss, s.role,      ',');
    getline(ss, s.password,  ',');
    getline(ss, s.joinDate,  ',');

    return s;
}

void Staff::display() const {
    cout << "  Staff ID    : " << staffId  << "\n"
         << "  Name        : " << name     << "\n"
         << "  Role        : " << role     << "\n"
         << "  Phone       : " << phone    << "\n"
         << "  Email       : " << email    << "\n"
         << "  Join Date   : " << joinDate << "\n";
}