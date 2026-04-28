#include "../include/Customer.h"
#include <sstream>
#include <iostream>
using namespace std;

// Convert Customer to a CSV line
// Format: customerId,name,phone,email,address,joinDate
string Customer::toCSV() const {
    return customerId + "," + name + "," + phone + ","
         + email + "," + address + "," + joinDate;
}

// Build a Customer object from a CSV line
Customer Customer::fromCSV(const string& line) {
    stringstream ss(line);
    string token;
    Customer c;

    getline(ss, c.customerId, ',');
    getline(ss, c.name,       ',');
    getline(ss, c.phone,      ',');
    getline(ss, c.email,      ',');
    getline(ss, c.address,    ',');
    getline(ss, c.joinDate,   ',');

    return c;
}

// customer record
void Customer::display() const {
    cout << "  Customer ID : " << customerId << "\n"
         << "  Name        : " << name       << "\n"
         << "  Phone       : " << phone      << "\n"
         << "  Email       : " << email      << "\n"
         << "  Address     : " << address    << "\n"
         << "  Join Date   : " << joinDate   << "\n";
}