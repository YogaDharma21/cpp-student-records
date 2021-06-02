#ifndef STATS_H
#define STATS_H

#include <vector>
#include "student.h"

struct ClassStats {
    double avgGpa = 0.0;
    double avgAttendance = 0.0;
};

double averageGpa(const std::vector<Student>& students);
double averageAttendance(const std::vector<Student>& students);

#endif
