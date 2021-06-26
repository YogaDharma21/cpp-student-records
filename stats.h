#ifndef STATS_H
#define STATS_H

#include <vector>
#include "student.h"

struct ClassStats {
    double avgGpa = 0.0;
    double avgAttendance = 0.0;
    double minGpa = 0.0;
    double maxGpa = 0.0;
    double medianGpa = 0.0;
};

struct SortStepMetrics {
    int comparisons = 0;
    int swaps = 0;
};

struct GpaBrackets {
    int countA = 0;
    int countB = 0;
    int countC = 0;
    int countD = 0;
    int countF = 0;
};

struct AttendanceBuckets {
    int below75 = 0;
    int mid75to89 = 0;
    int high90plus = 0;
};

double averageGpa(const std::vector<Student>& students);
double averageAttendance(const std::vector<Student>& students);
double minGpa(const std::vector<Student>& students);
double maxGpa(const std::vector<Student>& students);
double medianGpa(std::vector<Student> students);
ClassStats computeClassStats(const std::vector<Student>& students);
SortStepMetrics bubbleSortByGpaDescending(std::vector<Student>& students);
SortStepMetrics selectionSortByNameAscending(std::vector<Student>& students);
void selectionSortByAttendanceDescending(std::vector<Student>& students);
void insertionSortByIdAscending(std::vector<Student>& students);
int binarySearchById(const std::vector<Student>& sortedById, int targetId);
GpaBrackets computeGpaBrackets(const std::vector<Student>& students);
std::vector<Student> findAtRiskStudents(const std::vector<Student>& students);
void printSortComparison(const std::vector<Student>& students);
AttendanceBuckets computeAttendanceBuckets(const std::vector<Student>& students);
void printClassReport(const std::vector<Student>& students);

#endif
