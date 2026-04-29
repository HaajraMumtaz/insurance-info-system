#ifndef CUSTOMERSERVICE_H
#define CUSTOMERSERVICE_H

#include "Customer.h"
#include <vector>
#include <string>
using namespace std;

class CustomerService {
public:
    bool       add(const Customer& c);
    Customer   get(const string& customerId);
    vector<Customer> getAll();
    bool       exists(const string& customerId);
};
#endif