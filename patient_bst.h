#ifndef PATIENT_BST_H
#define PATIENT_BST_H

#include <string>

struct PatientNode
{
    int patientID;
    std::string name;
    int severity;
    PatientNode* left;
    PatientNode* right;

    PatientNode(int id, const std::string& patientName, int level);
};

// BST keyed by patient ID: fast lookup, duplicate check and discharge.
class PatientBST
{
private:
    PatientNode* root;

    PatientNode* insertNode(PatientNode* node, int id, const std::string& name,
                            int severity, bool& inserted);
    const PatientNode* searchNode(const PatientNode* node, int id) const;
    const PatientNode* minNode(const PatientNode* node) const;
    const PatientNode* maxNode(const PatientNode* node) const;
    PatientNode* removeNode(PatientNode* node, int id, std::string& removedName, bool& removed);
    void inOrder(const PatientNode* node) const;
    void preOrder(const PatientNode* node) const;
    void postOrder(const PatientNode* node) const;
    void printHeader() const;
    void printRow(const PatientNode* node) const;
    void clear(PatientNode* node);

    PatientBST(const PatientBST&);
    PatientBST& operator=(const PatientBST&);

public:
    PatientBST();
    ~PatientBST();

    bool insert(int id, const std::string& name, int severity);  // false if ID exists
    void search(int id) const;
    bool discharge(int id, std::string& dischargedName);          // remove by ID
    void displayInOrder() const;
    void displayPreOrder() const;
    void displayPostOrder() const;
    void findMinimum() const;
    void findMaximum() const;
};

#endif
