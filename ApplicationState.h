#pragma once
#include "Repository.h"
#include "Person.h"

namespace Clinic {
class ApplicationState {
    ApplicationState() = default;

public:
    inline static int nextUserID = 3;
    Repository<Person> users;
    ApplicationState(const ApplicationState&) = delete;
    ApplicationState& operator=(const ApplicationState&) = delete;

    static ApplicationState& instance() {
        static ApplicationState state;
        return state;
    }
};
}
