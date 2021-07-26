#include "csv_io.h"
#include "records.h"
#include "stats.h"
#include "student.h"
#include <cmath>
#include <cstdio>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

static void clearInputLine() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int runSelfTests() {
    int checks = 0;
    const std::string tmpCsv = "data/test_students_tmp.csv";
    std::vector<Student> seed = {{1, "Ada, Lovelace", 3.95, 19, 20}, {2, "Bob Lee", 2.80, 16, 20}};
    if (!saveStudentsCsv(tmpCsv, seed)) return 1;
    auto loaded = loadStudentsCsv(tmpCsv);
    std::remove(tmpCsv.c_str());
    if (loaded.size() != 2 || loaded[0].name != "Ada, Lovelace") return 1;
    checks += 2;
    std::vector<Student> list = {
        {30, "Zoe", 3.1, 8, 10},
        {10, "Amy", 3.9, 10, 10},
        {20, "Max", 2.5, 6, 10}
    };
    bubbleSortByGpaDescending(list);
    if (list[0].id != 10 || list[2].id != 20) return 1;
    selectionSortByNameAscending(list);
    if (list[0].name != "Amy" || list[2].name != "Zoe") return 1;
    insertionSortByIdAscending(list);
    if (list[0].id != 10 || list[2].id != 30) return 1;
    checks += 3;
    std::vector<Student> svec = {
        {101, "A", 4.0, 10, 10},
        {105, "B", 3.0, 8, 10},
        {110, "C", 2.0, 6, 10},
        {112, "D", 1.0, 5, 10}
    };
    if (std::fabs(averageGpa(svec) - 2.5) > 1e-6) return 1;
    if (std::fabs(medianGpa(svec) - 2.5) > 1e-6) return 1;
    if (binarySearchById(svec, 110) != 2 || binarySearchById(svec, 999) != -1) return 1;
    checks += 3;
    Student zeroCls{200, "Zero", 3.5, 0, 0};
    if (attendancePercent(zeroCls) != 0.0) return 1;
    std::vector<Student> mix = {
        {1, "Safe", 3.2, 9, 10},
        {2, "LowAtt", 3.4, 5, 10},
        {3, "LowGpa", 1.7, 9, 10},
        zeroCls
    };
    auto risk = findAtRiskStudents(mix);
    if (risk.size() != 2) return 1;
    checks += 2;
    std::vector<Student> batch = {
        {302, "Second", 3.1, 4, 5},
        {301, "First", 3.4, 5, 5}
    };
    markBatchAttendance(batch, true);
    if (batch[0].classesAttended != 5 || batch[0].classesTotal != 6) return 1;
    normalizeOrderById(batch);
    if (batch[0].id != 301 || batch[1].id != 302) return 1;
    checks += 2;
    std::cout << "All self-tests passed (" << checks << " checks).\n";
    return 0;
}

