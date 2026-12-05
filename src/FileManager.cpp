#include "FileManager.h"
#include <fstream>
#include <iostream>
using namespace std;

FileManager::FileManager(const string& dataDir) : dir(dataDir) {}

int FileManager::split(const string& line, char sep, string parts[], int max) {
    // TODO (Member 4): cut at each sep with find + substr, return number of parts
    return 0;
}

void FileManager::loadMap(CityGraph& map, LocationTree& tree) {
    // TODO (Member 4): CITY|province|city and ROAD|a|b|km lines
}

void FileManager::loadDonors(DonorList& list, DonorHashMap& byId, GroupIndex& byGroup, LocationTree& tree) {
    // TODO (Member 4)
}

void FileManager::loadHospitals(HospitalList& hospitals) {
    // TODO (Member 4)
}

void FileManager::loadHistory(DonorHashMap& byId) {
    // TODO (Member 4)
}

void FileManager::loadRequests(RequestManager& requests) {
    // TODO (Member 4)
}

void FileManager::saveMap(const CityGraph& map) {
    // TODO (Member 4)
}

void FileManager::saveDonors(const DonorList& list) {
    // TODO (Member 4)
}

void FileManager::saveHospitals(const HospitalList& hospitals) {
    // TODO (Member 4)
}

void FileManager::saveHistory(const DonorList& list) {
    // TODO (Member 4): write oldest first so loading rebuilds the same order
}

void FileManager::saveRequests(const RequestManager& requests) {
    // TODO (Member 4)
}

void FileManager::loadAll(CityGraph& map, LocationTree& tree, DonorList& list, DonorHashMap& byId,
                          GroupIndex& byGroup, HospitalList& hospitals, RequestManager& requests) {
    loadMap(map, tree);
    loadDonors(list, byId, byGroup, tree);
    loadHospitals(hospitals);
    loadHistory(byId);
    loadRequests(requests);
}

void FileManager::saveAll(const CityGraph& map, const DonorList& list,
                          const HospitalList& hospitals, const RequestManager& requests) {
    saveMap(map);
    saveDonors(list);
    saveHospitals(hospitals);
    saveHistory(list);
    saveRequests(requests);
}
