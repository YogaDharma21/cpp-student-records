#ifndef RECORDS_H
#define RECORDS_H

#include <string>
#include <vector>
#include "student.h"

int findStudentIndexById(const std::vector<Student>& students, int id);
bool addStudent(std::vector<Student>& students, const Student& entry);
void printStudentsTable(const std::vector<Student>& students);
bool removeStudentById(std::vector<Student>& students, int id);
bool updateStudentGpa(std::vector<Student>& students, int id, double newGpa);
bool markAttendance(std::vector<Student>& students, int id, bool present);
std::vector<Student> searchStudentsByName(const std::vector<Student>& students, const std::string& query);
int nextAvailableId(const std::vector<Student>& students);
std::vector<Student> filterByMinAttendance(const std::vector<Student>& students, double minPercent);
std::vector<Student> filterByHonorRoll(const std::vector<Student>& students, double minGpa = 3.5);
void markBatchAttendance(std::vector<Student>& students, bool present);
void printStudentDetail(const Student& student);
void normalizeOrderById(std::vector<Student>& students);

#endif
