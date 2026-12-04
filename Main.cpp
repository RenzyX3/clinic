#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <filesystem>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>

#include "Admin.h"
#include "Registrator.h"
#include "Doctor.h"
#include "Patient.h"
#include "Ticket.h"
#include "Medcard.h"
#include "MD5.h"
#include "ApplicationState.h"
#include "TicketData.h"
#include "Errors.h"

void clearInput();
std::string generateID();
int getInteger();

void saveDoctorsToFile(const std::vector<Doctor*>& doctors);
std::vector<Doctor*> loadDoctorsFromFile();

void savePatientsToFile(const std::vector<Patient*>& patients);
std::vector<Patient*> loadPatientsFromFile();

void saveTicketsToFile(const std::vector<Ticket>& tickets);
std::vector<Ticket> loadTicketsFromFile(const std::vector<Doctor*>& doctors,
                                        const std::vector<Patient*>& patients);

void adminMenu(Admin* admin, std::vector<Doctor*>& doctors, std::vector<Person*>& users);

void registratorMenu(Registrator* registrator, std::vector<Ticket>& tickets, std::vector<Doctor*>& doctors,
                     std::vector<Patient*>& patients, std::vector<Person*>& users);

void doctorMenu(Doctor* doctor,

                const std::vector<Ticket>& tickets, std::vector<Medcard>& medcards);

void patientMenu(Patient* patient, const std::vector<Ticket>& tickets, const std::vector<Medcard>& medcards);

int loadCurrentID();
void saveCurrentID(int id);
int extractNumericID(const std::string& id);

void displayRoleSelectionMenu();
Person* login(const std::string& role, const std::vector<Person*>& users);

void loadMedcards(std::vector<Medcard>& medcards, const std::vector<Doctor*>& doctors);
void saveMedcards(const std::vector<Medcard>& medcards);
std::vector<Ticket>* allTickets = nullptr;
std::vector<Doctor*>* allDoctors = nullptr;
std::vector<Patient*>* allPatients = nullptr;
std::vector<Medcard>* allMedcards = nullptr;

int& currentID = Clinic::ApplicationState::nextUserID;

bool fileExists(const std::string& filename);

void createTicket(std::vector<Ticket>& tickets, const std::vector<Doctor*>& doctors,
                  const std::vector<Patient*>& patients);

void conductAppointment(Doctor* doctor, const std::vector<Ticket>& tickets, std::vector<Medcard>& medcards);

// main

bool isConsole() {
#ifdef _WIN32
    DWORD mode;
    return GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode) &&
           GetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), &mode);
#else
    return isatty(STDIN_FILENO) && isatty(STDOUT_FILENO);
#endif
}

void clearConsole() {
    if (!isConsole()) {
        return;
    }
    std::cout.flush();
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(output, &info)) {
        return;
    }
    COORD start = {0, 0};
    DWORD written, size = DWORD(info.dwSize.X) * DWORD(info.dwSize.Y);
    FillConsoleOutputCharacterW(output, L' ', size, start, &written);
    FillConsoleOutputAttribute(output, info.wAttributes, size, start, &written);
    SetConsoleCursorPosition(output, start);
#else
    std::cout << "\033[2J\033[3J\033[H" << std::flush;
#endif
}

