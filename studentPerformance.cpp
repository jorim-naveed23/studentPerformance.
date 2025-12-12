#include <iostream>
#include <string>
#include <iomanip>
#include <chrono>
#include <thread>
using namespace std;

struct Student {
    string name;
    int rollNo, marks, attendance;
    string grade;
};

Student students[50];
int studentCount = 4;

// --------------------- INITIAL DATA ---------------------
void initStudents() {
    students[0] = {"Ali", 101, 85, 90, "B"};
    students[1] = {"Sara", 102, 35, 60, "F"};
    students[2] = {"Ahmed", 103, 72, 80, "C"};
    students[3] = {"Fatima", 104, 92, 95, "A"};
}

// --------------------- ANIMATIONS ---------------------
void viewAllAnimation() {
    cout << "\n\033[1;34mPreparing Data...\033[0m\n";
    const int total = 30;
    for (int i = 0; i <= total; i++) {
        int progress = (i * 100) / total;
        cout << "\r\033[1;32m[";
        for (int j = 0; j < i; j++) cout << "█";
        for (int j = i; j < total; j++) cout << " ";
        cout << "] " << progress << "%\033[0m";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(50));
    }
    cout << "\n\033[1;36mLoading complete!\033[0m\n";
}

void searchBarAnimation(string msg = "Searching") {
    cout << "\n\033[1;35m" << msg << "...\033[0m\n";
    const int total = 25;
    for (int i = 0; i <= total; i++) {
        int percent = (i * 100) / total;
        cout << "\r\033[1;33m[";
        for (int j = 0; j < i; j++) cout << "=";
        for (int j = i; j < total; j++) cout << " ";
        cout << "] " << percent << "%\033[0m";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(50));
    }
    cout << "\n\033[1;32mSearch complete!\033[0m\n\n";
}

// --------------------- STUDENT FUNCTIONS ---------------------
void addStudent() {
    if(studentCount >= 50) {
        cout << "\033[1;31mDatabase full!\033[0m\n";
        return;
    }
    
    cout << "\n\033[1;36m--- Add Student ---\033[0m\nName: ";
    cin.ignore();
    getline(cin, students[studentCount].name);
    cout << "Roll: ";
    cin >> students[studentCount].rollNo;
    cout << "Marks: ";
    cin >> students[studentCount].marks;
    cout << "Attendance %: ";
    cin >> students[studentCount].attendance;
    
    int m = students[studentCount].marks;
    if(m >= 90) students[studentCount].grade = "A";
    else if(m >= 80) students[studentCount].grade = "B";
    else if(m >= 70) students[studentCount].grade = "C";
    else if(m >= 60) students[studentCount].grade = "D";
    else if(m >= 40) students[studentCount].grade = "E";
    else students[studentCount].grade = "F";
    
    studentCount++;
    cout << "\033[1;32m✓ Student added!\033[0m\n";
}

void evaluateGrade() {
    string name;
    int marks, attendance;
    
    cout << "\n\033[1;36m--- Grade Evaluation ---\033[0m\nYour Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Your Marks: ";
    cin >> marks;
    cout << "Your Attendance %: ";
    cin >> attendance;
    
    string grade;
    if(marks >= 90 && attendance >= 90) grade = "A+";
    else if(marks >= 80) grade = "A";
    else if(marks >= 70) grade = "B";
    else if(marks >= 60) grade = "C";
    else if(marks >= 50) grade = "D";
    else if(marks >= 40) grade = "E";
    else grade = "F";
    
    cout << "\n\033[1;36m=== RESULT ===\033[0m\n";
    cout << left << setw(12) << "Name:" << name << endl;
    cout << left << setw(12) << "Marks:" << marks << endl;
    cout << left << setw(12) << "Attendance:" << attendance << "%" << endl;
    cout << left << setw(12) << "Grade:" << grade << endl;
    
    if(grade == "A" || grade == "A+") cout << "\033[1;32mExcellent!\033[0m\n";
    else if(grade == "B" || grade == "C") cout << "\033[1;33mGood!\033[0m\n";
    else if(grade == "D" || grade == "E") cout << "\033[1;33mNeed improvement!\033[0m\n";
    else cout << "\033[1;31mFailed!\033[0m\n";
}

