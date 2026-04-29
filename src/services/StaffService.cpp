#include "services/StaffService.h"
#include "FileManager.h"
#include <iostream>

using namespace std;

Staff StaffService::login(const string& staffId, const string& password) {
    for (auto& s : FileManager::loadStaff())
        if (s.staffId == staffId && s.password == password)
            return s;
    return Staff(); // empty = login failed
}

bool StaffService::add(const Staff& s) {
    auto list = FileManager::loadStaff();
    list.push_back(s);
    FileManager::saveStaff(list);
    return true;
}

vector<Staff> StaffService::getByRole(const string& role) {
    vector<Staff> res;
    for (auto& s : FileManager::loadStaff())
        if (s.role == role) res.push_back(s);
    return res;
}