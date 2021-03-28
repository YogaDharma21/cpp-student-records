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

int findStudentIndexById(const std::vector<Student>& students, int id) {
    for (std::size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool addStudent(std::vector<Student>& students, const Student& entry) {
    const Student& clean = entry;
    if (!isValidStudent(clean)) return false;
    if (findStudentIndexById(students, clean.id) != -1) return false;
    students.push_back(clean);
    return true;
}
