#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

struct Student {
    int id;
    string name;
    string branch;
    int year;
    float cgpa;
    string phone;
};

const string FILENAME = "students.txt";

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

vector<Student> loadStudents() {
    vector<Student> list;
    ifstream file(FILENAME);
    if (!file.is_open()) return list;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        Student s;
        string temp;
        getline(ss, temp, ','); s.id = stoi(temp);
        getline(ss, s.name, ',');
        getline(ss, s.branch, ',');
        getline(ss, temp, ','); s.year = stoi(temp);
        getline(ss, temp, ','); s.cgpa = stof(temp);
        getline(ss, s.phone, ',');
        list.push_back(s);
    }
    return list;
}

void saveStudents(vector<Student>& list) {
    ofstream file(FILENAME);
    for (auto& s : list) {
        file << s.id << "," << s.name << "," << s.branch << ","
             << s.year << "," << s.cgpa << "," << s.phone << "\n";
    }
}

int getNextID(vector<Student>& list) {
    int max = 0;
    for (auto& s : list)
        if (s.id > max) max = s.id;
    return max + 1;
}

void addStudent() {
    vector<Student> list = loadStudents();
    Student s;
    s.id = getNextID(list);

    cout << "\nEnter Name   : ";
    cin.ignore();
    getline(cin, s.name);
    cout << "Enter Branch : ";
    getline(cin, s.branch);
    cout << "Enter Year   : ";
    cin >> s.year;
    cout << "Enter CGPA   : ";
    cin >> s.cgpa;
    cout << "Enter Phone  : ";
    cin >> s.phone;

    list.push_back(s);
    saveStudents(list);
    cout << "\nStudent added! ID assigned: " << s.id << endl;
}

void displayAll() {
    vector<Student> list = loadStudents();
    if (list.empty()) {
        cout << "\nNo records found.\n";
        return;
    }

    cout << "\n";
    cout << left << setw(5) << "ID"
         << setw(20) << "Name"
         << setw(12) << "Branch"
         << setw(6)  << "Year"
         << setw(7)  << "CGPA"
         << setw(13) << "Phone" << "\n";
    cout << string(60, '-') << "\n";

    for (auto& s : list) {
        cout << left << setw(5) << s.id
             << setw(20) << s.name
             << setw(12) << s.branch
             << setw(6)  << s.year
             << setw(7)  << fixed << setprecision(2) << s.cgpa
             << setw(13) << s.phone << "\n";
    }
    cout << "\nTotal: " << list.size() << " student(s)\n";
}

void searchStudent() {
    int id;
    cout << "\nEnter Student ID to search: ";
    cin >> id;

    vector<Student> list = loadStudents();
    for (auto& s : list) {
        if (s.id == id) {
            cout << "\nID     : " << s.id << "\n";
            cout << "Name   : " << s.name << "\n";
            cout << "Branch : " << s.branch << "\n";
            cout << "Year   : " << s.year << "\n";
            cout << "CGPA   : " << s.cgpa << "\n";
            cout << "Phone  : " << s.phone << "\n";
            return;
        }
    }
    cout << "\nStudent with ID " << id << " not found.\n";
}

void updateStudent() {
    int id;
    cout << "\nEnter Student ID to update: ";
    cin >> id;

    vector<Student> list = loadStudents();
    for (auto& s : list) {
        if (s.id == id) {
            cout << "Leave blank to keep current value.\n\n";

            clearInput();
            string temp;

            cout << "Name   [" << s.name << "] : ";
            getline(cin, temp);
            if (!temp.empty()) s.name = temp;

            cout << "Branch [" << s.branch << "] : ";
            getline(cin, temp);
            if (!temp.empty()) s.branch = temp;

            cout << "Year   [" << s.year << "] : ";
            getline(cin, temp);
            if (!temp.empty()) s.year = stoi(temp);

            cout << "CGPA   [" << s.cgpa << "] : ";
            getline(cin, temp);
            if (!temp.empty()) s.cgpa = stof(temp);

            cout << "Phone  [" << s.phone << "] : ";
            getline(cin, temp);
            if (!temp.empty()) s.phone = temp;

            saveStudents(list);
            cout << "\nRecord updated successfully.\n";
            return;
        }
    }
    cout << "\nStudent with ID " << id << " not found.\n";
}

void deleteStudent() {
    int id;
    cout << "\nEnter Student ID to delete: ";
    cin >> id;

    vector<Student> list = loadStudents();
    for (int i = 0; i < list.size(); i++) {
        if (list[i].id == id) {
            cout << "Delete " << list[i].name << "? (y/n): ";
            char c;
            cin >> c;
            if (c == 'y' || c == 'Y') {
                list.erase(list.begin() + i);
                saveStudents(list);
                cout << "Record deleted.\n";
            } else {
                cout << "Cancelled.\n";
            }
            return;
        }
    }
    cout << "\nStudent with ID " << id << " not found.\n";
}

int main() {
    int choice;

    cout << "==============================\n";
    cout << "  Student Management System  \n";
    cout << "==============================\n";

    do {
        cout << "\n1. Add Student\n";
        cout << "2. Display All\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "0. Exit\n";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent();     break;
            case 2: displayAll();     break;
            case 3: searchStudent();  break;
            case 4: updateStudent();  break;
            case 5: deleteStudent();  break;
            case 0: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid option.\n";
        }

    } while (choice != 0);

    return 0;
}
