#ifndef STUDENT_H
#define STUDENT_H

#include <string>

struct Student {
    int id = 0;
    std::string name;
    double gpa = 0.0;
    int classesAttended = 0;
    int classesTotal = 0;
};

inline double attendancePercent(const Student& s) {
    if (s.classesTotal <= 0 || s.classesAttended < 0) {
        return 0.0;
    }
    double pct = (static_cast<double>(s.classesAttended) * 100.0) / s.classesTotal;
    return pct > 100.0 ? 100.0 : pct;
}

inline bool isValidStudent(const Student& s) {
    if (s.id <= 0 || s.name.empty()) return false;
    if (s.gpa < 0.0 || s.gpa > 4.0) return false;
    if (s.classesTotal < 0 || s.classesAttended < 0) return false;
    if (s.classesAttended > s.classesTotal) return false;
    return true;
}

#endif