void waitForEnter() {
    if (!isConsole() || !std::cin) {
        return;
    }
    std::cout << "\nPress Enter to return to the menu..." << std::flush;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int runProgram() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    wchar_t path[32768]{};
    GetModuleFileNameW(nullptr, path, 32768);
    std::filesystem::current_path(std::filesystem::path(path).parent_path());
#elif defined(__APPLE__)
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    std::vector<char> path(size);
    if (_NSGetExecutablePath(path.data(), &size) != 0) {
        throw Clinic::FileError("Cannot locate executable.");
    }
    std::filesystem::current_path(std::filesystem::canonical(path.data()).parent_path());
#endif
    currentID = loadCurrentID();
    std::vector<Person*> users;

    // файлы
    std::vector<Doctor*> doctors = loadDoctorsFromFile();
    std::vector<Patient*> patients = loadPatientsFromFile();
    std::vector<Ticket> tickets = loadTicketsFromFile(doctors, patients);
    std::vector<Medcard> medcards;

    // обновление айди
    for (const auto& doctor : doctors) {
        currentID = std::max(currentID, extractNumericID(doctor->getUserID()) + 1);
    }

    for (const auto& patient : patients) {
        currentID = std::max(currentID, extractNumericID(patient->getUserID()) + 1);
    }

    // созд медкарт
    for (auto patient : patients) {
        medcards.emplace_back(patient->getFirstName(), patient->getLastName(), patient->getSurname());
    }

    loadMedcards(medcards, doctors);
    allTickets = &tickets;
    allDoctors = &doctors;
    allPatients = &patients;
    allMedcards = &medcards;

    // ВСТРОЕННЫЕ ПОЛЬЗОВАТЕЛИ
    Admin* admin = Clinic::ApplicationState::instance().users.create<Admin>("0001", md5("ad"), true);
    Registrator* registrator =
        Clinic::ApplicationState::instance().users.create<Registrator>("0002", md5("reg"), true);

    for (auto doctor : doctors) {
        admin->addDoctor(doctor);
    }
    for (auto patient : patients) {
        registrator->addPatient(patient);
    }
    users.push_back(admin);
    users.push_back(registrator);

    for (auto doctor : doctors) {
        users.push_back(doctor);
    }

    for (auto patient : patients) {
        users.push_back(patient);
    }

    while (true) {
        clearConsole();
        displayRoleSelectionMenu();
        int roleChoice = 5;
        if (std::cin.peek() != std::char_traits<char>::eof()) {
            roleChoice = getInteger();
        }
        clearInput();

        std::string role;

        switch (roleChoice) {
            case 1:
                role = "admin";
                break;
            case 2:
                role = "registrator";
                break;
            case 3:
                role = "doctor";
                break;
            case 4:
                role = "patient";
                break;

            case 5:
                std::cout << "Exiting the system.\n";
                saveDoctorsToFile(doctors);
                savePatientsToFile(patients);
                saveTicketsToFile(tickets);
                saveCurrentID(currentID);
                saveMedcards(medcards);
                for (auto user : users) {
                    Clinic::ApplicationState::instance().users.remove(user);
                }
                return 0;
            default:
                std::cout << "Invalid choice. Try again.\n";
                waitForEnter();
                continue;
        }

        try {
            Person* currentUser = login(role, users);
            if (!currentUser) {
                std::cout << "Login failed. Try again.\n";
                waitForEnter();
                continue;
            }

            // выбор меню исходя из роли
            if (auto* adminPtr = dynamic_cast<Admin*>(currentUser)) {
                adminMenu(adminPtr, doctors, users);
            } else if (auto* regPtr = dynamic_cast<Registrator*>(currentUser)) {
                registratorMenu(regPtr, tickets, doctors, patients, users);
            } else if (auto* docPtr = dynamic_cast<Doctor*>(currentUser)) {
                doctorMenu(docPtr, tickets, medcards);
            } else if (auto* patPtr = dynamic_cast<Patient*>(currentUser)) {
                patientMenu(patPtr, tickets, medcards);
            }
        } catch (const std::exception& error) {
            if (!std::cin) {
                break;
            }
            std::cout << error.what() << '\n';
            waitForEnter();
        }
    }
    saveCurrentID(currentID);
    for (auto user : users) {
        Clinic::ApplicationState::instance().users.remove(user);
    }

    return 0;
}

// утилиты

void clearInput() {
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please try again.\n";
    }
}

std::string generateID() {
    std::ostringstream oss;
    oss << std::setw(4) << std::setfill('0') << currentID++;
    return oss.str();
}

int getInteger() {
    std::string number;
    while (std::cin >> number) {
        try {
            if (number.empty() || number.find_first_not_of("0123456789") != std::string::npos) {
                throw std::invalid_argument("number");
            }
            return std::stoi(number);
        } catch (const std::exception&) {
            std::cout << "This is not an integer. Please enter again: ";
        }
    }
    throw Clinic::InputError("Input closed.");
}

bool fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

// файлы докторов

