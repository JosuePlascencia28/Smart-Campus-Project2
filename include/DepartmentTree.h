#pragma once

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Purpose: public interface and node representation for the department tree.
// Author: Smart Campus project team.
// one department
struct DepartmentNode {
    string name;
    vector<DepartmentNode*> children;
    DepartmentNode* parent = nullptr;
};

// stores the department hierarchy
class DepartmentTree {
private:
    DepartmentNode* root = nullptr;

public:
    DepartmentTree() = default;
    ~DepartmentTree();
    DepartmentTree(const DepartmentTree&) = delete;
    DepartmentTree& operator=(const DepartmentTree&) = delete;

    bool isEmpty();
    void addDepartment(string name, string parent);
    void searchDepartment(string name);
    void showHierarchy();
    void preorder();
    void postorder();
    void levelOrder();
    void showStats();
    void loadDepartments(string filename);
};

