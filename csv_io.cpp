#include "csv_io.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

static std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> cols;
    std::istringstream iss(line);
    std::string part;
    while (std::getline(iss, part, ',')) {
        cols.push_back(part);
    }
    return cols;
}

std::vector<Student> loadStudentsCsv(const std::string& path) {
    std::vector<Student> out;
    (void)path;
    return out;
}

bool saveStudentsCsv(const std::string& path, const std::vector<Student>& students) {
    (void)path;
    (void)students;
    return false;
}
