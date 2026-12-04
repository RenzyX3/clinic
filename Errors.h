#pragma once
#include <stdexcept>
#include <string>
namespace Clinic {
class DataError : public std::runtime_error {
public:
    explicit DataError(const std::string& message) : std::runtime_error(message) {}
};
class FileError : public DataError {
public:
    explicit FileError(const std::string& message) : DataError(message) {}
};
class InputError : public DataError {
public:
    explicit InputError(const std::string& message) : DataError(message) {}
};
}
