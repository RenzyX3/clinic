#pragma once
#include "Doctor.h"
#include "Patient.h"
#include <ostream>

class Ticket {
    int number, day, month, year, hour, minute;
    Doctor* doctor;
    Patient* patient;

public:
    Ticket(int number, int day, int month, int year, int hour, int minute, Doctor* doctor, Patient* patient);

    int getNumber() const { return number; }

    int getDay() const { return day; }

    int getMonth() const { return month; }

    int getYear() const { return year; }

    int getHour() const { return hour; }

    int getMinute() const { return minute; }

    Doctor* getDoctor() const { return doctor; }

    Patient* getPatient() const { return patient; }

    void setDate(int day, int month, int year);
    void setTime(int hour, int minute);
    void displayTicket() const;
    void displayTicket(std::ostream& out) const;
    friend bool operator<(const Ticket& left, const Ticket& right);
};
