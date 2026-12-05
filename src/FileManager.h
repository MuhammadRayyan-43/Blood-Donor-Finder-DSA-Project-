#pragma once
#include <string>
#include "DonorList.h"
#include "HashMap.h"
#include "Request.h"
#include "Queues.h"
#include "CityGraph.h"
#include "LocationTree.h"

// Owner: Member 4
// One record per line, fields separated by '|'. Files live in data/.
class FileManager {
    std::string dir;
public:
    FileManager(const std::string& dataDir = "data/");

    static int split(const std::string& line, char sep, std::string parts[], int max);

    void loadMap(CityGraph& map, LocationTree& tree);
    void loadDonors(DonorList& list, DonorHashMap& byId, GroupIndex& byGroup, LocationTree& tree);
    void loadHospitals(HospitalList& hospitals);
    void loadHistory(DonorHashMap& byId);
    void loadRequests(RequestManager& requests);

    void saveMap(const CityGraph& map);
    void saveDonors(const DonorList& list);
    void saveHospitals(const HospitalList& hospitals);
    void saveHistory(const DonorList& list);
    void saveRequests(const RequestManager& requests);

    // load order: map, donors, hospitals, history, requests
    void loadAll(CityGraph& map, LocationTree& tree, DonorList& list, DonorHashMap& byId,
                 GroupIndex& byGroup, HospitalList& hospitals, RequestManager& requests);
    void saveAll(const CityGraph& map, const DonorList& list,
                 const HospitalList& hospitals, const RequestManager& requests);
};
