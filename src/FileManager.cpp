#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
using namespace std;

// removes a trailing '\r' (Windows line endings)
static void trimLine(string& line) {
    if(!line.empty() && line[line.size()-1]=='\r')
        line.erase(line.size()-1);
}

// writes history oldest first (stack bottom is the oldest donation)
static void writeHistory(ofstream& out, const string& donorId, HistoryNode* node) {
    if(node==nullptr)
        return;

    writeHistory(out,donorId,node->next);

    out<<donorId<<"|"
       <<node->data.date.day<<"|"
       <<node->data.date.month<<"|"
       <<node->data.date.year<<"|"
       <<node->data.hospitalId<<"|"
       <<node->data.units<<endl;
}

FileManager::FileManager(const string& dataDir) : dir(dataDir) {}

int FileManager::split(const string& line, char sep, string parts[], int max) {
    int count=0;
    size_t start=0;

    while(count<max-1) {
        size_t pos=line.find(sep,start);

        if(pos==string::npos)
            break;

        parts[count++]=line.substr(start,pos-start);
        start=pos+1;
    }

    if(count<max)
        parts[count++]=line.substr(start);

    return count;
}

// ---------- LOAD ----------

void FileManager::loadMap(CityGraph& map, LocationTree& tree) {
    ifstream in((dir+"map.txt").c_str());
    if(!in)
        return;

    string line;
    string parts[4];

    while(getline(in,line)) {
        trimLine(line);
        if(line.empty())
            continue;

        int n=split(line,'|',parts,4);

        if(parts[0]=="CITY" && n>=3) {
            map.addCity(parts[2],parts[1]);
            tree.addCity(parts[1],parts[2]);
        }
        else if(parts[0]=="ROAD" && n>=4) {
            map.addRoad(parts[1],parts[2],atoi(parts[3].c_str()));
        }
    }

    in.close();
}

void FileManager::loadDonors(DonorList& list, DonorHashMap& byId, GroupIndex& byGroup, LocationTree& tree) {
    ifstream in((dir+"donors.txt").c_str());
    if(!in)
        return;

    string line;
    string parts[13];

    while(getline(in,line)) {
        trimLine(line);
        if(line.empty())
            continue;

        int n=split(line,'|',parts,13);
        if(n<13)
            continue;

        Donor d;
        d.id=parts[0];
        d.password=parts[1];
        d.name=parts[2];
        d.cnic=parts[3];
        d.phone=parts[4];
        d.bloodGroup=parts[5];
        d.city=parts[6];
        d.area=parts[7];
        d.age=atoi(parts[8].c_str());
        d.lastDonation=Date(atoi(parts[9].c_str()),atoi(parts[10].c_str()),atoi(parts[11].c_str()));
        d.available=(atoi(parts[12].c_str())==1);

        DonorNode* node=list.insertAtEnd(d);
        byId.insert(d.id,node);
        byGroup.add(node);
        tree.addDonor(d.city,d.area);
    }

    in.close();
}

void FileManager::loadHospitals(HospitalList& hospitals) {
    ifstream in((dir+"hospitals.txt").c_str());
    if(!in)
        return;

    string line;
    string parts[5];

    while(getline(in,line)) {
        trimLine(line);
        if(line.empty())
            continue;

        int n=split(line,'|',parts,5);
        if(n<5)
            continue;

        Hospital h;
        h.id=parts[0];
        h.password=parts[1];
        h.name=parts[2];
        h.city=parts[3];
        h.approved=(atoi(parts[4].c_str())==1);

        hospitals.insert(h);
    }

    in.close();
}

void FileManager::loadHistory(DonorHashMap& byId) {
    ifstream in((dir+"history.txt").c_str());
    if(!in)
        return;

    string line;
    string parts[6];

    while(getline(in,line)) {
        trimLine(line);
        if(line.empty())
            continue;

        int n=split(line,'|',parts,6);
        if(n<6)
            continue;

        DonorNode* node=byId.search(parts[0]);
        if(node==nullptr)
            continue;

        Donation d;
        d.date=Date(atoi(parts[1].c_str()),atoi(parts[2].c_str()),atoi(parts[3].c_str()));
        d.hospitalId=parts[4];
        d.units=atoi(parts[5].c_str());

        node->data.history.push(d);   // oldest first, so newest ends on top
    }

    in.close();
}

