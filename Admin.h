#pragma once
#include "Head.h"
#include "Doctor.h"
#include <vector>

class Admin : public Head {
    std::vector<Doctor*> doctors;

public:
    Admin(const std::string& id, const std::string& password, bool hashed = false)
        : Head(id, password, hashed) {}

    const std::vector<Doctor*>& getDoctors() const { return doctors; }

    void addDoctor(Doctor* doctor);
    Doctor* viewDoctor(const std::string& lastName) const;
    void editDoctor(Doctor* doctor, const std::string& first, const std::string& last,
                    const std::string& specialization);
    void deleteDoctor(Doctor* doctor);
    void displayInfo() const override;
};
