#include "csv_io.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

static std::string trimCsvField(const std::string& raw) {
    std::size_t s = 0;
    while (s < raw.size() && std::isspace(static_cast<unsigned char>(raw[s]))) ++s;
    std::size_t e = raw.size();
    while (e > s && std::isspace(static_cast<unsigned char>(raw[e - 1]))) --e;
    return raw.substr(s, e - s);
}

static std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> cols;
    std::string field;
    bool inQuotes = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (ch == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                field.push_back('"');
                ++i;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (ch == ',' && !inQuotes) {
            cols.push_back(field);
            field.clear();
        } else {
            field.push_back(ch);
        }
    }
    cols.push_back(field);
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
            auto headerCols = splitCsvLine(line);
            if (headerCols.size() == 5 && headerCols[0] == "id") continue;
        }
        auto cols = splitCsvLine(line);
        if (cols.size() != 5) {
            report.skippedRows++;
            continue;
        }
        try {
            Student s;
            s.id = std::stoi(cols[0]);
            s.name = trimCsvField(cols[1]);
            s.gpa = std::stod(cols[2]);
            s.classesAttended = std::stoi(cols[3]);
            s.classesTotal = std::stoi(cols[4]);
            if (!isValidStudent(s)) {
            report.skippedRows++;
                continue;
            }
            bool duplicate = false;
            for (const auto& existing : report.students) {
                if (existing.id == s.id) { duplicate = true; break; }
            }
            if (duplicate) {
            report.skippedRows++;
                continue;
            }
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

bool exportFilteredCsv(const std::string& path, const std::vector<Student>& students) {
    return saveStudentsCsv(path, students);
}

bool appendStudentCsv(const std::string& path, const Student& student) {
    if (!isValidStudent(student)) return false;
    std::ifstream check(path);
    bool needHeader = !check.is_open() || check.peek() == std::ifstream::traits_type::eof();
    check.close();
    std::ofstream out(path, std::ios::app);
    if (!out.is_open()) return false;
    if (needHeader) {
        out << "id,name,gpa,classes_attended,classes_total\n";
    }
    out << student.id << "," << formatCsvName(student.name) << ","
        << std::fixed << std::setprecision(2) << student.gpa
        << "," << student.classesAttended << "," << student.classesTotal << "\n";
    return out.good();
}
