#include "Ticket.h"
#include "Validation.h"
#include <iostream>
#include "Errors.h"
#include <tuple>

Ticket::Ticket(int n, int d, int m, int y, int h, int min, Doctor* doc, Patient* pat)
    : number(n), doctor(doc), patient(pat) {
    if (!doc || !pat || n <= 0) {
        throw Clinic::DataError("Некорректный талон.");
    }
    setDate(d, m, y);
    setTime(h, min);
}

void Ticket::setDate(int d, int m, int y) {
    if (!validDate(d, m, y)) {
        throw Clinic::DataError("Некорректная дата.");
    }
    day = d;
    month = m;
    year = y;
}

void Ticket::setTime(int h, int min) {
    if (!validTime(h, min)) {
        throw Clinic::DataError("Некорректное время.");
    }
    hour = h;
    minute = min;
}

void Ticket::displayTicket() const {
    displayTicket(std::cout);
}

void Ticket::displayTicket(std::ostream& out) const {
    out << "Талон №" << number << "\nДата: " << day << '/' << month << '/' << year << "\nВремя: " << hour
        << ':' << minute << "\nВрач: " << doctor->getLastName() << "\nПациент: " << patient->getLastName()
        << '\n';
}

bool operator<(const Ticket& left, const Ticket& right) {
    return std::tie(left.year, left.month, left.day, left.hour, left.minute, left.number) <
           std::tie(right.year, right.month, right.day, right.hour, right.minute, right.number);
}