void saveDoctorsToFile(const std::vector<Doctor*>& doctors) {
    std::ofstream file("doctors.txt");
    if (!file.is_open()) {
        throw Clinic::FileError("Error opening file for saving doctors.");
    }

    for (const auto& doctor : doctors) {
        file << doctor->getUserID() << " " << doctor->getPasswordHash() << " " << doctor->getFirstName()
             << " " << doctor->getLastName() << " " << doctor->getSpecialization() << "\n";
    }

    file.flush();
    if (!file) {
        throw Clinic::FileError("Error saving doctors.txt.");
    }
    file.close();
    if (!file) {
        throw Clinic::FileError("Error saving doctors.txt.");
    }
}

#include "Validation.h"

std::string readText(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    if (!(std::cin >> value)) {
        throw Clinic::InputError("Input closed.");
    }
    return value;
}

void checkOutput(std::ofstream& file) {
    file.flush();
    file.close();
    if (!file) {
        throw Clinic::FileError("Error saving file.");
    }
}

void checkInput(std::ifstream& file, const std::string& filename) {
    if (!file.is_open() && std::filesystem::exists(filename)) {
        throw Clinic::FileError("Error opening " + filename + ".");
    }
    file.exceptions(std::ios::badbit);
}

int loadCurrentID() {
    int id = 3;
    std::ifstream file("id.txt");
    checkInput(file, "id.txt");
    if (file && (!(file >> id) || id < 3)) {
        throw Clinic::DataError("Invalid id.txt.");
    }
    return id;
}

void saveCurrentID(int id) {
    std::ofstream file("id.txt");
    file << id;
    checkOutput(file);
}

int extractNumericID(const std::string& id) {
    std::size_t end = 0;
    int result = std::stoi(id, &end);
    if (end != id.size()) {
        throw Clinic::DataError("Invalid user ID.");
    }
    return result;
}

std::vector<Doctor*> loadDoctorsFromFile() {
    std::vector<Doctor*> result;
    std::ifstream file("doctors.txt");
    checkInput(file, "doctors.txt");
    std::string line, id, hash, first, last, specialty;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream row(line);
        if (!(row >> id >> hash >> first >> last >> specialty) || (row >> std::ws, !row.eof())) {
            throw Clinic::DataError("Invalid doctors.txt.");
        }
        for (auto item : result) {
            if (item->getUserID() == id) {
                throw Clinic::DataError("Duplicate doctor ID.");
            }
        }
        result.push_back(Clinic::ApplicationState::instance().users.create<Doctor>(id, hash, first, last,
                                                                                   specialty, true));
    }
    return result;
}

void savePatientsToFile(const std::vector<Patient*>& patients) {
    std::ofstream file("patients.txt");
    for (auto p : patients) {
        file << p->getUserID() << ' ' << p->getPasswordHash() << ' ' << p->getFirstName() << ' '
             << p->getLastName() << ' ' << p->getSurname() << '\n';
    }
    checkOutput(file);
}

std::vector<Patient*> loadPatientsFromFile() {
    std::vector<Patient*> result;
    std::ifstream file("patients.txt");
    checkInput(file, "patients.txt");
    std::string line, id, hash, first, last, middle;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream row(line);
        if (!(row >> id >> hash >> first >> last >> middle) || (row >> std::ws, !row.eof())) {
            throw Clinic::DataError("Invalid patients.txt.");
        }
        for (auto item : result) {
            if (item->getUserID() == id) {
                throw Clinic::DataError("Duplicate patient ID.");
            }
        }
        result.push_back(
            Clinic::ApplicationState::instance().users.create<Patient>(id, hash, first, last, middle, true));
    }
    return result;
}

void saveTicketsToFile(const std::vector<Ticket>& tickets) {
    std::ofstream file("tickets.txt");
    for (const Ticket& ticket : tickets) {
        file << Clinic::TicketData(ticket) << '\n';
    }
    checkOutput(file);
}

