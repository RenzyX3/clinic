#pragma once
#include "User.h"

class Patient : public User {
public:
    Patient(const std::string& id, const std::string& password, const std::string& first,
            const std::string& last, const std::string& middle, bool hashed = false)
        : User(id, password, first, last, middle, hashed) {}

    void displayInfo() const override;
};
