#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  Customer — represents a policyholder
// ─────────────────────────────────────────────
class Customer {
public:
    string customerId;   // e.g. "C001"
    string name;
    string phone;
    string email;
    string address;
    string joinDate;     // "YYYY-MM-DD"

    // Default constructor
    Customer() {}

    // Parameterised constructor
    Customer(const string& id,
             const string& nm,
             const string& ph,
             const string& em,
             const string& addr,
             const string& date)
        : customerId(id), name(nm), phone(ph),
          email(em), address(addr), joinDate(date) {}

    // Serialize to one CSV line
    string toCSV() const;

    // Deserialize from one CSV line
    static Customer fromCSV(const string& line);

    // Pretty-print
    void display() const;
};

#endif // CUSTOMER_H