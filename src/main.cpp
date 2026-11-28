#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include "../include/CampusGraph.h"
#include "../include/DepartmentTree.h"
#include "../include/HashTable.h"

// Purpose: initialize campus data and coordinate the interactive menu.
// Author: Smart Campus project team.
using namespace std;

namespace {
bool isBlank(const string &text) {
    return text.find_first_not_of(" \t\r\n") == string::npos;
}

bool promptLine(const string &prompt, string &value) {
    cout << prompt;
    return static_cast<bool>(getline(cin, value));
}

string normalizedID(string id) {
    size_t first = id.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = id.find_last_not_of(" \t\r\n");
    id = id.substr(first, last - first + 1);
    for (char &c : id) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    return id;
}

void showMenu() {
    cout << "\n===== SMART CAMPUS MENU =====" << endl;
    cout << "1. View all facilities" << endl;
    cout << "2. Search facility by ID" << endl;
    cout << "3. Search facility by name" << endl;
    cout << "4. Search facility by category" << endl;
    cout << "5. View campus graph" << endl;
    cout << "6. Display graph counts and degrees" << endl;
    cout << "7. Find reachable buildings (BFS)" << endl;
    cout << "8. Find shortest path (BFS)" << endl;
    cout << "9. Add department" << endl;
    cout << "10. Search department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Run preorder traversal" << endl;
    cout << "13. Run postorder traversal" << endl;
    cout << "14. Run level-order traversal" << endl;
    cout << "15. Display department statistics" << endl;
    cout << "16. Facility category report" << endl;
    cout << "17. Graph connectivity report" << endl;
    cout << "0. Exit" << endl;
}
}

int main(int argc, char* argv[]) {
    cout << "Welcome to Smart Campus Navigation and Facility Analytics System"
         << endl;

    string dataFolder = "data/";
    if (argc > 1) {
        dataFolder = argv[1];
        if (!dataFolder.empty() && dataFolder.back() != '/') {
            dataFolder += "/";
        }
    }

    CampusGraph campus;
    campus.loadBuildings(dataFolder + "buildings.txt");
    campus.loadConnections(dataFolder + "connections.txt");

    HashTable facilities;
    facilities.loadFacilities(dataFolder + "facilities.txt", campus);
    facilities.showFacilities();

    DepartmentTree departments;
    departments.loadDepartments(dataFolder + "departments.txt");

    while (true) {
        showMenu();
        string input;
        if (!getline(cin, input)) {
            break;
        }

        stringstream parser(input);
        int choice = -1;
        char extra;
        if (!(parser >> choice) || (parser >> extra)) {
            cout << "Invalid choice. Enter a menu number from 0 to 17."
                 << endl;
            continue;
        }
        if (choice == 0) {
            cout << "Goodbye!" << endl;
            break;
        }

        string value;
        string secondValue;
        Facility result;
        switch (choice) {
        case 1:
            facilities.showFacilities();
            break;
        case 2:
            if (!promptLine("Enter facility ID: ", value)) {
                return 0;
            }
            if (!facilities.validID(value)) {
                cout << "Invalid ID. Use F followed by 3 digits." << endl;
            } else if (facilities.search(value, result)) {
                cout << "Facility found:" << endl;
                cout << result.id << " | " << result.name << " | "
                     << result.building << " | " << result.category << endl;
            } else {
                cout << "Facility not found: " << normalizedID(value) << endl;
            }
            break;
        case 3:
            if (!promptLine("Enter facility name: ", value)) {
                return 0;
            }
            facilities.searchByName(value);
            break;
        case 4:
            if (!promptLine("Enter facility category: ", value)) {
                return 0;
            }
            facilities.searchByCategory(value);
            break;
        case 5:
            campus.showGraph();
            break;
        case 6:
            campus.showStats();
            break;
        case 7:
            if (!promptLine("Enter starting building: ", value)) {
                return 0;
            }
            if (isBlank(value)) {
                cout << "Building name cannot be blank." << endl;
            } else {
                campus.bfs(value);
            }
            break;
        case 8:
            if (!promptLine("Enter starting building: ", value) ||
                !promptLine("Enter destination building: ", secondValue)) {
                return 0;
            }
            if (isBlank(value) || isBlank(secondValue)) {
                cout << "Building names cannot be blank." << endl;
            } else {
                campus.shortestPath(value, secondValue);
            }
            break;
        case 9:
            if (!promptLine("Enter department name: ", value)) {
                return 0;
            }
            if (departments.isEmpty()) {
                departments.addDepartment(value, "NONE");
            } else if (!promptLine("Enter parent department: ", secondValue)) {
                return 0;
            } else {
                departments.addDepartment(value, secondValue);
            }
            break;
        case 10:
            if (!promptLine("Enter department name: ", value)) {
                return 0;
            }
            if (isBlank(value)) {
                cout << "Department name cannot be blank." << endl;
            } else {
                departments.searchDepartment(value);
            }
            break;
        case 11:
            departments.showHierarchy();
            break;
        case 12:
            departments.preorder();
            break;
        case 13:
            departments.postorder();
            break;
        case 14:
            departments.levelOrder();
            break;
        case 15:
            departments.showStats();
            break;
        case 16:
            facilities.showCategoryReport();
            break;
        case 17:
            campus.showConnectivityReport();
            break;
        default:
            cout << "Invalid choice. Enter a menu number from 0 to 17."
                 << endl;
        }
    }

    return 0;
}
