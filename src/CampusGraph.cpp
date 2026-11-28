#include "../include/CampusGraph.h"
#include <cctype>
#include <fstream>
#include <queue>
// Purpose: load, validate, and query the campus building graph.
// Author: Smart Campus project team.
namespace {
string trim(const string &text) {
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

string lowerCase(string text) {
    for (char &c : text) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return text;
}
}

// add a building if it doesn't already exist
void CampusGraph::addBuilding(string name) {
    name = trim(name);
    if (name.empty()) {
        cout << "Missing building name." << endl;
        return;
    }
    if (name.find('|') != string::npos) {
        cout << "Invalid building name: field separator is not allowed."
             << endl;
        return;
    }

    if (findBuilding(name) != -1) {
        cout << "Duplicate building: " << name << endl;
        return;
    }

    buildings.push_back(name);
    connections.push_back(vector<int>());
}

// finding a building without worrying about caps
int CampusGraph::findBuilding(string name) {
    name = lowerCase(trim(name));

    for (size_t i = 0; i < buildings.size(); i++) {
        if (lowerCase(buildings[i]) == name) {
            return i;
        }
    }

    return -1;
}

// return the original accepted spelling of a building name
string CampusGraph::getBuildingName(string name) {
    int index = findBuilding(name);
    return index == -1 ? "" : buildings[index];
}

// connecting two campus buildings
void CampusGraph::addConnection(string building1, string building2) {
    int a = findBuilding(building1);
    int b = findBuilding(building2);

    if (a == -1 || b == -1 || a == b) {
        cout << "Invalid connection." << endl;
        return;
    }

    for (int neighbor : connections[a]) {
        if (neighbor == b) {
            cout << "Connection already exists." << endl;
            return;
        }
    }

    connections[a].push_back(b);
    connections[b].push_back(a);
}

 // display buildings and their connections
void CampusGraph::showGraph() {
    if (buildings.empty()) {
        cout << "No buildings available." << endl;
        return;
    }

    for (size_t i = 0; i < buildings.size(); i++) {
        cout << buildings[i] << ": ";

        if (connections[i].empty()) {
            cout << "(no connections)";
        } else {
            for (int j : connections[i]) {
                cout << buildings[j] << " ";
            }
        }

        cout << endl;
    }
}

// display building and connection statistics
void CampusGraph::showStats() {
    int totalConnections = 0;

    cout << "Total buildings: " << buildings.size() << endl;

    for (size_t i = 0; i < buildings.size(); i++) {
        size_t degree = connections[i].size();

        cout << buildings[i] << " - Degree: " << degree << endl;

        totalConnections += degree;
    }

    cout << "Total connections: " << totalConnections / 2 << endl;
}

// finding reachable buildings using BFS
void CampusGraph::bfs(string start) {
    int s = findBuilding(start);

    if (s == -1) {
        cout << "Building not found: " << start << endl;
        return;
    }

    vector<bool> visited(buildings.size(), false);
    vector<int> distance(buildings.size(), 0);
    queue<int> q;

    visited[s] = true;
    q.push(s);

    int count = 0;

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        cout << buildings[current]
             << " (distance " << distance[current] << ")" << endl;

        count++;

        for (int next : connections[current]) {
            if (!visited[next]) {
                visited[next] = true;
                distance[next] = distance[current] + 1;
                q.push(next);
            }
        }
    }

    cout << "Reachable: " << count
         << " of " << buildings.size() << " buildings" << endl;
}

// find and display one shortest path, preserving neighbor insertion order
void CampusGraph::shortestPath(string start, string destination) {
    int source = findBuilding(start);
    int target = findBuilding(destination);
    bool valid = true;

    if (source == -1) {
        cout << "Starting building not found: " << trim(start) << endl;
        valid = false;
    }
    if (target == -1) {
        cout << "Destination building not found: "
             << trim(destination) << endl;
        valid = false;
    }
    if (!valid) {
        return;
    }

    vector<bool> visited(buildings.size(), false);
    vector<int> previous(buildings.size(), -1);
    queue<int> pending;
    visited[source] = true;
    pending.push(source);

    while (!pending.empty() && !visited[target]) {
        int current = pending.front();
        pending.pop();

        for (int neighbor : connections[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                previous[neighbor] = current;
                pending.push(neighbor);
            }
        }
    }

    if (!visited[target]) {
        cout << "No path exists between " << buildings[source]
             << " and " << buildings[target] << "." << endl;
        return;
    }

    vector<int> path;
    for (int current = target; current != -1; current = previous[current]) {
        path.push_back(current);
    }

    cout << "Shortest path:" << endl;
    for (auto current = path.rbegin(); current != path.rend(); ++current) {
        cout << buildings[*current] << endl;
    }
    cout << "Connections: " << path.size() - 1 << endl;
}

