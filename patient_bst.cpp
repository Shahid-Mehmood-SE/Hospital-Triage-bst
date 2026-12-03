#include "patient_bst.h"
#include <iomanip>
#include <iostream>
using namespace std;

PatientNode::PatientNode(int id, const string& patientName, int level)
    : patientID(id), name(patientName), severity(level), left(nullptr), right(nullptr) {}

PatientBST::PatientBST() : root(nullptr) {}

PatientBST::~PatientBST()
{
    clear(root);
}

PatientNode* PatientBST::insertNode(PatientNode* node, int id, const string& name,
                                    int severity, bool& inserted)
{
    if (node == nullptr)
    {
        inserted = true;
        return new PatientNode(id, name, severity);
    }
    if (id < node->patientID)
        node->left = insertNode(node->left, id, name, severity, inserted);
    else if (id > node->patientID)
        node->right = insertNode(node->right, id, name, severity, inserted);
    return node;
}

bool PatientBST::insert(int id, const string& name, int severity)
{
    bool inserted = false;
    root = insertNode(root, id, name, severity, inserted);
    return inserted;
}

const PatientNode* PatientBST::searchNode(const PatientNode* node, int id) const
{
    if (node == nullptr || node->patientID == id)
        return node;
    if (id < node->patientID)
        return searchNode(node->left, id);
    return searchNode(node->right, id);
}

void PatientBST::printHeader() const
{
    cout << left << setw(8) << "ID" << setw(22) << "Name" << setw(10) << "Severity" << "\n";
    cout << "--------------------------------------------\n";
}

void PatientBST::printRow(const PatientNode* node) const
{
    cout << left << setw(8) << node->patientID << setw(22) << node->name
         << setw(10) << node->severity << "\n";
}

void PatientBST::search(int id) const
{
    const PatientNode* result = searchNode(root, id);
    if (result == nullptr)
    {
        cout << "Patient not found.\n";
        return;
    }
    printHeader();
    printRow(result);
}

void PatientBST::inOrder(const PatientNode* node) const
{
    if (node == nullptr) return;
    inOrder(node->left);
    printRow(node);
    inOrder(node->right);
}

void PatientBST::preOrder(const PatientNode* node) const
{
    if (node == nullptr) return;
    printRow(node);
    preOrder(node->left);
    preOrder(node->right);
}

void PatientBST::postOrder(const PatientNode* node) const
{
    if (node == nullptr) return;
    postOrder(node->left);
    postOrder(node->right);
    printRow(node);
}

void PatientBST::displayInOrder() const
{
    if (root == nullptr) { cout << "No patients registered.\n"; return; }
    cout << "\nPatients (Ascending ID - Inorder):\n";
    printHeader();
    inOrder(root);
}

void PatientBST::displayPreOrder() const
{
    if (root == nullptr) { cout << "No patients registered.\n"; return; }
    cout << "\nPatients (Preorder):\n";
    printHeader();
    preOrder(root);
}

void PatientBST::displayPostOrder() const
{
    if (root == nullptr) { cout << "No patients registered.\n"; return; }
    cout << "\nPatients (Postorder):\n";
    printHeader();
    postOrder(root);
}

const PatientNode* PatientBST::minNode(const PatientNode* node) const
{
    if (node == nullptr) return nullptr;
    while (node->left != nullptr)
        node = node->left;
    return node;
}

const PatientNode* PatientBST::maxNode(const PatientNode* node) const
{
    if (node == nullptr) return nullptr;
    while (node->right != nullptr)
        node = node->right;
    return node;
}

void PatientBST::findMinimum() const
{
    const PatientNode* result = minNode(root);
    if (result == nullptr) { cout << "No patients registered.\n"; return; }
    cout << "Smallest Patient ID:\n";
    printHeader();
    printRow(result);
}

void PatientBST::findMaximum() const
{
    const PatientNode* result = maxNode(root);
    if (result == nullptr) { cout << "No patients registered.\n"; return; }
    cout << "Largest Patient ID:\n";
    printHeader();
    printRow(result);
}

PatientNode* PatientBST::removeNode(PatientNode* node, int id, string& removedName, bool& removed)
{
    if (node == nullptr)
        return nullptr;

    if (id < node->patientID)
        node->left = removeNode(node->left, id, removedName, removed);
    else if (id > node->patientID)
        node->right = removeNode(node->right, id, removedName, removed);
    else
    {
        removed = true;
        removedName = node->name;

        if (node->left == nullptr)
        {
            PatientNode* right = node->right;
            delete node;
            return right;
        }
        if (node->right == nullptr)
        {
            PatientNode* left = node->left;
            delete node;
            return left;
        }

        // Two children: copy in-order successor, then delete it from right subtree.
        const PatientNode* successor = minNode(node->right);
        int successorID = successor->patientID;
        node->patientID = successor->patientID;
        node->name = successor->name;
        node->severity = successor->severity;

        bool dummyRemoved = false;
        string dummyName;
        node->right = removeNode(node->right, successorID, dummyName, dummyRemoved);
    }
    return node;
}

bool PatientBST::discharge(int id, string& dischargedName)
{
    bool removed = false;
    root = removeNode(root, id, dischargedName, removed);
    return removed;
}

void PatientBST::clear(PatientNode* node)
{
    if (node == nullptr) return;
    clear(node->left);
    clear(node->right);
    delete node;
}
