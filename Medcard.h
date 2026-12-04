#pragma once
#include "Zapis.h"
#include <vector>

class Medcard {
    std::string firstName, lastName, surname;
    std::vector<Zapis> records;

public:
    Medcard(const std::string& first, const std::string& last, const std::string& middle)
        : firstName(first), lastName(last), surname(middle) {}

    std::string getFirstName() const { return firstName; }

    std::string getLastName() const { return lastName; }

    std::string getSurname() const { return surname; }

    const std::vector<Zapis>& getRecords() const { return records; }

    void addZapis(const Zapis& record) { records.push_back(record); }

    void displayMedcard() const;
};
