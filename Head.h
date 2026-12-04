#pragma once
#include "Person.h"

class Head : public Person {
public:
    Head(const std::string& id, const std::string& password, bool hashed = false)
        : Person(id, password, hashed) {}

    void displayInfo() const override;
};
