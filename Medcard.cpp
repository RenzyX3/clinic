#include "Medcard.h"
#include <iostream>

void Medcard::displayMedcard() const {
    std::cout << "Patient: " << firstName << ' ' << lastName << ' ' << surname << "\nRecords:\n";
    for (const auto& record : records) {
        record.displayZapis();
        std::cout << "----------------\n";
    }
}