std::vector<Ticket> loadTicketsFromFile(const std::vector<Doctor*>& doctors,
                                        const std::vector<Patient*>& patients) {
    std::vector<Ticket> result;
    std::ifstream file("tickets.txt");
    checkInput(file, "tickets.txt");
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream row(line);
        Clinic::TicketData data;
        if (!(row >> data) || (row >> std::ws, !row.eof())) {
            throw Clinic::DataError("Invalid tickets.txt.");
        }
        Doctor* doctor = nullptr;
        Patient* patient = nullptr;
        for (auto item : doctors) {
            if (item->getUserID() == data.getDoctorID()) {
                doctor = item;
            }
        }
        for (auto item : patients) {
            if (item->getUserID() == data.getPatientID()) {
                patient = item;
            }
        }
        for (const auto& item : result) {
            if (item.getNumber() == data.getNumber()) {
                throw Clinic::DataError("Duplicate ticket.");
            }
        }
        result.push_back(data.toTicket(doctor, patient));
    }
    return result;
}

bool samePatient(const Medcard& card, const Patient* p) {
    return card.getFirstName() == p->getFirstName() && card.getLastName() == p->getLastName() &&
           card.getSurname() == p->getSurname();
}

Medcard& findCard(Patient* patient, std::vector<Medcard>& cards) {
    for (auto& card : cards) {
        if (samePatient(card, patient)) {
            return card;
        }
    }
    cards.emplace_back(patient->getFirstName(), patient->getLastName(), patient->getSurname());
    return cards.back();
}

void saveMedcards(const std::vector<Medcard>& cards) {
    std::ofstream file("medcards.txt");
    for (const auto& card : cards) {
        for (const auto& entry : card.getRecords()) {
            file << std::quoted(card.getFirstName()) << ' ' << std::quoted(card.getLastName()) << ' '
                 << std::quoted(card.getSurname()) << ' ' << entry.getDay() << ' ' << entry.getMonth() << ' '
                 << entry.getYear() << ' ' << entry.getHour() << ' ' << entry.getMinute() << ' '
                 << entry.getDoctor()->getUserID() << ' ' << std::quoted(entry.getDiagnosis()) << '\n';
        }
    }
    checkOutput(file);
}

void loadMedcards(std::vector<Medcard>& cards, const std::vector<Doctor*>& doctors) {
    std::ifstream file("medcards.txt");
    checkInput(file, "medcards.txt");
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream row(line);
        std::string first, last, middle, id, diagnosis;
        int d, m, y, h, min;
        if (!(row >> std::quoted(first) >> std::quoted(last) >> std::quoted(middle) >> d >> m >> y >> h >>
              min >> id >> std::quoted(diagnosis)) ||
            (row >> std::ws, !row.eof())) {
            throw Clinic::DataError("Invalid medcards.txt.");
        }
        Doctor* doctor = nullptr;
        for (auto item : doctors) {
            if (item->getUserID() == id) {
                doctor = item;
            }
        }
        Medcard* card = nullptr;
        for (auto& item : cards) {
            if (item.getFirstName() == first && item.getLastName() == last && item.getSurname() == middle) {
                card = &item;
            }
        }
        if (!doctor || !card) {
            throw Clinic::DataError("Invalid medical record reference.");
        }
        card->addZapis(Zapis(d, m, y, h, min, doctor, diagnosis));
    }
}

void displayRoleSelectionMenu() {
    std::cout << "\nSelect your role:\n1. Admin\n2. Registrator\n3. Doctor\n4. Patient\n5. Exit\nEnter your "
                 "choice: ";
}

Person* login(const std::string& role, const std::vector<Person*>& users) {
    std::string id = readText("Enter ID: "), password = readText("Enter Password: ");
    for (auto user : users) {
        bool correctRole = (role == "admin" && dynamic_cast<Admin*>(user)) ||
                           (role == "registrator" && dynamic_cast<Registrator*>(user)) ||
                           (role == "doctor" && dynamic_cast<Doctor*>(user)) ||
                           (role == "patient" && dynamic_cast<Patient*>(user));
        if (correctRole && user->getUserID() == id && user->verifyPassword(password)) {
            return user;
        }
    }
    return nullptr;
}

