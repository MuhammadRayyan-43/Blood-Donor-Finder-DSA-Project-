#include "CityGraph.h"
#include "Compatibility.h"
#include <iostream>
#include <climits>
using namespace std;
// hello world
CityGraph::CityGraph() : cityCount(0) {
    for (int i = 0; i < MAX_CITIES; i++) adj[i] = nullptr;
}

CityGraph::~CityGraph() {
    // TODO (Member 3): delete every Edge node
}

int CityGraph::addCity(const string& name, const string& province) {
    // TODO (Member 3)
    return -1;
}

int CityGraph::cityIndex(const string& name) const {
    // TODO (Member 3)
    return -1;
}

void CityGraph::addRoad(const string& a, const string& b, int km) {
    // TODO (Member 3)
}

void CityGraph::shortestDistances(const string& from, int dist[]) const {
    // TODO (Member 3): Dijkstra with arrays (INT_MAX = unreachable)
}

int CityGraph::citiesByDistance(const string& from, int order[], int dist[]) const {
    // TODO (Member 3)
    return 0;
}

int CityGraph::nearestDonors(const GroupIndex& index, const string& patientGroup,
                             const string& fromCity, Date onDate,
                             DonorNode* results[], int resultKm[], int max) const {
    // TODO (Member 3): citiesByDistance, then searchCompatible city by city
    return 0;
}

void CityGraph::displayMap() const {
    // TODO (Member 3)
}

int CityGraph::getCityCount() const { return cityCount; }
string CityGraph::getCityName(int i) const { return cityNames[i]; }
string CityGraph::getProvince(int i) const { return cityProvince[i]; }
const Edge* CityGraph::getRoads(int i) const { return adj[i]; }
