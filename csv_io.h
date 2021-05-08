#ifndef CSV_IO_H
#define CSV_IO_H

#include <string>
#include <vector>
#include "student.h"

std::vector<Student> loadStudentsCsv(const std::string& path);
bool saveStudentsCsv(const std::string& path, const std::vector<Student>& students);

#endif
