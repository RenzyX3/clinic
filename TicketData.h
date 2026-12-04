#pragma once
#include "Ticket.h"
#include "Validation.h"
#include <istream>
#include <ostream>
#include <string>

namespace Clinic {
class TicketData {
    int number = 0, day = 0, month = 0, year = 0, hour = 0, minute = 0;
    std::string doctorID, patientID;

public:
    TicketData() = default;

    explicit TicketData(const Ticket& ticket)
        : number(ticket.getNumber()), day(ticket.getDay()), month(ticket.getMonth()), year(ticket.getYear()),
          hour(ticket.getHour()), minute(ticket.getMinute()), doctorID(ticket.getDoctor()->getUserID()),
          patientID(ticket.getPatient()->getUserID()) {}

    int getNumber() const { return number; }

    const std::string& getDoctorID() const { return doctorID; }

    const std::string& getPatientID() const { return patientID; }

    Ticket toTicket(Doctor* doctor, Patient* patient) const {
        return Ticket(number, day, month, year, hour, minute, doctor, patient);
    }

    friend std::ostream& operator<<(std::ostream& out, const TicketData& data) {
        return out << data.number << ' ' << data.day << ' ' << data.month << ' ' << data.year << ' '
                   << data.hour << ' ' << data.minute << ' ' << data.doctorID << ' ' << data.patientID;
    }

    friend std::istream& operator>>(std::istream& in, TicketData& data) {
        TicketData value;
        if (in >> value.number >> value.day >> value.month >> value.year >> value.hour >> value.minute >>
            value.doctorID >> value.patientID) {
            if (value.number <= 0 || !validDate(value.day, value.month, value.year) ||
                !validTime(value.hour, value.minute)) {
                in.setstate(std::ios::failbit);
            } else {
                data = value;
            }
        }
        return in;
    }
};
} 
