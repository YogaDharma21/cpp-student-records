#include "stats.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <utility>

double averageGpa(const std::vector<Student>& students) {
    if (students.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& s : students) {
        sum += s.gpa;
    }
    return sum / static_cast<double>(students.size());
}

double averageAttendance(const std::vector<Student>& students) {
    if (students.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& s : students) {
        sum += attendancePercent(s);
    }
    return sum / static_cast<double>(students.size());
}