int main(int argc, char* argv[]) {
    std::string csvPath = "data/students.csv";
    bool summaryOnly = false;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--self-test") {
            return runSelfTests();
        }
        if (arg == "--summary") {
            summaryOnly = true;
        } else {
            csvPath = arg;
        }
    }
    auto loadRes = loadStudentsCsvWithReport(csvPath);
    std::vector<Student> students = loadRes.students;
    if (loadRes.skippedRows > 0) {
        std::cout << "Skipped " << loadRes.skippedRows << " invalid CSV rows.\n";
    }
    bool dirty = false;
    if (summaryOnly) {
        printClassReport(students);
        return 0;
    }
    int choice = -1;
    while (true) {
        std::cout << "\n=== Student Records Manager" << (dirty ? " [UNSAVED]" : "") << " ===\n";
        std::cout << "1. List Students\n2. Add Student\n3. Search by Name\n"
                  << "4. Mark Attendance\n5. Update GPA\n6. Delete Student\n"
                  << "7. Class Report\n8. Sort Students\n"
                  << "9. Save CSV\n"
                  << "10. Export Honor Roll\n"
                  << "11. Reload CSV\n"
                  << "12. Sort Comparison Benchmark\n"
                  << "0. Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            clearInputLine();
            std::cout << "Invalid choice.\n";
            continue;
        }
        clearInputLine();
        if (choice == 0) {
            if (dirty) {
                char ans = 'n';
                std::cout << "Unsaved changes exist. Save before exit (y/n)? ";
                if ((std::cin >> ans) && (ans == 'y' || ans == 'Y')) {
                    saveStudentsCsv(csvPath, students);
                }
            }
            break;
        }
        if (choice == 1) {
            printStudentsTable(students);
        } else if (choice == 2) {
            Student s;
            s.id = nextAvailableId(students);
            std::cout << "Name: ";
            std::getline(std::cin, s.name);
            std::cout << "GPA (0.0-4.0): ";
            if (!(std::cin >> s.gpa)) { clearInputLine(); continue; }
            clearInputLine();
            if (addStudent(students, s)) {
                std::cout << "Added student ID " << s.id << ".\n"; dirty = true;
            } else {
                std::cout << "Failed to add student.\n";
            }
        } else if (choice == 3) {
            std::string q;
            std::cout << "Search name: ";
            std::getline(std::cin, q);
            printStudentsTable(searchStudentsByName(students, q));
        } else if (choice == 4) {
            int id = 0; char pres = 'y';
            std::cout << "Student ID: ";
            if (!(std::cin >> id)) { clearInputLine(); continue; }
            std::cout << "Present (y/n)? ";
            std::cin >> pres; clearInputLine();
            if (markAttendance(students, id, pres == 'y' || pres == 'Y')) { std::cout << "Updated.\n"; dirty = true; }
            else std::cout << "Student not found.\n";
        } else if (choice == 5) {
            int id = 0; double g = 0.0;
            std::cout << "Student ID: ";
            if (!(std::cin >> id)) { clearInputLine(); continue; }
            std::cout << "New GPA: ";
            if (!(std::cin >> g)) { clearInputLine(); continue; }
            clearInputLine();
            if (updateStudentGpa(students, id, g)) { std::cout << "GPA updated.\n"; dirty = true; }
            else std::cout << "Update failed.\n";
        } else if (choice == 6) {
            int id = 0; char confirm = 'n';
            std::cout << "ID to delete: ";
            if (!(std::cin >> id)) { clearInputLine(); continue; }
            std::cout << "Confirm delete ID " << id << " (y/n)? ";
            std::cin >> confirm; clearInputLine();
            if ((confirm == 'y' || confirm == 'Y') && removeStudentById(students, id)) {
                std::cout << "Removed.\n"; dirty = true;
            } else {
                std::cout << "Not removed.\n";
            }
        } else if (choice == 7) {
            printClassReport(students);
        } else if (choice == 8) {
            int mode = 1;
            std::cout << "Sort by: 1) GPA (Bubble)  2) Name (Selection)  3) Attendance (Selection)  4) ID (Insertion): ";
            if (!(std::cin >> mode)) { clearInputLine(); continue; }
            clearInputLine();
            if (mode == 1) bubbleSortByGpaDescending(students);
            else if (mode == 2) selectionSortByNameAscending(students);
            else if (mode == 3) selectionSortByAttendanceDescending(students);
            else insertionSortByIdAscending(students);
            printStudentsTable(students); dirty = true;
        } else if (choice == 9) {
            if (saveStudentsCsv(csvPath, students)) { std::cout << "Saved.\n"; dirty = false; }
            else std::cout << "Save failed.\n";
        } else if (choice == 10) {
            auto honor = filterByHonorRoll(students);
            if (exportFilteredCsv("data/export_honor_roll.csv", honor))
                std::cout << "Exported " << honor.size() << " honor roll students.\n";
            else std::cout << "Export failed.\n";
        } else if (choice == 11) {
            students = loadStudentsCsv(csvPath); dirty = false;
            std::cout << "Reloaded " << students.size() << " records.\n";
        } else if (choice == 12) {
            printSortComparison(students);
        }
    }
    return 0;
}
