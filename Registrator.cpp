#include "Registrator.h"
#include <algorithm>

void Registrator::addPatient(Patient* patient) {
    patients.push_back(patient);
}

Patient* Registrator::viewPatient(const std::string& name) const {
    for (auto item : patients) {
        if (item->getLastName() == name) {
            return item;
        }
    }
    return nullptr;
}

void Registrator::editPatient(Patient* item, const std::string& first, const std::string& last,
                              const std::string& surname) {
    item->setFirstName(first);
    item->setLastName(last);
    item->setSurname(surname);
}

void Registrator::deletePatient(Patient* item) {
    patients.erase(std::remove(patients.begin(), patients.end(), item), patients.end());
}

void Registrator::displayInfo() const {
    Head::displayInfo();
}
