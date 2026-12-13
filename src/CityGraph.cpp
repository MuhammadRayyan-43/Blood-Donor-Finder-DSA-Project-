#include "CityGraph.h"
#include "Compatibility.h"
#include <iostream>
#include <climits>
using namespace std;


CityGraph::CityGraph() : cityCount(0) {
    for (int i = 0; i < MAX_CITIES; i++) adj[i] = nullptr;
}

CityGraph::~CityGraph() {
    // delete every Edge node in every adjacency list
    for (int i = 0; i < cityCount; i++) {
        Edge* cur = adj[i];
        while (cur != nullptr) {
            Edge* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        adj[i] = nullptr;
    }
}

int CityGraph::addCity(const string& name, const string& province) {
    if (name.empty()) return -1;

    int existing = cityIndex(name);
    if (existing != -1) return existing;      // no duplicates

    if (cityCount >= MAX_CITIES) {
        cout << "Map is full, cannot add " << name << endl;
        return -1;
    }

    cityNames[cityCount] = name;
    cityProvince[cityCount] = province;
    adj[cityCount] = nullptr;
    return cityCount++;
}

int CityGraph::cityIndex(const string& name) const {
    for (int i = 0; i < cityCount; i++)
        if (cityNames[i] == name) return i;
    return -1;
}

void CityGraph::addRoad(const string& a, const string& b, int km) {
    int u = cityIndex(a);
    int v = cityIndex(b);
    if (u == -1 || v == -1) {
        cout << "Road not added: unknown city" << endl;
        return;
    }
    if (u == v || km <= 0) return;

    // if the road already exists, just update its length (both directions)
    bool found = false;
    for (Edge* e = adj[u]; e != nullptr; e = e->next)
        if (e->to == v) { e->km = km; found = true; }
    for (Edge* e = adj[v]; e != nullptr; e = e->next)
        if (e->to == u) { e->km = km; found = true; }
    if (found) return;

    // insert at the head of each list
    adj[u] = new Edge{ v, km, adj[u] };
    adj[v] = new Edge{ u, km, adj[v] };
}

void CityGraph::shortestDistances(const string& from, int dist[]) const {
    // Dijkstra with plain arrays, O(V^2). INT_MAX = unreachable.
    for (int i = 0; i < MAX_CITIES; i++) dist[i] = INT_MAX;

    int src = cityIndex(from);
    if (src == -1) return;

    bool done[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) done[i] = false;
    dist[src] = 0;

    for (int step = 0; step < cityCount; step++) {
        // pick the closest city not yet finalised
        int u = -1;
        for (int i = 0; i < cityCount; i++)
            if (!done[i] && dist[i] != INT_MAX && (u == -1 || dist[i] < dist[u]))
                u = i;
        if (u == -1) break;                   // rest are unreachable
        done[u] = true;

        // relax its roads
        for (const Edge* e = adj[u]; e != nullptr; e = e->next) {
            int v = e->to;
            if (!done[v] && dist[u] + e->km < dist[v])
                dist[v] = dist[u] + e->km;
        }
    }
}

int CityGraph::citiesByDistance(const string& from, int order[], int dist[]) const {
    // Fills order[] with reachable city indexes, nearest first.
    // dist[k] is the distance (km) to city order[k]. Returns how many.
    int all[MAX_CITIES];
    shortestDistances(from, all);

    int n = 0;
    for (int i = 0; i < cityCount; i++) {
        if (all[i] == INT_MAX) continue;      // skip unreachable cities

        // insertion sort while adding
        int k = n;
        while (k > 0 && dist[k - 1] > all[i]) {
            order[k] = order[k - 1];
            dist[k] = dist[k - 1];
            k--;
        }
        order[k] = i;
        dist[k] = all[i];
        n++;
    }
    return n;
}

int CityGraph::nearestDonors(const GroupIndex& index, const string& patientGroup,
                             const string& fromCity, Date onDate,
                             DonorNode* results[], int resultKm[], int max) const {
    if (max <= 0 || cityIndex(fromCity) == -1) return 0;

    int order[MAX_CITIES];
    int dist[MAX_CITIES];
    int n = citiesByDistance(fromCity, order, dist);

    int found = 0;
    for (int k = 0; k < n && found < max; k++) {
        // donors in this city, written straight into the free part of results[]
        int got = searchCompatible(index, patientGroup, cityNames[order[k]], onDate,
                                   results + found, max - found);
        for (int j = 0; j < got; j++)
            resultKm[found + j] = dist[k];
        found += got;
    }
    return found;
}

void CityGraph::displayMap() const {
    if (cityCount == 0) {
        cout << "No cities on the map." << endl;
        return;
    }
    cout << "\n========== CITY MAP ==========\n";
    for (int i = 0; i < cityCount; i++) {
        cout << cityNames[i] << " (" << cityProvince[i] << ")";
        if (adj[i] == nullptr) {
            cout << "  -> no roads\n";
            continue;
        }
        cout << "\n";
        for (const Edge* e = adj[i]; e != nullptr; e = e->next)
            cout << "    -> " << cityNames[e->to] << " : " << e->km << " km\n";
    }
    cout << "==============================\n";
}

int CityGraph::getCityCount() const { return cityCount; }
string CityGraph::getCityName(int i) const { return cityNames[i]; }
string CityGraph::getProvince(int i) const { return cityProvince[i]; }
const Edge* CityGraph::getRoads(int i) const { return adj[i]; }