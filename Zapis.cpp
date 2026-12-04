#include "Zapis.h"
#include "Validation.h"
#include <iostream>
#include "Errors.h"

Zapis::Zapis(int d, int m, int y, int h, int min, Doctor* doc, const std::string& text)
    : day(d), month(m), year(y), hour(h), minute(min), doctor(doc), diagnosis(text) {
    if (!doc || !validDate(d, m, y) || !validTime(h, min) || text.empty()) {
        throw Clinic::DataError("Invalid date, time or diagnosis for zapis.");
    }
}

void Zapis::displayZapis() const {
    std::cout << "Date: " << day << '/' << month << '/' << year << "\nTime: " << hour << ':' << minute
              << "\nDoctor: " << doctor->getLastName() << "\nDiagnosis: " << diagnosis << '\n';
}