void viewStudents() {
    if(studentCount == 0) {
        cout << "\033[1;31m\nNo students found.\033[0m\n";
        return;
    }

    cout << "\n\033[1;36m--- All Students ---\033[0m\n";
    cout << left << setw(15) << "Name" 
         << setw(6) << "Roll" 
         << setw(6) << "Marks" 
         << setw(10) << "Attend" 
         << setw(6) << "Grade" << endl;
    cout << "------------------------------------------------\n";

    for(int i = 0; i < studentCount; i++) {
        cout << left << setw(15) << students[i].name
             << setw(6) << students[i].rollNo
             << setw(6) << students[i].marks
             << setw(10) << (to_string(students[i].attendance) + "%")
             << setw(6) << students[i].grade << endl;
        this_thread::sleep_for(chrono::milliseconds(150)); // Animated row display
    }
}

void studentSets() {
    if(studentCount == 0) {
        cout << "\033[1;31m\nNo students.\033[0m\n";
        return;
    }
    
    cout << "\n\033[1;36m--- Student Sets ---\033[0m\n";
    cout << "\n\033[1;32m✓ Passed (Marks >= 40):\033[0m\n";
    for(int i = 0; i < studentCount; i++)
        if(students[i].marks >= 40) 
            cout << "  " << students[i].name << " (Roll: " << students[i].rollNo << ")\n";
    
    cout << "\n\033[1;31m✗ Failed (Marks < 40):\033[0m\n";
    for(int i = 0; i < studentCount; i++)
        if(students[i].marks < 40) 
            cout << "  " << students[i].name << " (Roll: " << students[i].rollNo << ")\n";
    
    cout << "\n\033[1;36m📊 Good Attendance (>= 75%):\033[0m\n";
    for(int i = 0; i < studentCount; i++)
        if(students[i].attendance >= 75) 
            cout << "  " << students[i].name << " (Roll: " << students[i].rollNo << ")\n";
}

void matrixRepresentation() {
    if(studentCount == 0) {
        cout << "\033[1;31m\nNo students.\033[0m\n";
        return;
    }

    cout << "\n\033[1;36m--- Matrix ---\033[0m\n";
    cout << left << setw(15) << "Name"
         << setw(6) << "Roll"
         << setw(6) << "Marks"
         << setw(12) << "Attendance"
         << setw(6) << "Grade" << endl;

    for(int i = 0; i < studentCount; i++) {
        cout << left << setw(15) << students[i].name
             << setw(6) << students[i].rollNo
             << setw(6) << students[i].marks
             << setw(12) << (to_string(students[i].attendance) + "%")
             << setw(6) << students[i].grade << endl;
    }
}

void performanceGraph() {
    if(studentCount < 2) {
        cout << "\033[1;31m\nNeed 2+ students.\033[0m\n";
        return;
    }

    cout << "\n\033[1;36m--- Performance Graph ---\033[0m\n";
    cout << left << setw(15) << "Student" << "Marks\tGraph\n";

    for(int i = 0; i < studentCount; i++) {
        cout << left << setw(15) << students[i].name
             << students[i].marks << "\t";
        for(int j = 0; j < students[i].marks / 5; j++) cout << "*";
        cout << endl;
    }
}

void treeHierarchy() {
    if(studentCount == 0) {
        cout << "\033[1;31m\nNo students.\033[0m\n";
        return;
    }

    cout << "\n\033[1;36m--- Performance Tree ---\033[0m\n";
    Student sorted[50];
    for(int i = 0; i < studentCount; i++) sorted[i] = students[i];

    for(int i = 0; i < studentCount - 1; i++)
        for(int j = 0; j < studentCount - i - 1; j++)
            if(sorted[j].marks < sorted[j+1].marks)
                swap(sorted[j], sorted[j+1]);

    for(int i = 0; i < studentCount; i++) {
        cout << string(i*2, ' ');
        cout << "└── " << sorted[i].name << " (" << sorted[i].marks << " marks, Grade: " << sorted[i].grade << ")\n";
    }
}

