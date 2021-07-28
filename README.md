# cpp-student-records

Beginner C++17 console application practicing structs, CSV file I/O, attendance logs, GPA calculations, and sorting algorithms.

## Student Record Fields
- `id`: positive integer identifier
- `name`: student full name
- `gpa`: grade point average in `[0.0, 4.0]`
- `classesAttended` / `classesTotal`: attendance counters

## Record Commands
- List all students in aligned table columns with letter grade equivalent
- Add, remove, search by name, update GPA, and mark single or batch attendance
- Filter honor roll (`GPA >= 3.5`) or minimum attendance threshold

## CSV Schema (`data/students.csv`)
`id,name,gpa,classes_attended,classes_total`
- Supports quoted names containing commas, CRLF line endings, and duplicate ID protection.

## Sorting & Statistics Practice
- Bubble sort by GPA descending (with early-exit swapped optimization)
- Selection sort by name ascending and attendance descending
- Insertion sort by ID ascending paired with binary search lookup
- Comparison/swap counters and GPA/attendance distribution histograms

## Build and CLI Flags
```bash
g++ -std=c++17 -Wall -Wextra -o records main.cpp records.cpp csv_io.cpp stats.cpp
./records
./records data/students.csv --summary
./records --self-test
```
