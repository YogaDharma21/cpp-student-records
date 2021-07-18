#include "records.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>

static std::string lowerText(const std::string& text) {
    std::string out = text;
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

static std::string trimSpaces(const std::string& raw) {
    std::size_t start = 0;
    while (start < raw.size() && std::isspace(static_cast<unsigned char>(raw[start]))) {
        ++start;
    }
    std::size_t end = raw.size();
    while (end > start && std::isspace(static_cast<unsigned char>(raw[end - 1]))) {
        --end;
    }
    return raw.substr(start, end - start);
}

static std::string gpaToLetter(double gpa) {
    if (gpa >= 3.7) return "A";
    if (gpa >= 3.3) return "A-";
    if (gpa >= 3.0) return "B+";
    if (gpa >= 2.7) return "B";
    if (gpa >= 2.0) return "C";
    if (gpa >= 1.0) return "D";
    return "F";
}

int findStudentIndexById(const std::vector<Student>& students, int id) {
    for (std::size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool addStudent(std::vector<Student>& students, const Student& entry) {
    Student clean = entry;
    clean.name = trimSpaces(clean.name);
    if (clean.name.empty()) return false;
    if (!isValidStudent(clean)) return false;
    if (findStudentIndexById(students, clean.id) != -1) return false;
    students.push_back(clean);
    return true;
}

void printStudentsTable(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No student records found.\n";
        return;
    }
    std::cout << std::left << std::setw(6) << "ID"
              << std::setw(22) << "Name"
              << std::right << std::setw(8) << "GPA"
              << std::setw(12) << "Attended"
              << std::setw(12) << "Rate(%)" << std::setw(7) << "Grade" << "\n";
    std::cout << std::string(67, '-') << "\n";
    for (const auto& s : students) {
        std::string ratio = std::to_string(s.classesAttended) + "/" + std::to_string(s.classesTotal);
        std::cout << std::left << std::setw(6) << s.id
                  << std::setw(22) << s.name.substr(0, 20)
                  << std::right << std::setw(8) << std::fixed << std::setprecision(2) << s.gpa
                  << std::setw(12) << ratio
                  << std::setw(11) << std::fixed << std::setprecision(1) << attendancePercent(s) << "%"
                   << std::setw(7) << gpaToLetter(s.gpa) << "\n";
    }
}

bool removeStudentById(std::vector<Student>& students, int id) {
    int idx = findStudentIndexById(students, id);
    if (idx < 0) return false;
    students.erase(students.begin() + idx);
    return true;
}

bool updateStudentGpa(std::vector<Student>& students, int id, double newGpa) {
    if (newGpa < 0.0 || newGpa > 4.0) return false;
    int idx = findStudentIndexById(students, id);
    if (idx < 0) return false;
    students[idx].gpa = newGpa;
    return true;
}

bool markAttendance(std::vector<Student>& students, int id, bool present) {
    int idx = findStudentIndexById(students, id);
    if (idx < 0) return false;
    Student& s = students[idx];
    if (s.classesTotal >= 500 || s.classesTotal < 0 || s.classesAttended < 0) return false;
    s.classesTotal += 1;
    if (present) s.classesAttended += 1;
    return true;
}

std::vector<Student> searchStudentsByName(const std::vector<Student>& students, const std::string& query) {
    std::vector<Student> out;
    std::string needle = lowerText(query);
    for (const auto& s : students) {
        if (lowerText(s.name).find(needle) != std::string::npos) {
            out.push_back(s);
        }
    }
    return out;
}

int nextAvailableId(const std::vector<Student>& students) {
    int maxId = 100;
    for (const auto& s : students) {
        if (s.id > maxId) maxId = s.id;
    }
    return maxId + 1;
}

std::vector<Student> filterByMinAttendance(const std::vector<Student>& students, double minPercent) {
    std::vector<Student> out;
    for (const auto& s : students) {
        if (attendancePercent(s) >= minPercent) out.push_back(s);
    }
    return out;
}

std::vector<Student> filterByHonorRoll(const std::vector<Student>& students, double minGpa) {
    std::vector<Student> out;
    for (const auto& s : students) {
        if (s.gpa >= minGpa) out.push_back(s);
    }
    return out;
}

void markBatchAttendance(std::vector<Student>& students, bool present) {
    for (auto& s : students) {
        if (s.classesTotal < 500) {
            s.classesTotal += 1;
            if (present) s.classesAttended += 1;
        }
    }
}

void printStudentDetail(const Student& student) {
    std::cout << "ID #" << student.id << " | " << student.name
              << " | GPA: " << std::fixed << std::setprecision(2) << student.gpa
              << " | Attendance: " << student.classesAttended << "/" << student.classesTotal
              << " (" << std::setprecision(1) << attendancePercent(student) << "%)\n";
}

void normalizeOrderById(std::vector<Student>& students) {
    std::stable_sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        return a.id < b.id;
    });
}
