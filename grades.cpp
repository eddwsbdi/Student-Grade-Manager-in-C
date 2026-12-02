// Student Grade Manager in C++

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

struct Student {
    string name;
    double grade;
};

void addStudent(vector<Student>& students) {
    Student s;
    cout << "Student name: ";
    getline(cin, s.name);

    cout << "Grade (0-100): ";
    while (!(cin >> s.grade) || s.grade < 0 || s.grade > 100) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid grade. Enter a number from 0 to 100: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    students.push_back(s);
    cout << "Added " << s.name << ".\n";
}

void showStudents(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No students yet.\n";
        return;
    }

    cout << fixed << setprecision(1);
    cout << "\n" << left << setw(5) << "No."
         << setw(20) << "Name" << "Grade\n";
    cout << string(32, '-') << "\n";

    for (size_t i = 0; i < students.size(); i++) {
        cout << left << setw(5) << i + 1
             << setw(20) << students[i].name
             << students[i].grade << "\n";
    }
}

void showStatistics(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No students yet.\n";
        return;
    }

    double total = 0;
    const Student* best = &students[0];
    const Student* worst = &students[0];

    for (const Student& s : students) {
        total += s.grade;
        if (s.grade > best->grade) best = &s;
        if (s.grade < worst->grade) worst = &s;
    }

    cout << fixed << setprecision(1);
    cout << "Average: " << total / students.size() << "\n";
    cout << "Highest: " << best->name << " (" << best->grade << ")\n";
    cout << "Lowest:  " << worst->name << " (" << worst->grade << ")\n";
}

int main() {
    vector<Student> students;
    int choice;

    do {
        cout << "\n=== Student Grade Manager ===\n";
        cout << "1. Add student\n";
        cout << "2. Show all students\n";
        cout << "3. Show statistics\n";
        cout << "4. Quit\n";
        cout << "Choose: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: showStudents(students); break;
            case 3: showStatistics(students); break;
            case 4: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}
