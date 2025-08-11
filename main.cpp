#include <bits/stdc++.h>
using namespace std;

int SUBJECT_COUNT = 5;
vector<string> subjectNames;

// ANSI color codes
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"

struct Student {
    int roll;
    string name;
    vector<int> marks;

    int total() const {
        return accumulate(marks.begin(), marks.end(), 0);
    }

    double percentage() const {
        if (SUBJECT_COUNT == 0) return 0.0;
        return (double)total() / SUBJECT_COUNT;
    }

    string grade() const {
        double p = percentage();
        if (p >= 90) return "A+";
        else if (p >= 80) return "A";
        else if (p >= 70) return "B";
        else if (p >= 60) return "C";
        else if (p >= 50) return "D";
        else return "F";
    }

    double gpa() const {
        double p = percentage();
        if (p >= 90) return 10.0;
        else if (p >= 80) return 9.0;
        else if (p >= 70) return 8.0;
        else if (p >= 60) return 7.0;
        else if (p >= 50) return 6.0;
        else return 0.0;
    }
};

int getIntInput(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        else {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Save subjects to file
void saveSubjects() {
    ofstream file("subjects.txt");
    for (auto &sub : subjectNames) file << sub << "\n";
}

// Load subjects from file or ask user
void loadSubjects() {
    ifstream file("subjects.txt");
    if (!file) {
        cout << "How many subjects? (enter a number): ";
        SUBJECT_COUNT = getIntInput("");
        subjectNames.assign(SUBJECT_COUNT, "");
        cin.ignore();
        cout << "Enter subject names:\n";
        for (int i = 0; i < SUBJECT_COUNT; i++) {
            cout << "Subject " << i + 1 << ": ";
            getline(cin, subjectNames[i]);
        }
        saveSubjects();
    } else {
        // read all lines into subjectNames
        subjectNames.clear();
        string line;
        while (getline(file, line)) {
            if (!line.empty()) subjectNames.push_back(line);
        }
        SUBJECT_COUNT = (int)subjectNames.size();
        if (SUBJECT_COUNT == 0) {
            // fallback default
            SUBJECT_COUNT = 5;
            subjectNames = { "MATHS","SCIENC","COMPUT","ENGLIS","SST" };
            saveSubjects();
        }
    }
}

// Save student data
void saveToFile(const vector<Student> &students) {
    ofstream file("students.txt");
    for (const auto &s : students) {
        file << s.roll << "|" << s.name << "|";
        for (int m : s.marks) file << m << " ";
        file << "\n";
    }
}

// Load student data
void loadFromFile(vector<Student> &students) {
    ifstream file("students.txt");
    if (!file) return;
    students.clear();
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Student s;
        string rollStr, name, marksStr;
        getline(ss, rollStr, '|');
        getline(ss, name, '|');
        getline(ss, marksStr);
        if (rollStr.empty()) continue;
        s.roll = stoi(rollStr);
        s.name = name;
        stringstream marksStream(marksStr);
        int mark;
        while (marksStream >> mark) s.marks.push_back(mark);
        // If file had different subject count, adjust vector size:
        if ((int)s.marks.size() < SUBJECT_COUNT) s.marks.resize(SUBJECT_COUNT, 0);
        students.push_back(s);
    }
}

// Add new student
void addStudent(vector<Student> &students) {
    Student s;
    s.roll = getIntInput("Enter Roll Number: ");
    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, s.name);
    s.marks.resize(SUBJECT_COUNT);
    for (int i = 0; i < SUBJECT_COUNT; ++i) {
        s.marks[i] = getIntInput("Enter marks for " + subjectNames[i] + ": ");
    }
    students.push_back(s);
    saveToFile(students);
    cout << "Student added successfully.\n";
}

// Sort students
void sortStudents(vector<Student> &students, int sortChoice) {
    if (sortChoice == 1) {
        sort(students.begin(), students.end(), [](auto &a, auto &b) { return a.roll < b.roll; });
    } else if (sortChoice == 2) {
        sort(students.begin(), students.end(), [](auto &a, auto &b) { return a.percentage() > b.percentage(); });
    }
}

// Color grade output
string gradeColor(const string &grade) {
    if (grade == "A+" || grade == "A") return string(GREEN) + grade + RESET;
    else if (grade == "B" || grade == "C") return string(YELLOW) + grade + RESET;
    else return string(RED) + grade + RESET;
}

// Edit subjects (replace all)
void editSubjects() {
    cin.ignore();
    cout << "How many subjects now? (enter a number): ";
    SUBJECT_COUNT = getIntInput("");
    subjectNames.assign(SUBJECT_COUNT, "");
    cin.ignore();
    cout << "Enter subject names:\n";
    for (int i = 0; i < SUBJECT_COUNT; i++) {
        cout << "Subject " << i + 1 << ": ";
        getline(cin, subjectNames[i]);
    }
    saveSubjects();
    cout << "Subjects updated successfully.\n";
}

