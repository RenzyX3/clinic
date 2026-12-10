#include "Zapis.h"
#include "Validation.h"
#include <iostream>
#include "Errors.h"

Zapis::Zapis(int d, int m, int y, int h, int min, Doctor* doc, const std::string& text)
    : day(d), month(m), year(y), hour(h), minute(min), doctor(doc), diagnosis(text) {
    if (!doc || !validDate(d, m, y) || !validTime(h, min) || text.empty()) {
        throw Clinic::DataError("Некорректная дата, время или диагноз для медицинской записи.");
    }
}

void Zapis::displayZapis() const {
    std::cout << "Дата: " << day << '/' << month << '/' << year << "\nВремя: " << hour << ':' << minute
              << "\nВрач: " << doctor->getLastName() << "\nДиагноз: " << diagnosis << '\n';
}
