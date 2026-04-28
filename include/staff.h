#ifndef STAFF_H
#define STAFF_H

#include <string>
#include <iostream>
using namespace std;

// ─────────────────────────────────────────────
//  Person — base class
// ─────────────────────────────────────────────
class Person {
public:
    string name;
    string phone;
    string email;

    Person() {}

    Person(const string& nm,
           const string& ph,
           const string& em)
        : name(nm), phone(ph), email(em) {}

    virtual ~Person() {}

    virtual void display() const {
        cout << "  Name  : " << name  << "\n"
             << "  Phone : " << phone << "\n"
             << "  Email : " << email << "\n";
    }
};

// ─────────────────────────────────────────────
//  Staff
// ─────────────────────────────────────────────
class Staff : public Person {
public:
    string staffId;
    string role;
    string password;
    string joinDate;

    Staff() {}

    Staff(const string& id,
          const string& nm,
          const string& ph,
          const string& em,
          const string& rl,
          const string& pwd,
          const string& date)
        : Person(nm, ph, em),
          staffId(id), role(rl), password(pwd), joinDate(date) {}

    string toCSV() const;
    static Staff fromCSV(const string& line);
    void display() const override;

    virtual ~Staff() {}
};

// ─────────────────────────────────────────────
// Roles
// ─────────────────────────────────────────────
class Salesman : public Staff {
public:
    Salesman() { role = "Salesman"; }

    Salesman(const string& id,
             const string& nm,
             const string& ph,
             const string& em,
             const string& pwd,
             const string& date)
        : Staff(id, nm, ph, em, "Salesman", pwd, date) {}
};

class Surveyor : public Staff {
public:
    Surveyor() { role = "Surveyor"; }

    Surveyor(const string& id,
             const string& nm,
             const string& ph,
             const string& em,
             const string& pwd,
             const string& date)
        : Staff(id, nm, ph, em, "Surveyor", pwd, date) {}
};

class Manager : public Staff {
public:
    Manager() { role = "Manager"; }

    Manager(const string& id,
            const string& nm,
            const string& ph,
            const string& em,
            const string& pwd,
            const string& date)
        : Staff(id, nm, ph, em, "Manager", pwd, date) {}
};

#endif // STAFF_H