void adminMenu(Admin* admin, std::vector<Doctor*>& doctors, std::vector<Person*>& users) {
    bool firstScreen = true;
    while (std::cin) {
        if (!firstScreen) {
            waitForEnter();
        }
        firstScreen = false;
        clearConsole();
        std::cout << "\nAdmin Menu:\n1. Add Doctor\n2. Edit Doctor\n3. Delete Doctor\n4. View Doctor\n5. "
                     "Logout\nEnter your choice: ";
        int choice = getInteger();
        if (choice == 5) {
            return;
        }
        if (choice == 1) {
            std::string password = readText("Enter Password: ");
            std::string first = readText("Enter First Name: "), last = readText("Enter Last Name: ");
            std::string specialty = readText("Enter Specialization: ");
            auto doctor = Clinic::ApplicationState::instance().users.create<Doctor>(generateID(), password,
                                                                                    first, last, specialty);
            doctors.push_back(doctor);
            users.push_back(doctor);
            admin->addDoctor(doctor);
            std::cout << "Generated ID: " << doctor->getUserID() << "\nDoctor added successfully.\n";
        } else if (choice >= 2 && choice <= 4) {
            auto doctor = admin->viewDoctor(readText("Enter doctor last name: "));
            if (!doctor) {
                std::cout << "Doctor not found.\n";
                continue;
            }
            doctor->displayInfo();
            if (choice == 2) {
                std::string first = readText("Enter new first name: "),
                            last = readText("Enter new last name: ");
                std::string specialty = readText("Enter new specialization: ");
                admin->editDoctor(doctor, first, last, specialty);
                std::cout << "Doctor updated successfully.\n";
            } else if (choice == 3) {
                bool linked = false;
                for (const auto& t : *allTickets) {
                    if (t.getDoctor() == doctor) {
                        linked = true;
                    }
                }
                for (const auto& card : *allMedcards) {
                    for (const auto& record : card.getRecords()) {
                        if (record.getDoctor() == doctor) {
                            linked = true;
                        }
                    }
                }
                if (linked) {
                    std::cout << "Cannot delete doctor with tickets or medical records.\n";
                    continue;
                }
                admin->deleteDoctor(doctor);
                doctors.erase(std::remove(doctors.begin(), doctors.end(), doctor), doctors.end());
                users.erase(std::remove(users.begin(), users.end(), doctor), users.end());
                Clinic::ApplicationState::instance().users.remove(doctor);
                std::cout << "Doctor deleted successfully.\n";
            }
        } else {
            std::cout << "Invalid choice.\n";
            continue;
        }
        saveDoctorsToFile(doctors);
        saveCurrentID(currentID);
    }
}

void createTicket(std::vector<Ticket>& tickets, const std::vector<Doctor*>& doctors,
                  const std::vector<Patient*>& patients) {
    std::string patientID = readText("Enter patient ID: "), doctorID = readText("Enter doctor ID: ");
    Doctor* doctor = nullptr;
    Patient* patient = nullptr;
    for (auto d : doctors) {
        if (d->getUserID() == doctorID) {
            doctor = d;
        }
    }
    for (auto p : patients) {
        if (p->getUserID() == patientID) {
            patient = p;
        }
    }
    if (!doctor || !patient) {
        throw Clinic::DataError("Doctor or patient not found.");
    }
    std::cout << "Enter date (day month year): ";
    int day = getInteger(), month = getInteger(), year = getInteger();
    std::cout << "Enter time (hour minute): ";
    int hour = getInteger(), minute = getInteger();
    int number = 1;
    for (const auto& t : tickets) {
        number = std::max(number, t.getNumber() + 1);
        if (t.getDay() == day && t.getMonth() == month && t.getYear() == year && t.getHour() == hour &&
            t.getMinute() == minute && (t.getDoctor() == doctor || t.getPatient() == patient)) {
            throw Clinic::DataError("This time is already booked.");
        }
    }
    tickets.emplace_back(number, day, month, year, hour, minute, doctor, patient);
    saveTicketsToFile(tickets);
    tickets.back().displayTicket();
    std::ofstream report("ticket_" + std::to_string(number) + ".txt");
    report << "Ticket #" << number << '\n'
           << day << '.' << month << '.' << year << ' ' << hour << ':' << minute
           << "\nDoctor: " << doctor->getLastName() << "\nPatient: " << patient->getLastName() << '\n';
    checkOutput(report);
    std::cout << "Ticket created successfully.\n";
}

