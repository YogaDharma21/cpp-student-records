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
    if (s.classesTotal <= 0) return 0.0;
    return (static_cast<double>(s.classesAttended) * 100.0) / s.classesTotal;
}

#endif
