#include "User.h"
#include <iostream>

void User::displayInfo() const {
    std::cout << "Идентификатор пользователя: " << userID << "\nФИО: " << firstName << ' ' << lastName << ' ' << surname
              << '\n';
}
