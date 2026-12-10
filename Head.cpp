#include "Head.h"
#include <iostream>

void Head::displayInfo() const {
    std::cout << "Идентификатор пользователя: " << userID << '\n';
}
