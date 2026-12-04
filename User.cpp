#include "User.h"
#include <iostream>

void User::displayInfo() const {
    std::cout << "User ID: " << userID << "\nName: " << firstName << ' ' << lastName << ' ' << surname
              << '\n';
}
