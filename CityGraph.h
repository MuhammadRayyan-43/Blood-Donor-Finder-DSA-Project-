#pragma once
#include <string>
#include "Config.h"
#include "Date.h"
#include "HashMap.h"

// Owner: Member 3
// Weighted graph: cities are vertices, roads (km) are edges. Adjacency list.
struct Edge {
    int to;              // index of the neighbouring city
    int km;              // road length
    Edge* next;          // next road from the same city
};

class CityGraph {
    std::string cityNames[MAX_CITIES];
    std::string cityProvince[MAX_CITIES];
    Edge* adj[MAX_CITIES];
    int cityCount;
public:
    CityGraph();
    ~CityGraph();
    CityGraph(const CityGraph&) = delete;
    CityGraph& operator=(const CityGraph&) = delete;

    int addCity(const std::string& name, const std::string& province);  // returns index
    int cityIndex(const std::string& name) const;                       // -1 if not found
    void addRoad(const std::string& a, const std::string& b, int km);  // both directions
    void shortestDistances(const std::string& from, int dist[]) const; // Dijkstra
    int citiesByDistance(const std::string& from, int order[], int dist[]) const;
    int nearestDonors(const GroupIndex& index, const std::string& patientGroup,
                      const std::string& fromCity, Date onDate,
                      DonorNode* results[], int resultKm[], int max) const;
    void displayMap() const;

    // used by FileManager to save map.txt
    int getCityCount() const;
    std::string getCityName(int i) const;
    std::string getProvince(int i) const;
    const Edge* getRoads(int i) const;
};