void registratorMenu(Registrator* reg, std::vector<Ticket>& tickets, std::vector<Doctor*>& doctors,
                     std::vector<Patient*>& patients, std::vector<Person*>& users) {
    bool firstScreen = true;
    while (std::cin) {
        if (!firstScreen) {
            waitForEnter();
        }
        firstScreen = false;
        clearConsole();
        std::cout
            << "\nRegistrator Menu:\n1. Add Patient\n2. Edit Patient\n3. Delete Patient\n4. View Patient\n"
               "5. Create Ticket\n6. View All Appointments\n7. Search Doctor\n8. Logout\nEnter your choice: ";
        int choice = getInteger();
        if (choice == 8) {
            return;
        }
        if (choice == 5) {
            createTicket(tickets, doctors, patients);
            continue;
        }
        if (choice == 6) {
            for (const Ticket* ticket : Clinic::selectSorted(tickets, [](const Ticket&) { return true; })) {
                ticket->displayTicket();
            }
            continue;
        }
        if (choice == 7) {
            std::string name = readText("Enter doctor last name: ");
            bool found = false;
            for (auto d : doctors) {
                if (d->getLastName() == name) {
                    d->displayInfo();
                    found = true;
                }
            }
            if (!found) {
                std::cout << "Doctor not found.\n";
            }
            continue;
        }
        if (choice == 1) {
            std::string password = readText("Enter Password: ");
            std::string first = readText("Enter First Name: "), last = readText("Enter Last Name: "),
                        middle = readText("Enter Surname: ");
            for (auto p : patients) {
                if (p->getFirstName() == first && p->getLastName() == last && p->getSurname() == middle) {
                    throw Clinic::DataError("Patient with this full name already exists.");
                }
            }
            auto patient = Clinic::ApplicationState::instance().users.create<Patient>(generateID(), password,
                                                                                      first, last, middle);
            patients.push_back(patient);
            users.push_back(patient);
            reg->addPatient(patient);
            findCard(patient, *allMedcards);
            std::cout << "Generated ID: " << patient->getUserID() << "\nPatient added successfully.\n";
        } else if (choice >= 2 && choice <= 4) {
            auto patient = reg->viewPatient(readText("Enter patient last name: "));
            if (!patient) {
                std::cout << "Patient not found.\n";
                continue;
            }
            patient->displayInfo();
            if (choice == 2) {
                std::string first = readText("Enter new first name: "),
                            last = readText("Enter new last name: "),
                            middle = readText("Enter new surname: ");
                for (auto p : patients) {
                    if (p != patient && p->getFirstName() == first && p->getLastName() == last &&
                        p->getSurname() == middle) {
                        throw Clinic::DataError("Patient with this full name already exists.");
                    }
                }
                auto& card = findCard(patient, *allMedcards);
                Medcard renamed(first, last, middle);
                for (const auto& record : card.getRecords()) {
                    renamed.addZapis(record);
                }
                card = renamed;
                reg->editPatient(patient, first, last, middle);
                std::cout << "Patient updated successfully.\n";
            } else if (choice == 3) {
                bool linked = false;
                for (const auto& t : tickets) {
                    if (t.getPatient() == patient) {
                        linked = true;
                    }
                }
                if (linked || !findCard(patient, *allMedcards).getRecords().empty()) {
                    std::cout << "Cannot delete patient with tickets or medical records.\n";
                    continue;
                }
                auto& cards = *allMedcards;
                cards.erase(std::remove_if(cards.begin(), cards.end(),
                                           [patient](const Medcard& c) { return samePatient(c, patient); }),
                            cards.end());
                reg->deletePatient(patient);
                patients.erase(std::remove(patients.begin(), patients.end(), patient), patients.end());
                users.erase(std::remove(users.begin(), users.end(), patient), users.end());
                Clinic::ApplicationState::instance().users.remove(patient);
                std::cout << "Patient deleted successfully.\n";
            }
        } else {
            std::cout << "Invalid choice.\n";
            continue;
        }
        savePatientsToFile(patients);
        saveMedcards(*allMedcards);
        saveCurrentID(currentID);
    }
}

