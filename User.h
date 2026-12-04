#pragma once
#include "Person.h"

class User : public Person {
protected:
    std::string firstName, lastName, surname;

public:
    User(const std::string& id, const std::string& password, const std::string& first,
         const std::string& last, const std::string& middle, bool hashed = false)
        : Person(id, password, hashed), firstName(first), lastName(last), surname(middle) {}

    std::string getFirstName() const { return firstName; }

    std::string getLastName() const { return lastName; }

    std::string getSurname() const { return surname; }

    void setFirstName(const std::string& value) { firstName = value; }

    void setLastName(const std::string& value) { lastName = value; }

    void setSurname(const std::string& value) { surname = value; }

    void displayInfo() const override;
};
