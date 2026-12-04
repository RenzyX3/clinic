#pragma once
#include "Head.h"
#include "Patient.h"
#include <vector>

class Registrator : public Head {
    std::vector<Patient*> patients;

public:
    Registrator(const std::string& id, const std::string& password, bool hashed = false)
        : Head(id, password, hashed) {}

    void addPatient(Patient* patient);
    Patient* viewPatient(const std::string& lastName) const;
    void editPatient(Patient* patient, const std::string& first, const std::string& last,
                     const std::string& surname);
    void deletePatient(Patient* patient);
    void displayInfo() const override;
};