// display degree leaders, isolated buildings, and connected components
void CampusGraph::showConnectivityReport() {
    if (buildings.empty()) {
        cout << "No buildings available." << endl;
        cout << "Total buildings: 0" << endl;
        cout << "Total connections: 0" << endl;
        cout << "Highest degree: None" << endl;
        cout << "Isolated buildings: None" << endl;
        cout << "Connected components: 0" << endl;
        return;
    }

    size_t totalConnections = 0;
    size_t highestDegree = 0;
    for (const auto &neighbors : connections) {
        totalConnections += neighbors.size();
        if (neighbors.size() > highestDegree) {
            highestDegree = neighbors.size();
        }
    }

    vector<bool> visited(buildings.size(), false);
    size_t componentCount = 0;
    for (size_t i = 0; i < buildings.size(); ++i) {
        if (visited[i]) {
            continue;
        }

        componentCount++;
        queue<int> pending;
        visited[i] = true;
        pending.push(static_cast<int>(i));
        while (!pending.empty()) {
            int current = pending.front();
            pending.pop();
            for (int neighbor : connections[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    pending.push(neighbor);
                }
            }
        }
    }

    cout << "Total buildings: " << buildings.size() << endl;
    cout << "Total connections: " << totalConnections / 2 << endl;
    cout << "Highest degree (" << highestDegree << "):";
    for (size_t i = 0; i < buildings.size(); ++i) {
        if (connections[i].size() == highestDegree) {
            cout << " " << buildings[i];
        }
    }
    cout << endl;

    cout << "Isolated buildings:";
    bool hasIsolated = false;
    for (size_t i = 0; i < buildings.size(); ++i) {
        if (connections[i].empty()) {
            cout << (hasIsolated ? ", " : " ") << buildings[i];
            hasIsolated = true;
        }
    }
    if (!hasIsolated) {
        cout << " None";
    }
    cout << endl;
    cout << "Connected components: " << componentCount << endl;
}

// displaying all campus buildings
void CampusGraph::showBuildings() {
    if (buildings.empty()) {
        cout << "No buildings available." << endl;
        return;
    }

    cout << "Campus Buildings:" << endl;

    for (size_t i = 0; i < buildings.size(); i++) {
        cout << i + 1 << ". " << buildings[i] << endl;
    }

    cout << "Total buildings: " << buildings.size() << endl;
}

// load buildings from a text file
void CampusGraph::loadBuildings(string filename) {
    ifstream file(filename);
    string name;
    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;

    if (!file.is_open()) {
        cout << "Cannot open file: " << filename << endl;
        cout << filename << ": 0 accepted, 0 rejected." << endl;
        return;
    }

    while (getline(file, name)) {
        lineNumber++;
        name = trim(name);

        if (name.empty() || name[0] == '#') {
            continue;
        }

        if (name.find('|') != string::npos) {
            cout << filename << " line " << lineNumber
                 << ": Invalid building name; field separator is not allowed."
                 << endl;
            rejected++;
            continue;
        }

        if (findBuilding(name) != -1) {
            cout << filename << " line " << lineNumber
                 << ": Duplicate building " << name << endl;
            rejected++;
            continue;
        }

        addBuilding(name);
        accepted++;
    }

    file.close();
    cout << filename << ": " << accepted
         << " accepted, " << rejected << " rejected." << endl;
}
// loading connections from a text file
void CampusGraph::loadConnections(string filename) {
    ifstream file(filename);
    string line;
    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;

    if (!file.is_open()) {
        cout << "Cannot open file: " << filename << endl;
        cout << filename << ": 0 accepted, 0 rejected." << endl;
        return;
    }

    while (getline(file, line)) {
        lineNumber++;
        line = trim(line);

        if (line.empty() || line[0] == '#') {
            continue;
        }

        size_t pos = line.find('|');

        if (pos == string::npos || line.find('|', pos + 1) != string::npos) {
            cout << filename << " line " << lineNumber
                 << ": Invalid connection format." << endl;
            rejected++;
            continue;
        }

        string building1 = trim(line.substr(0, pos));
        string building2 = trim(line.substr(pos + 1));

        if (building1.empty() || building2.empty()) {
            cout << filename << " line " << lineNumber
                 << ": Missing building name." << endl;
            rejected++;
            continue;
        }

        int a = findBuilding(building1);
        int b = findBuilding(building2);
        if (a == -1 || b == -1) {
            cout << filename << " line " << lineNumber
                 << ": Unknown building." << endl;
            rejected++;
            continue;
        }
        if (a == b) {
            cout << filename << " line " << lineNumber
                 << ": Self-connection." << endl;
            rejected++;
            continue;
        }

        bool duplicate = false;
        for (int neighbor : connections[a]) {
            if (neighbor == b) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            cout << filename << " line " << lineNumber
                 << ": Duplicate connection." << endl;
            rejected++;
            continue;
        }

        addConnection(building1, building2);
        accepted++;
    }

    file.close();
    cout << filename << ": " << accepted
         << " accepted, " << rejected << " rejected." << endl;
}




