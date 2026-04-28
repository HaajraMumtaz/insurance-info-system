#ifndef WORKSHOP_H
#define WORKSHOP_H

#include <string>
using namespace std;

// ─────────────────────────────────────────────
//  Workshop — vehicle repair centre
//  Only REGISTERED workshops can be assigned to claims
// ─────────────────────────────────────────────
class Workshop {
public:
    string workshopId;
    string name;
    string address;
    string phone;
    bool isRegistered;

    Workshop() : isRegistered(false) {}

    Workshop(const string& wid,
             const string& nm,
             const string& addr,
             const string& ph,
             bool reg = true)
        : workshopId(wid), name(nm), address(addr),
          phone(ph), isRegistered(reg) {}

    string toCSV() const;
    static Workshop fromCSV(const string& line);
    void display() const;
};

#endif // WORKSHOP_H