// Display all students (alignment fixes)
void displayAll(vector<Student> &students) {
    if (students.empty()) {
        cout << "No student records available.\n";
        return;
    }

    cout << "Sort by: 1. Roll Number  2. Percentage (High to Low)  3. No Sorting\n";
    int sortChoice = getIntInput("Enter choice: ");
    sortStudents(students, sortChoice);

    // Header: Roll and Name left aligned, numeric columns right aligned so header lines up with numbers
    cout << left << setw(6) << "Roll" << setw(20) << "Name";
    cout << right; // numeric headers should be right-aligned
    for (auto &sub : subjectNames) {
        string t = sub;
        if ((int)t.size() > 6) t = t.substr(0, 6);
        cout << setw(8) << t;
    }
    cout << setw(8) << "Total" << setw(10) << "Percent" << setw(8) << "Grade" << setw(6) << "GPA" << "\n";

    cout << string(6 + 20 + 8 * SUBJECT_COUNT + 32, '-') << "\n";

    double totalPercent = 0;
    int passCount = 0, failCount = 0;
    double maxPercent = -1;
    string topper;

    for (const auto &s : students) {
        double perc = s.percentage();
        totalPercent += perc;
        if (perc >= 50) passCount++;
        else failCount++;
        if (perc > maxPercent) { maxPercent = perc; topper = s.name; }

        // Print roll & name (left)
        cout << left << setw(6) << s.roll << setw(20) << s.name;

        // Marks (right)
        cout << right;
        for (int i = 0; i < SUBJECT_COUNT; ++i) {
            int m = (i < (int)s.marks.size() ? s.marks[i] : 0);
            cout << setw(8) << m;
        }

        // Total
        cout << setw(8) << s.total();

        // Percent string (right, within width)
        stringstream percSS;
        percSS << fixed << setprecision(2) << perc << "%";
        cout << setw(10) << percSS.str();

        // Grade: print plain (to reserve spacing), then backspace the grade's length and print colored version
        string g = s.grade();
        cout << setw(8) << g;                    // reserve 8 chars, grade right-aligned
        // move back over the grade characters themselves (not the padding)
        string backspaces(g.size(), '\b');
        cout << backspaces << gradeColor(g);     // overwrite only the grade characters with colored ones

        // GPA (right)
        cout << setw(6) << fixed << setprecision(1) << s.gpa() << "\n";
    }

    cout << "\n--- Class Statistics ---\n";
    cout << "Average Percentage: " << fixed << setprecision(2) << (totalPercent / students.size()) << "%\n";
    cout << "Topper: " << topper << " (" << fixed << setprecision(2) << maxPercent << "%)\n";
    cout << "Pass Count: " << passCount << "  Fail Count: " << failCount << "\n";
}

// Search student
void searchStudent(const vector<Student> &students) {
    int roll = getIntInput("Enter Roll Number to search: ");
    for (const auto &s : students) {
        if (s.roll == roll) {
            cout << "Found: " << s.name << "\n";
            cout << "Percentage: " << s.percentage() << "%, Grade: " << s.grade()
                 << ", GPA: " << s.gpa() << "\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

// Edit student
void editStudent(vector<Student> &students) {
    int roll = getIntInput("Enter Roll Number to edit: ");
    for (auto &s : students) {
        if (s.roll == roll) {
            cin.ignore();
            cout << "Enter new name (" << s.name << "): ";
            getline(cin, s.name);
            s.marks.resize(SUBJECT_COUNT);
            for (int i = 0; i < SUBJECT_COUNT; ++i) {
                s.marks[i] = getIntInput("Enter new marks for " + subjectNames[i] + ": ");
            }
            saveToFile(students);
            cout << "Student updated successfully.\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

// Delete student
void deleteStudent(vector<Student> &students) {
    int roll = getIntInput("Enter Roll Number to delete: ");
    auto it = remove_if(students.begin(), students.end(), [roll](const Student &s) { return s.roll == roll; });
    if (it != students.end()) {
        students.erase(it, students.end());
        saveToFile(students);
        cout << "Student deleted successfully.\n";
    } else {
        cout << "Student not found.\n";
    }
}

int main() {
    vector<Student> students;
    loadSubjects();
    loadFromFile(students);

    while (true) {
        cout << "\n=== Student Report Card Menu ===\n";
        cout << "1. Add Student\n2. Display All Students\n3. Search Student\n4. Edit Student\n5. Delete Student\n6. Exit\n7. Edit Subject Names\n";
        int choice = getIntInput("Enter choice: ");

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: displayAll(students); break;
            case 3: searchStudent(students); break;
            case 4: editStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6: cout << "Exiting...\n"; return 0;
            case 7: editSubjects(); break;
            default: cout << "Invalid choice.\n";
        }
    }
}
