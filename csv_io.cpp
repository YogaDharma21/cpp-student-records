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

static std::string formatCsvName(const std::string& name) {
    if (name.find(',') == std::string::npos && name.find('"') == std::string::npos) {
        return name;
    }
    std::string quoted = "\"";
    for (char ch : name) {
        if (ch == '"') quoted += '"';
        quoted.push_back(ch);
    }
    quoted.push_back('"');
    return quoted;
}

CsvLoadReport loadStudentsCsvWithReport(const std::string& path) {
    CsvLoadReport report;
    std::ifstream in(path);
    if (!in.is_open()) {
        return report;
    }
    std::string line;
    bool checkedHeader = false;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;
        if (!checkedHeader) {
            checkedHeader = true;
            if (line.rfind("id,", 0) == 0) continue;
        }
        auto cols = splitCsvLine(line);
        if (cols.size() != 5) {
            report.skippedRows++;
            continue;
        }
        try {
            Student s;
            s.id = std::stoi(cols[0]);
            s.name = cols[1];
            s.gpa = std::stod(cols[2]);
            s.classesAttended = std::stoi(cols[3]);
            s.classesTotal = std::stoi(cols[4]);
            report.students.push_back(s);
            report.loadedRows++;
        } catch (const std::exception&) {
            report.skippedRows++;
        }
    }
    return report;
}

std::vector<Student> loadStudentsCsv(const std::string& path) {
    return loadStudentsCsvWithReport(path).students;
}

bool saveStudentsCsv(const std::string& path, const std::vector<Student>& students) {
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open()) return false;
    out << "id,name,gpa,classes_attended,classes_total\n";
    for (const auto& s : students) {
        out << s.id << "," << formatCsvName(s.name) << "," << std::fixed << std::setprecision(2) << s.gpa
            << "," << s.classesAttended << "," << s.classesTotal << "\n";
    }
    return out.good();
}
