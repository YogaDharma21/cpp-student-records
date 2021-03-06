#include "student.h"
#include <iostream>
#include <limits>
#include <string>

int main() {
    int choice = -1;
    while (true) {
        std::cout << "\n=== Student Records Manager ===\n";
        std::cout << "1. List Students\n2. Add Student\n3. Search by Name\n"
                  << "4. Mark Attendance\n5. Update GPA\n6. Delete Student\n"
                  << "0. Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            break;
        }
        if (choice == 0) break;
        std::cout << "Selected option " << choice << ".\n";
    }
    return 0;
}
