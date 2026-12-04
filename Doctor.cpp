#include "Doctor.h"
#include <iostream>

void Doctor::displayInfo() const {
    User::displayInfo();
    std::cout << "Specialization: " << specialization << '\n';
}
