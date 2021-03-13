#include "student.h"
#include <iostream>
#include <limits>
#include <string>

static void clearInputLine() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    int choice = -1;
    while (true) {
        std::cout << "\n=== Student Records Manager ===\n";
        std::cout << "1. List Students\n2. Add Student\n3. Search by Name\n"
                  << "4. Mark Attendance\n5. Update GPA\n6. Delete Student\n"
                  << "0. Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            clearInputLine();
            std::cout << "Invalid choice.\n";
            continue;
        }
        clearInputLine();
        if (choice == 0) break;
        std::cout << "Selected option " << choice << ".\n";
    }
    return 0;
}
