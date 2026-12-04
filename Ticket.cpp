#include "Ticket.h"
#include "Validation.h"
#include <iostream>
#include "Errors.h"
#include <tuple>

Ticket::Ticket(int n, int d, int m, int y, int h, int min, Doctor* doc, Patient* pat)
    : number(n), doctor(doc), patient(pat) {
    if (!doc || !pat || n <= 0) {
        throw Clinic::DataError("Invalid ticket.");
    }
    setDate(d, m, y);
    setTime(h, min);
}

void Ticket::setDate(int d, int m, int y) {
    if (!validDate(d, m, y)) {
        throw Clinic::DataError("Invalid date.");
    }
    day = d;
    month = m;
    year = y;
}

void Ticket::setTime(int h, int min) {
    if (!validTime(h, min)) {
        throw Clinic::DataError("Invalid time.");
    }
    hour = h;
    minute = min;
}

void Ticket::displayTicket() const {
    displayTicket(std::cout);
}

void Ticket::displayTicket(std::ostream& out) const {
    out << "Ticket #" << number << "\nDate: " << day << '/' << month << '/' << year << "\nTime: " << hour
        << ':' << minute << "\nDoctor: " << doctor->getLastName() << "\nPatient: " << patient->getLastName()
        << '\n';
}

bool operator<(const Ticket& left, const Ticket& right) {
    return std::tie(left.year, left.month, left.day, left.hour, left.minute, left.number) <
           std::tie(right.year, right.month, right.day, right.hour, right.minute, right.number);
}
