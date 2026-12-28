#pragma once

#include <cstddef>
#include <optional>
#include <string>

#include "clubhub/registration.hpp"

namespace clubhub {

class RegistrationRepository {
public:
    virtual ~RegistrationRepository() = default;

    // Find an active registration for a student and an event.
    // Returns the registration if found, otherwise std::nullopt.
    virtual std::optional<Registration> findActive(
        const std::string& studentId,
        int eventId
    ) const = 0;

    // Count active registrations for an event.
    virtual std::size_t countActive(int eventId) const = 0;

    // Save a new registration.
    virtual void save(const Registration& registration) = 0;
};

} // namespace clubhub
