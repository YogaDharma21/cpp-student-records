#ifndef CSV_IO_H
#define CSV_IO_H

#include <string>
#include <vector>
#include "student.h"

struct CsvLoadReport {
    std::vector<Student> students;
    int loadedRows = 0;
    int skippedRows = 0;
};

CsvLoadReport loadStudentsCsvWithReport(const std::string& path);
std::vector<Student> loadStudentsCsv(const std::string& path);
bool saveStudentsCsv(const std::string& path, const std::vector<Student>& students);
bool exportFilteredCsv(const std::string& path, const std::vector<Student>& students);
bool appendStudentCsv(const std::string& path, const Student& student);

#endif
