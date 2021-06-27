#include "stats.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <utility>

static void swapStudents(Student& a, Student& b) {
    std::swap(a, b);
}

static std::string toLowerString(const std::string& raw) {
    std::string out = raw;
    for (char& ch : out) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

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

double minGpa(const std::vector<Student>& students) {
    if (students.empty()) return 0.0;
    double best = students[0].gpa;
    for (const auto& s : students) best = std::min(best, s.gpa);
    return best;
}

double maxGpa(const std::vector<Student>& students) {
    if (students.empty()) return 0.0;
    double best = students[0].gpa;
    for (const auto& s : students) best = std::max(best, s.gpa);
    return best;
}

double medianGpa(std::vector<Student> students) {
    if (students.empty()) return 0.0;
    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        return a.gpa < b.gpa;
    });
    std::size_t n = students.size();
    if (n % 2 == 0) {
        return (students[n / 2 - 1].gpa + students[n / 2].gpa) / 2.0;
    }
    return students[n / 2].gpa;
}

ClassStats computeClassStats(const std::vector<Student>& students) {
    ClassStats stats;
    stats.avgGpa = averageGpa(students);
    stats.avgAttendance = averageAttendance(students);
    stats.minGpa = minGpa(students);
    stats.maxGpa = maxGpa(students);
    stats.medianGpa = medianGpa(students);
    return stats;
}

SortStepMetrics bubbleSortByGpaDescending(std::vector<Student>& students) {
    SortStepMetrics metrics;
    if (students.size() < 2) return metrics;
    for (std::size_t i = 0; i + 1 < students.size(); ++i) {
        bool swapped = false;
        for (std::size_t j = 0; j + 1 < students.size() - i; ++j) {
            metrics.comparisons++;
            if (students[j].gpa < students[j + 1].gpa || (students[j].gpa == students[j + 1].gpa && students[j].id > students[j + 1].id)) {
                swapStudents(students[j], students[j + 1]);
                metrics.swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return metrics;
}

SortStepMetrics selectionSortByNameAscending(std::vector<Student>& students) {
    SortStepMetrics metrics;
    for (std::size_t i = 0; i + 1 < students.size(); ++i) {
        std::size_t minIdx = i;
        for (std::size_t j = i + 1; j < students.size(); ++j) {
            metrics.comparisons++;
            if (toLowerString(students[j].name) < toLowerString(students[minIdx].name)) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapStudents(students[i], students[minIdx]);
            metrics.swaps++;
        }
    }
    return metrics;
}

void selectionSortByAttendanceDescending(std::vector<Student>& students) {
    for (std::size_t i = 0; i + 1 < students.size(); ++i) {
        std::size_t bestIdx = i;
        for (std::size_t j = i + 1; j < students.size(); ++j) {
            double pctJ = attendancePercent(students[j]);
            double pctBest = attendancePercent(students[bestIdx]);
            if (pctJ > pctBest || (pctJ == pctBest && students[j].id < students[bestIdx].id)) {
                bestIdx = j;
            }
        }
        if (bestIdx != i) {
            swapStudents(students[i], students[bestIdx]);
        }
    }
}

void insertionSortByIdAscending(std::vector<Student>& students) {
    for (std::size_t i = 1; i < students.size(); ++i) {
        Student key = students[i];
        std::size_t j = i;
        while (j > 0 && students[j - 1].id > key.id) {
            students[j] = students[j - 1];
            --j;
        }
        students[j] = key;
    }
}

int binarySearchById(const std::vector<Student>& sortedById, int targetId) {
    if (sortedById.empty()) return -1;
    std::size_t left = 0;
    std::size_t right = sortedById.size() - 1;
    while (left <= right) {
        std::size_t mid = left + (right - left) / 2;
        if (sortedById[mid].id == targetId) return static_cast<int>(mid);
        if (sortedById[mid].id < targetId) {
            left = mid + 1;
        } else {
            if (mid == 0) break;
            right = mid - 1;
        }
    }
    return -1;
}

GpaBrackets computeGpaBrackets(const std::vector<Student>& students) {
    GpaBrackets b;
    for (const auto& s : students) {
        if (s.gpa >= 3.5) b.countA++;
        else if (s.gpa >= 3.0) b.countB++;
        else if (s.gpa >= 2.0) b.countC++;
        else if (s.gpa >= 1.0) b.countD++;
        else b.countF++;
    }
    return b;
}

std::vector<Student> findAtRiskStudents(const std::vector<Student>& students) {
    std::vector<Student> flagged;
    for (const auto& s : students) {
        if (s.gpa < 2.0 || (s.classesTotal > 0 && attendancePercent(s) < 75.0)) {
            flagged.push_back(s);
        }
    }
    return flagged;
}

void printSortComparison(const std::vector<Student>& students) {
    auto copyGpa = students;
    auto copyName = students;
    SortStepMetrics m1 = bubbleSortByGpaDescending(copyGpa);
    SortStepMetrics m2 = selectionSortByNameAscending(copyName);
    std::cout << "Bubble sort (GPA): " << m1.comparisons << " comparisons, " << m1.swaps << " swaps\n";
    std::cout << "Selection sort (Name): " << m2.comparisons << " comparisons, " << m2.swaps << " swaps\n";
}

AttendanceBuckets computeAttendanceBuckets(const std::vector<Student>& students) {
    AttendanceBuckets b;
    for (const auto& s : students) {
        double pct = attendancePercent(s);
        if (pct < 75.0) b.below75++;
        else if (pct < 90.0) b.mid75to89++;
        else b.high90plus++;
    }
    return b;
}

void printClassReport(const std::vector<Student>& students) {
    ClassStats st = computeClassStats(students);
    GpaBrackets br = computeGpaBrackets(students);
    AttendanceBuckets ab = computeAttendanceBuckets(students);
    auto risk = findAtRiskStudents(students);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n--- Class Report (" << students.size() << " students) ---\n";
    std::cout << "Avg GPA: " << st.avgGpa << " | Median: " << st.medianGpa
              << " | Min/Max: " << st.minGpa << "/" << st.maxGpa << "\n";
    std::cout << "Avg Attendance: " << std::setprecision(1) << st.avgAttendance << "%\n";
    std::cout << "GPA Tiers [A/B/C/D/F]: " << br.countA << "/" << br.countB
              << "/" << br.countC << "/" << br.countD << "/" << br.countF << "\n";
    std::cout << "Attendance [<75 / 75-89 / >=90]: " << ab.below75
              << " / " << ab.mid75to89 << " / " << ab.high90plus << "\n";
    std::cout << "At-risk count: " << risk.size() << "\n";
}