void FileManager::loadRequests(RequestManager& requests) {
    ifstream in((dir+"requests.txt").c_str());
    if(!in)
        return;

    string line;
    string parts[8];

    while(getline(in,line)) {
        trimLine(line);
        if(line.empty())
            continue;
        if(split(line,'|',parts,8)<8)
            continue;

        Request r;
        r.requestId=atoi(parts[0].c_str());
        r.hospitalId=parts[1];
        r.bloodGroup=parts[2];
        r.city=parts[3];
        r.unitsNeeded=atoi(parts[4].c_str());
        r.unitsReceived=atoi(parts[5].c_str());
        r.emergency=(parts[6]=="1");
        r.status=parts[7];

        requests.restore(r);
    }

    in.close();
}

// ---------- SAVE ----------

void FileManager::saveMap(const CityGraph& map) {
    ofstream out((dir+"map.txt").c_str());
    if(!out) {
        cout<<"Could not save map file"<<endl;
        return;
    }

    int count=map.getCityCount();

    for(int i=0;i<count;i++)
        out<<"CITY|"<<map.getProvince(i)<<"|"<<map.getCityName(i)<<endl;

    // roads are stored in both directions, so write each one only once
    for(int i=0;i<count;i++) {
        for(const Edge* e=map.getRoads(i);e!=nullptr;e=e->next) {
            if(i<e->to)
                out<<"ROAD|"<<map.getCityName(i)<<"|"<<map.getCityName(e->to)<<"|"<<e->km<<endl;
        }
    }

    out.close();
}

void FileManager::saveDonors(const DonorList& list) {
    ofstream out((dir+"donors.txt").c_str());
    if(!out) {
        cout<<"Could not save donors file"<<endl;
        return;
    }

    for(DonorNode* p=list.getHead();p!=nullptr;p=p->next) {
        const Donor& d=p->data;

        out<<d.id<<"|"<<d.password<<"|"<<d.name<<"|"<<d.cnic<<"|"<<d.phone<<"|"
           <<d.bloodGroup<<"|"<<d.city<<"|"<<d.area<<"|"<<d.age<<"|"
           <<d.lastDonation.day<<"|"<<d.lastDonation.month<<"|"<<d.lastDonation.year<<"|"
           <<(d.available?1:0)<<endl;
    }

    out.close();
}

void FileManager::saveHospitals(const HospitalList& hospitals) {
    ofstream out((dir+"hospitals.txt").c_str());
    if(!out) {
        cout<<"Could not save hospitals file"<<endl;
        return;
    }

    for(HospitalNode* p=hospitals.getHead();p!=nullptr;p=p->next) {
        const Hospital& h=p->data;

        out<<h.id<<"|"<<h.password<<"|"<<h.name<<"|"<<h.city<<"|"
           <<(h.approved?1:0)<<endl;
    }

    out.close();
}

void FileManager::saveHistory(const DonorList& list) {
    ofstream out((dir+"history.txt").c_str());
    if(!out) {
        cout<<"Could not save history file"<<endl;
        return;
    }

    for(DonorNode* p=list.getHead();p!=nullptr;p=p->next)
        writeHistory(out,p->data.id,p->data.history.getTop());

    out.close();
}

void FileManager::saveRequests(const RequestManager& requests) {
    ofstream out((dir+"requests.txt").c_str());
    if(!out) {
        cout<<"Could not save requests file"<<endl;
        return;
    }

    int n=requests.pendingCount();
    Request* pending=new Request[n];
    n=requests.getPending(pending,n);

    for(int i=0;i<n;i++) {
        out<<pending[i].requestId<<"|"
           <<pending[i].hospitalId<<"|"
           <<pending[i].bloodGroup<<"|"
           <<pending[i].city<<"|"
           <<pending[i].unitsNeeded<<"|"
           <<pending[i].unitsReceived<<"|"
           <<(pending[i].emergency ? 1 : 0)<<"|"
           <<pending[i].status<<endl;
    }

    delete[] pending;
    out.close();
}

// ---------- ALL ----------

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