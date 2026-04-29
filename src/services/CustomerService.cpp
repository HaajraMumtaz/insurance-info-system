#include "services/CustomerService.h"
#include "FileManager.h"

using namespace std;

bool CustomerService::add(const Customer& c) {
    auto list = FileManager::loadCustomers();
    list.push_back(c);
    FileManager::saveCustomers(list);
    return true;
}

Customer CustomerService::get(const string& customerId) {
    for (auto& c : FileManager::loadCustomers())
        if (c.customerId == customerId) return c;
    return Customer();
}

vector<Customer> CustomerService::getAll() {
    return FileManager::loadCustomers();
}

bool CustomerService::exists(const string& customerId) {
    for (auto& c : FileManager::loadCustomers())
        if (c.customerId == customerId) return true;
    return false;
}