void searchStudent() {
    if(studentCount == 0) {
        cout << "\033[1;31m\nNo students.\033[0m\n";
        return;
    }

    int roll;
    cout << "\n\033[1;36m--- Search ---\033[0m\nRoll: ";
    cin >> roll;

    cout << "\n\033[1;35mSearching...\033[0m\n";
    const int total = 25;
    bool found = false;
    Student* foundStudent = nullptr;
    
    for (int i = 0; i <= total; i++) {
        int percent = (i * 100) / total;
        cout << "\r\033[1;33m[";
        for (int j = 0; j < i; j++) cout << "=";
        for (int j = i; j < total; j++) cout << " ";
        cout << "] " << percent << "%\033[0m";
        cout.flush();
        
        // Search during animation
        if (i < studentCount && i < total) {
            if (students[i].rollNo == roll) {
                found = true;
                foundStudent = &students[i];
            }
        }
        this_thread::sleep_for(chrono::milliseconds(50));
    }
    
    cout << "\n\033[1;32mSearch complete!\033[0m\n\n";
    
    if(found && foundStudent != nullptr) {
        cout << "\033[1;32m✓ Found!\033[0m\n";
        cout << left << setw(12) << "Name:" << foundStudent->name << endl;
        cout << left << setw(12) << "Roll:" << foundStudent->rollNo << endl;
        cout << left << setw(12) << "Marks:" << foundStudent->marks << endl;
        cout << left << setw(12) << "Attendance:" << foundStudent->attendance << "%" << endl;
        cout << left << setw(12) << "Grade:" << foundStudent->grade << endl;
    } else {
        cout << "\033[1;31m✗ Not found!\033[0m\n";
    }
}

void exportReport() {
    if(studentCount == 0) {
        cout << "\033[1;31m\nNo students.\033[0m\n";
        return;
    }

    cout << "\033[1;35m\n=== REPORT ===\033[0m\n";
    for(int i = 0; i < studentCount; i++) {
        cout << left << setw(12) << "Name:" << students[i].name << endl;
        cout << left << setw(12) << "Roll:" << students[i].rollNo << endl;
        cout << left << setw(12) << "Marks:" << students[i].marks << endl;
        cout << left << setw(12) << "Attendance:" << students[i].attendance << "%" << endl;
        cout << left << setw(12) << "Grade:" << students[i].grade << endl;
        cout << "--------------------\n";
    }
    cout << "\033[1;32m✓ Report ready!\033[0m\n";
}

void statistics() {
    if(studentCount == 0) {
        cout << "\033[1;31m\nNo students.\033[0m\n";
        return;
    }

    cout << "\n\033[1;36m--- Statistics ---\033[0m\n";
    int total = 0, pass = 0, goodAtt = 0, topMark = 0;
    string topStudent;

    for(int i = 0; i < studentCount; i++) {
        total += students[i].marks;
        if(students[i].marks >= 40) pass++;
        if(students[i].attendance >= 75) goodAtt++;
        if(students[i].marks > topMark) {
            topMark = students[i].marks;
            topStudent = students[i].name;
        }
    }

    cout << left << setw(20) << "Total Students:" << studentCount << endl;
    cout << left << setw(20) << "Average Marks:" << fixed << setprecision(2) << (double)total/studentCount << endl;
    cout << left << setw(20) << "Pass %:" << (pass*100.0/studentCount) << "%" << endl;
    cout << left << setw(20) << "Good Attendance:" << goodAtt << endl;
    cout << left << setw(20) << "Top Student:" << topStudent << " (" << topMark << " marks)" << endl;
}

// --------------------- MENU ---------------------
void showMenu() {
    cout << "\033[1;36m\n========================\n   PERFORMANCE EVALUATOR\n========================\033[0m\n";
    cout << "\033[1;33m1. Add Student\n2. Evaluate Your Grade\n3. View All\n4. Student Sets\n5. Matrix\n6. Graph\n7. Tree\n8. Statistics\n9. Search\n10. Report\n11. Exit\033[0m\nChoice: ";
}

// --------------------- MAIN ---------------------
int main() {
    cout << "\033[1;36m========================\n   WELCOME\n========================\033[0m\n";
    initStudents();

    int choice;
    do {
        showMenu();
        cin >> choice;

        switch(choice) {
            case 1: addStudent(); break;
            case 2: evaluateGrade(); break;
            case 3: 
                viewAllAnimation(); // 🔹 Animation before viewing all
                viewStudents(); 
                break;
            case 4: studentSets(); break;
            case 5: matrixRepresentation(); break;
            case 6: performanceGraph(); break;
            case 7: treeHierarchy(); break;
            case 8: statistics(); break;
            case 9: searchStudent(); break; // Search animation inside
            case 10: exportReport(); break;
            case 11: cout << "\033[1;36m\nGoodbye!\033[0m\n"; break;
            default: cout << "\033[1;31m\nInvalid Choice!\033[0m\n";
        }

        if(choice != 11) {
            cout << "\nPress Enter...";
            cin.ignore();
            cin.get();
        }
    } while(choice != 11);

    return 0;
}