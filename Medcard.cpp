#include "Medcard.h"
#include <iostream>

void Medcard::displayMedcard() const {
    std::cout << "Пациент: " << firstName << ' ' << lastName << ' ' << surname << "\nЗаписи:\n";
    for (const auto& record : records) {
        record.displayZapis();
        std::cout << "----------------\n";
    }
}
