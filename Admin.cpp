#include "Admin.h"
#include <algorithm>

void Admin::addDoctor(Doctor* doctor) {
    doctors.push_back(doctor);
}

Doctor* Admin::viewDoctor(const std::string& name) const {
    for (auto item : doctors) {
        if (item->getLastName() == name) {
            return item;
        }
    }
    return nullptr;
}

void Admin::editDoctor(Doctor* item, const std::string& first, const std::string& last,
                       const std::string& specialization) {
    item->setFirstName(first);
    item->setLastName(last);
    item->setSpecialization(specialization);
}

void Admin::deleteDoctor(Doctor* item) {
    doctors.erase(std::remove(doctors.begin(), doctors.end(), item), doctors.end());
}

void Admin::displayInfo() const {
    Head::displayInfo();
}