void conductAppointment(Doctor* doctor, const std::vector<Ticket>& tickets, std::vector<Medcard>& cards) {
    std::cout << "Enter Ticket Number: ";
    int number = getInteger();
    const Ticket* selected = nullptr;
    for (const auto& t : tickets) {
        if (t.getNumber() == number && t.getDoctor() == doctor) {
            selected = &t;
        }
    }
    if (!selected) {
        throw Clinic::DataError("Ticket not found for this doctor.");
    }
    Patient* patient = selected->getPatient();
    bool firstScreen = true;
    while (std::cin) {
        if (!firstScreen) {
            waitForEnter();
        }
        firstScreen = false;
        clearConsole();
        std::cout << "\nAppointment Actions:\n1. View Patient's Medcard\n2. Add Record to Medcard\n3. Repeat "
                     "Appointment\n4. Back\nEnter your choice: ";
        int choice = getInteger();
        if (choice == 4) {
            return;
        }
        if (choice == 1) {
            findCard(patient, cards).displayMedcard();
        } else if (choice == 2) {
            std::cout << "Enter Diagnosis: ";
            std::string diagnosis;
            std::getline(std::cin >> std::ws, diagnosis);
            if (!std::cin) {
                throw Clinic::InputError("Input closed.");
            }
            std::cout << "Enter Date (day month year): ";
            int d = getInteger(), m = getInteger(), y = getInteger();
            std::cout << "Enter Time (hour minute): ";
            int h = getInteger(), min = getInteger();
            findCard(patient, cards).addZapis(Zapis(d, m, y, h, min, doctor, diagnosis));
            saveMedcards(cards);
            std::cout << "Record added to medcard successfully.\n";
        } else if (choice == 3) {
            std::vector<Patient*> onePatient{patient};
            std::cout << "Repeat patient ID: " << patient->getUserID() << '\n';
            createTicket(*allTickets, *allDoctors, onePatient);
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
}

void doctorMenu(Doctor* doctor, const std::vector<Ticket>& tickets, std::vector<Medcard>& cards) {
    bool firstScreen = true;
    while (std::cin) {
        if (!firstScreen) {
            waitForEnter();
        }
        firstScreen = false;
        clearConsole();
        std::cout << "\nDoctor Menu:\n1. View Personal Data\n2. View Appointments\n3. Conduct "
                     "Appointment\n4. Logout\nEnter your choice: ";
        int choice = getInteger();
        if (choice == 4) {
            return;
        }
        if (choice == 1) {
            doctor->displayInfo();
        } else if (choice == 2) {
            for (const Ticket* ticket : Clinic::selectSorted(
                     tickets, [doctor](const Ticket& item) { return item.getDoctor() == doctor; })) {
                ticket->displayTicket();
            }
        } else if (choice == 3) {
            conductAppointment(doctor, tickets, cards);
            firstScreen = true;
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
}

void patientMenu(Patient* patient, const std::vector<Ticket>& tickets, const std::vector<Medcard>& cards) {
    bool firstScreen = true;
    while (std::cin) {
        if (!firstScreen) {
            waitForEnter();
        }
        firstScreen = false;
        clearConsole();
        std::cout << "\nPatient Menu:\n1. View Personal Data\n2. View Tickets\n3. View Medcard\n4. "
                     "Logout\nEnter your choice: ";
        int choice = getInteger();
        if (choice == 4) {
            return;
        }
        if (choice == 1) {
            patient->displayInfo();
        } else if (choice == 2) {
            for (const Ticket* ticket : Clinic::selectSorted(
                     tickets, [patient](const Ticket& item) { return item.getPatient() == patient; })) {
                ticket->displayTicket();
            }
        } else if (choice == 3) {
            for (const auto& card : cards) {
                if (samePatient(card, patient)) {
                    card.displayMedcard();
                }
            }
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
}

int main() {
    try {
        return runProgram();
    } catch (const std::exception& error) {
        Clinic::ApplicationState::instance().users.clear();
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
