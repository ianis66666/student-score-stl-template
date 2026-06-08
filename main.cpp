#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <vector>

using namespace std;

template <class T>
T getMax(T a, T b) {
    return (a > b) ? a : b;
}

template <class T>
T getMin(T a, T b) {
    return (a < b) ? a : b;
}

struct Student {
    string id;
    string name;
    int score;
};

void showMenu() {
    cout << "\n===== Student Score Management System =====\n";
    cout << "1. Add student\n";
    cout << "2. List all students\n";
    cout << "3. Sort by score\n";
    cout << "4. Search by id\n";
    cout << "5. Show statistics\n";
    cout << "0. Exit\n";
    cout << "Please choose: ";
}

int readInteger(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please enter an integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int readScore() {
    while (true) {
        int score = readInteger("Score (0-100): ");
        if (score >= 0 && score <= 100) {
            return score;
        }

        cout << "Score must be between 0 and 100.\n";
    }
}

void rebuildIndex(const vector<Student>& students, map<string, size_t>& idIndex) {
    idIndex.clear();
    for (size_t i = 0; i < students.size(); ++i) {
        idIndex[students[i].id] = i;
    }
}

void addStudent(vector<Student>& students, map<string, size_t>& idIndex) {
    Student student;

    cout << "Student id: ";
    getline(cin, student.id);

    if (student.id.empty()) {
        cout << "Student id cannot be empty.\n";
        return;
    }

    if (idIndex.count(student.id) > 0) {
        cout << "Student id already exists. Add failed.\n";
        return;
    }

    cout << "Name: ";
    getline(cin, student.name);

    if (student.name.empty()) {
        cout << "Name cannot be empty.\n";
        return;
    }

    student.score = readScore();
    students.push_back(student);
    idIndex[student.id] = students.size() - 1;

    cout << "Student added successfully.\n";
}

void listStudents(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No student data.\n";
        return;
    }

    cout << "\n";
    cout << left << setw(12) << "ID"
         << setw(20) << "Name"
         << right << setw(8) << "Score" << "\n";
    cout << string(40, '-') << "\n";

    for (const Student& student : students) {
        cout << left << setw(12) << student.id
             << setw(20) << student.name
             << right << setw(8) << student.score << "\n";
    }
}

void sortByScore(vector<Student>& students, map<string, size_t>& idIndex) {
    if (students.empty()) {
        cout << "No student data to sort.\n";
        return;
    }

    sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return a.id < b.id;
    });

    rebuildIndex(students, idIndex);
    cout << "Students sorted by score from high to low.\n";
}

void searchById(const vector<Student>& students, const map<string, size_t>& idIndex) {
    cout << "Search id: ";
    string id;
    getline(cin, id);

    auto found = idIndex.find(id);
    if (found == idIndex.end()) {
        cout << "Student not found.\n";
        return;
    }

    const Student& student = students[found->second];
    cout << "ID: " << student.id << "\n";
    cout << "Name: " << student.name << "\n";
    cout << "Score: " << student.score << "\n";
}

void showStatistics(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No student data for statistics.\n";
        return;
    }

    int total = 0;
    int highest = students[0].score;
    int lowest = students[0].score;
    int passCount = 0;
    int failCount = 0;

    for (const Student& student : students) {
        total += student.score;
        highest = getMax(highest, student.score);
        lowest = getMin(lowest, student.score);

        if (student.score >= 60) {
            ++passCount;
        } else {
            ++failCount;
        }
    }

    double average = static_cast<double>(total) / students.size();

    cout << fixed << setprecision(2);
    cout << "Average score: " << average << "\n";
    cout << "Highest score: " << highest << "\n";
    cout << "Lowest score: " << lowest << "\n";
    cout << "Passed students: " << passCount << "\n";
    cout << "Failed students: " << failCount << "\n";
}

int main() {
    vector<Student> students;
    map<string, size_t> idIndex;

    while (true) {
        showMenu();
        int choice = readInteger("");

        switch (choice) {
            case 1:
                addStudent(students, idIndex);
                break;
            case 2:
                listStudents(students);
                break;
            case 3:
                sortByScore(students, idIndex);
                break;
            case 4:
                searchById(students, idIndex);
                break;
            case 5:
                showStatistics(students);
                break;
            case 0:
                cout << "Goodbye.\n";
                return 0;
            default:
                cout << "Invalid choice. Please choose again.\n";
                break;
        }
    }
}
