#include <iostream>
#include <limits>
#include <string>
#include "patient_bst.h"
using namespace std;

int readInt(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void showMenu()
{
    cout << "\n========================================\n"
         << "   HOSPITAL PATIENT RECORD SEARCH SYSTEM\n"
         << "========================================\n"
         << "1. Register a New Patient\n"
         << "2. Search Patient by ID\n"
         << "3. Display Patients in Ascending ID Order (Inorder)\n"
         << "4. Display Preorder Traversal\n"
         << "5. Display Postorder Traversal\n"
         << "6. Find Patient with Smallest ID\n"
         << "7. Find Patient with Largest ID\n"
         << "8. Discharge Patient by ID\n"
         << "9. Exit\n";
}

int main()
{
    PatientBST records;
    int choice = 0;

    do
    {
        showMenu();
        choice = readInt("Enter your choice: ");

        switch (choice)
        {
        case 1:
        {
            int id = readInt("Enter Patient ID: ");
            string name;
            while (true)
            {
                cout << "Enter Patient Name: ";
                getline(cin, name);
                if (!name.empty()) break;
                cout << "Name cannot be empty.\n";
            }
            int severity;
            while (true)
            {
                severity = readInt("Enter Severity (1 = critical ... 5 = minor): ");
                if (severity >= 1 && severity <= 5) break;
                cout << "Severity must be between 1 and 5.\n";
            }
            if (records.insert(id, name, severity))
                cout << "Patient registered successfully.\n";
            else
                cout << "Patient ID " << id << " already exists. Nothing added.\n";
            break;
        }
        case 2:
            records.search(readInt("Enter Patient ID to search: "));
            break;
        case 3:
            records.displayInOrder();
            break;
        case 4:
            records.displayPreOrder();
            break;
        case 5:
            records.displayPostOrder();
            break;
        case 6:
            records.findMinimum();
            break;
        case 7:
            records.findMaximum();
            break;
        case 8:
        {
            int id = readInt("Enter Patient ID to discharge: ");
            string name;
            if (records.discharge(id, name))
                cout << "Discharged: " << name << " (ID " << id << ")\n";
            else
                cout << "Patient ID " << id << " not found.\n";
            break;
        }
        case 9:
            cout << "Exiting Patient Record Search System. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please enter a number from 1 to 9.\n";
        }
    } while (choice != 9);

    return 0;
}
