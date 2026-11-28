
#include "../include/DepartmentTree.h"
#include <cctype>
#include <fstream>
#include <queue>

// Purpose: load, maintain, and report on the department hierarchy.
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

bool namesEqual(const string &a, const string &b) {
    return lowerCase(a) == lowerCase(b);
}

void releaseNode(DepartmentNode* node) {
    if (node == nullptr) {
        return;
    }
    for (DepartmentNode* child : node->children) {
        releaseNode(child);
    }
    delete node;
}

void printPostorder(DepartmentNode* node) {
    if (node == nullptr) {
        return;
    }
    for (DepartmentNode* child : node->children) {
        printPostorder(child);
    }
    cout << node->name << endl;
}

struct TreeStatistics {
    size_t departments = 0;
    size_t leaves = 0;
    int height = 0;
};

TreeStatistics collectStatistics(DepartmentNode* node, int depth) {
    TreeStatistics stats;
    if (node == nullptr) {
        return stats;
    }

    stats.departments = 1;
    stats.leaves = node->children.empty() ? 1 : 0;
    stats.height = depth;
    for (DepartmentNode* child : node->children) {
        TreeStatistics childStats = collectStatistics(child, depth + 1);
        stats.departments += childStats.departments;
        stats.leaves += childStats.leaves;
        if (childStats.height > stats.height) {
            stats.height = childStats.height;
        }
    }
    return stats;
}
}

// release all nodes owned by this tree
DepartmentTree::~DepartmentTree() {
    releaseNode(root);
}

// Find a department in the tree
DepartmentNode* findNode(DepartmentNode* node, string name) {
    if (node == nullptr) {
        return nullptr;
    }

    if (namesEqual(node->name, name)) {
        return node;
    }

    for (DepartmentNode* child : node->children) {
        DepartmentNode* found = findNode(child, name);

        if (found != nullptr) {
            return found;
        }
    }

    return nullptr;
}

// Add a department to the tree
void DepartmentTree::addDepartment(string name, string parent) {
    name = trim(name);
    parent = trim(parent);

    if (name.empty()) {
        cout << "Department name cannot be blank." << endl;
        return;
    }

    if (findNode(root, name) != nullptr) {
        cout << "Department already exists." << endl;
        return;
    }

    DepartmentNode* newNode = new DepartmentNode;
    newNode->name = name;

    if (root == nullptr) {
        root = newNode;
        return;
    }

    DepartmentNode* parentNode = findNode(root, parent);

    if (parentNode == nullptr) {
        cout << "Parent department not found." << endl;
        delete newNode;
        return;
    }

    newNode->parent = parentNode;
    parentNode->children.push_back(newNode);
}

// search for a department and display its information
void DepartmentTree::searchDepartment(string name) {
    name = trim(name);
    DepartmentNode* node = findNode(root, name);

    if (node == nullptr) {
        cout << "Department not found: " << name << endl;
        return;
    }

    cout << "Department: " << node->name << endl;
    cout << "Parent: "
         << (node->parent == nullptr ? "None" : node->parent->name) << endl;
    cout << "Direct children: " << node->children.size() << endl;

    int depth = 0;
    for (DepartmentNode* current = node->parent;
         current != nullptr;
         current = current->parent) {
        depth++;
    }
    cout << "Depth: " << depth << endl;
}

bool DepartmentTree::isEmpty() {
    return root == nullptr;
}

// Display departments with indentation
void printTree(DepartmentNode* node, int depth) {
    if (node == nullptr) {
        return;
    }

    for (int i = 0; i < depth; i++) {
        cout << "    ";
    }

    cout << node->name << endl;

    for (DepartmentNode* child : node->children) {
        printTree(child, depth + 1);
    }
}

// display the department hierarchy
void DepartmentTree::showHierarchy() {
    if (root == nullptr) {
        cout << "No departments available." << endl;
        return;
    }

    printTree(root, 0);
}

// visit departments in preorder
void printPreorder(DepartmentNode* node) {
    if (node == nullptr) {
        return;
    }

    cout << node->name << endl;

    for (DepartmentNode* child : node->children) {
        printPreorder(child);
    }
}

// display preorder traversal
void DepartmentTree::preorder() {
    if (root == nullptr) {
        cout << "No departments available." << endl;
        return;
    }

    cout << "Preorder Traversal:" << endl;
    printPreorder(root);
}

// display departments in postorder
void DepartmentTree::postorder() {
    if (root == nullptr) {
        cout << "No departments available." << endl;
        return;
    }
    cout << "Postorder Traversal:" << endl;
    printPostorder(root);
}

// display departments in level order using a queue
void DepartmentTree::levelOrder() {
    if (root == nullptr) {
        cout << "No departments available." << endl;
        return;
    }

    cout << "Level-order Traversal:" << endl;
    queue<DepartmentNode*> pending;
    pending.push(root);
    while (!pending.empty()) {
        DepartmentNode* current = pending.front();
        pending.pop();
        cout << current->name << endl;
        for (DepartmentNode* child : current->children) {
            pending.push(child);
        }
    }
}

// display total departments, leaves, and height
void DepartmentTree::showStats() {
    if (root == nullptr) {
        cout << "No departments available." << endl;
        cout << "Total departments: 0" << endl;
        cout << "Leaves: 0" << endl;
        cout << "Height: N/A" << endl;
        return;
    }

    TreeStatistics stats = collectStatistics(root, 0);
    cout << "Total departments: " << stats.departments << endl;
    cout << "Leaves: " << stats.leaves << endl;
    cout << "Height: " << stats.height << endl;
}

// Load departments from a text file
void DepartmentTree::loadDepartments(string filename) {
    ifstream file(filename);
    string line;
    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;

    if (!file.is_open()) {
        cout << "Cannot open file: " << filename << endl;
        cout << filename << ": 0 accepted, 0 rejected" << endl;
        return;
    }

    while (getline(file, line)) {
        lineNumber++;
        line = trim(line);

        if (line.empty() || line[0] == '#') {
            continue;
        }

        size_t pos = line.find('|');

        if (pos == string::npos ||
            line.find('|', pos + 1) != string::npos) {
            cout << filename << " line " << lineNumber
                 << ": Invalid format." << endl;
            rejected++;
            continue;
        }

        string name = trim(line.substr(0, pos));
        string parent = trim(line.substr(pos + 1));

        if (name.empty() || parent.empty()) {
            cout << filename << " line " << lineNumber
                 << ": Missing information." << endl;
            rejected++;
            continue;
        }

        if (root == nullptr && !namesEqual(parent, "NONE")) {
            cout << filename << " line " << lineNumber
                 << ": Root must have NONE as parent." << endl;
            rejected++;
            continue;
        }

        if (root != nullptr && namesEqual(parent, "NONE")) {
            cout << filename << " line " << lineNumber
                 << ": Only the root can have NONE as parent." << endl;
            rejected++;
            continue;
        }

        if (findNode(root, name) != nullptr ||
            (root != nullptr && findNode(root, parent) == nullptr)) {
            cout << filename << " line " << lineNumber
                 << ": Duplicate department or unknown parent." << endl;
            rejected++;
            continue;
        }

        addDepartment(name, parent);
        accepted++;
    }

    cout << filename << ": " << accepted
         << " accepted, " << rejected << " rejected" << endl;
}

