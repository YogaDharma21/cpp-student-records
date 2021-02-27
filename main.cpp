#include <iostream>
#include "student.h"

int main() {
    Student s{1, "Sample Student", 3.5, 9, 10};
    std::cout << "Student Records Manager: " << s.name << "\n";
    return 0;
}
