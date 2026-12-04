#pragma once
#include <string>
#include "MD5.h"

class Person {
protected:
    std::string userID, passwordHash;

public:
    Person(const std::string& id, const std::string& password, bool hashed = false)
        : userID(id), passwordHash(hashed ? password : md5(password)) {}

    virtual ~Person() = default;

    std::string getUserID() const { return userID; }

    std::string getPasswordHash() const { return passwordHash; }

    static std::string hashPassword(const std::string& password) { return md5(password); }

    void setPassword(const std::string& password) { passwordHash = hashPassword(password); }

    bool verifyPassword(const std::string& password) const { return passwordHash == hashPassword(password); }

    virtual void displayInfo() const = 0;
};
