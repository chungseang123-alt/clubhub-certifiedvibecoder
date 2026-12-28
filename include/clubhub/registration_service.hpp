#pragma once

#include <chrono>
#include <string>

#include "clubhub/event_repository.hpp"
#include "clubhub/registration_repository.hpp"
#include "clubhub/registration.hpp"

namespace clubhub {

class RegistrationService {
public:
    // Connect the service to the two repositories.
    RegistrationService(
        EventRepository& eventRepository,
        RegistrationRepository& registrationRepository
    );

    // Register a student for an event.
    // Throws RegistrationError if registration is rejected.
    Registration registerStudent(
        const std::string& studentId,
        int eventId,
        std::chrono::sys_seconds now
    );

private:
    EventRepository& eventRepository_;
    RegistrationRepository& registrationRepository_;
};

} // namespace clubhub
