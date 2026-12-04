#pragma once
#include "User.h"

class Doctor : public User {
    std::string specialization;

public:
    Doctor(const std::string& id, const std::string& password, const std::string& first,
           const std::string& last, const std::string& specialty, bool hashed = false)
        : User(id, password, first, last, "", hashed), specialization(specialty) {}

    std::string getSpecialization() const { return specialization; }

    void setSpecialization(const std::string& value) { specialization = value; }

    void displayInfo() const override;
};
