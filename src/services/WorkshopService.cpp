#include "services/WorkshopService.h"
#include "FileManager.h"

using namespace std;

bool WorkshopService::registerWorkshop(const Workshop& w) {
    auto list = FileManager::loadWorkshops();
    list.push_back(w);
    FileManager::saveWorkshops(list);
    return true;
}

bool WorkshopService::isRegistered(const string& workshopId) {
    for (auto& w : FileManager::loadWorkshops())
        if (w.workshopId == workshopId && w.isRegistered) return true;
    return false;
}

Workshop WorkshopService::get(const string& workshopId) {
    for (auto& w : FileManager::loadWorkshops())
        if (w.workshopId == workshopId) return w;
    return Workshop();
}

vector<Workshop> WorkshopService::getAll() {
    return FileManager::loadWorkshops();
}