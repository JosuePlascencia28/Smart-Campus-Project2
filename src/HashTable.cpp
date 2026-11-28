#include "../include/HashTable.h"
#include <iostream>
#include <cctype>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

// Purpose: load and search campus facilities using a custom ID hash table.
// Author: Smart Campus project team.
namespace {
string trim(string text) {
    size_t first = 0;
    while (first < text.size() &&
           isspace(static_cast<unsigned char>(text[first]))) {
        ++first;
    }
    size_t last = text.size();
    while (last > first &&
           isspace(static_cast<unsigned char>(text[last - 1]))) {
        --last;
    }
    return text.substr(first, last - first);
}

string normalizeFacilityID(string id) {
    id = trim(id);
    for (char &c : id) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    return id;
}

string lowerCase(string text) {
    for (char &c : text) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return text;
}

bool sameText(string left, string right) {
    return lowerCase(trim(left)) == lowerCase(trim(right));
}
}

// calculate a bucket number for a facility ID
int HashTable::hashFunction(string id) {
    int hash = 0;

    for (char c : id) {
        hash = (hash * 31 + c) % SIZE;
    }

    return hash;
}

// add a facility to the hash table
bool HashTable::insert(Facility facility) {
    facility.id = normalizeFacilityID(facility.id);
    facility.name = trim(facility.name);
    facility.building = trim(facility.building);
    facility.category = trim(facility.category);
    string id = facility.id;
    
    if (!validID(id)) {
        cout << "Invalid facility ID: " << id << endl;
        return false;
    }
    
    int index = hashFunction(id);


    for (Facility f : table[index]) {
        if (f.id == id) {
            return false;
        }
    }

    if (!table[index].empty()) {
        collisions++;
    }

    table[index].push_back(facility);
    facilities.push_back(facility);
    entries++;

    return true;
}

bool HashTable::search(string id, Facility &result) {
    id = normalizeFacilityID(id);

    int index = hashFunction(id);

    for (Facility f : table[index]) {
        if (f.id == id) {
            result = f;
            return true;
        }
    }

    return false;
}

void HashTable::showStats() {
    cout << "Hash table capacity: " << SIZE << endl;
    cout << "Total entries: " << entries << endl;
    cout << "Total collisions: " << collisions << endl;
}

// Check if a facility ID is valid
bool HashTable::validID(string id) {
    id = normalizeFacilityID(id);
    if (id.length() != 4) {
        return false;
    }

    if (id[0] != 'F') {
        return false;
    }

    for (int i = 1; i < 4; i++) {
        if (!isdigit(static_cast<unsigned char>(id[i]))) {
            return false;
        }
    }

    return true;
}

// load facilities from a text file
void HashTable::loadFacilities(string filename, CampusGraph &campus) {
    ifstream file(filename);
    string line;
    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;

    if (!file.is_open()) {
        cout << "Cannot open file: " << filename << endl;
        cout << filename << ": 0 accepted, 0 rejected." << endl;
        showStats();
        return;
    }

    while (getline(file, line)) {
        lineNumber++;
        line = trim(line);

        if (line.empty() || line[0] == '#') {
            continue;
        }

        if (count(line.begin(), line.end(), '|') != 3) {
            cout << filename << " line " << lineNumber
                 << ": Invalid field count." << endl;
            rejected++;
            continue;
        }

        stringstream ss(line);
        Facility f;
        getline(ss, f.id, '|');
        getline(ss, f.name, '|');
        getline(ss, f.building, '|');
        f.category = line.substr(line.rfind('|') + 1);

        f.id = trim(f.id);
        f.name = trim(f.name);
        f.building = trim(f.building);
        f.category = trim(f.category);

        if (f.id.empty() || f.name.empty() ||
            f.building.empty() || f.category.empty()) {
            cout << filename << " line " << lineNumber
                 << ": Missing information." << endl;
            rejected++;
            continue;
        }

        int buildingIndex = campus.findBuilding(f.building);

        if (buildingIndex == -1) {
            cout << filename << " line " << lineNumber
                 << ": Unknown building " << f.building << endl;
            rejected++;
            continue;
        }
        f.building = campus.getBuildingName(f.building);

        if (insert(f)) {
            accepted++;
        } else {
            cout << filename << " line " << lineNumber
                 << ": Invalid or duplicate facility ID." << endl;
            rejected++;
        }
    }

    cout << filename << ": " << accepted
         << " accepted, " << rejected << " rejected." << endl;

    showStats();
}

 // display all accepted facilities
void HashTable::showFacilities() {
    if (facilities.empty()) {
        cout << "No facilities available." << endl;
        return;
    }

    cout << "Campus Facilities:" << endl;

    for (Facility f : facilities) {
        cout << f.id << " | "
             << f.name << " | "
             << f.building << " | "
             << f.category << endl;
    }

    cout << "Total facilities: "
         << facilities.size() << endl;
}

// display all facilities whose complete names match
void HashTable::searchByName(string name) {
    name = trim(name);
    if (name.empty()) {
        cout << "Facility name cannot be blank." << endl;
        return;
    }

    size_t matches = 0;
    for (const Facility &facility : facilities) {
        if (sameText(facility.name, name)) {
            cout << facility.id << " | " << facility.name << " | "
             << facility.building << " | " << facility.category << endl;
            matches++;
        }
    }
    cout << "Matches: " << matches << endl;
    if (matches == 0) {
        cout << "No facilities found with that name." << endl;
    }
}

// display all facilities whose complete categories match
void HashTable::searchByCategory(string category) {
    category = trim(category);
    if (category.empty()) {
        cout << "Category cannot be blank." << endl;
        return;
    }

    size_t matches = 0;
    for (const Facility &facility : facilities) {
        if (sameText(facility.category, category)) {
            cout << facility.id << " | " << facility.name << " | "
             << facility.building << " | " << facility.category << endl;
            matches++;
        }
    }
    cout << "Matches: " << matches << endl;
    if (matches == 0) {
        cout << "No facilities found in that category." << endl;
    }
}

// report category totals and percentages, preserving first spelling
void HashTable::showCategoryReport() {
    if (facilities.empty()) {
        cout << "No facilities available." << endl;
        cout << "Total facilities: 0" << endl;
        return;
    }

    vector<string> categories;
    vector<size_t> counts;
    for (const Facility &facility : facilities) {
        size_t index = 0;
        while (index < categories.size() &&
           !sameText(categories[index], facility.category)) {
            index++;
        }
        if (index == categories.size()) {
            categories.push_back(facility.category);
            counts.push_back(0);
        }
        counts[index]++;
    }

    cout << fixed << setprecision(1);
    for (size_t i = 0; i < categories.size(); ++i) {
        double percentage = 100.0 * counts[i] / facilities.size();
        cout << categories[i] << ": " << counts[i]
         << " (" << percentage << "%)" << endl;
    }
    cout << "Total facilities: " << facilities.size() << endl;
    cout.unsetf(ios::floatfield);
    cout.precision(6);
}

