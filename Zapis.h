#pragma once
#include "Doctor.h"

class Zapis {
    int day, month, year, hour, minute;
    Doctor* doctor;
    std::string diagnosis;

public:
    Zapis(int day, int month, int year, int hour, int minute, Doctor* doctor, const std::string& diagnosis);

    int getDay() const { return day; }

    int getMonth() const { return month; }

    int getYear() const { return year; }

    int getHour() const { return hour; }

    int getMinute() const { return minute; }

    Doctor* getDoctor() const { return doctor; }

    std::string getDiagnosis() const { return diagnosis; }

    void displayZapis() const;
};
