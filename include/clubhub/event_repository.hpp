#pragma once

#include <optional>

#include "clubhub/event.hpp"

namespace clubhub {

class EventRepository {
public:
    virtual ~EventRepository() = default;

    // Find an event using its ID.
    // Returns the event if found, otherwise std::nullopt.
    virtual std::optional<Event> findById(int eventId) const = 0;
};

} // namespace clubhub
