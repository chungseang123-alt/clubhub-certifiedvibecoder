#include "clubhub/registration_rules.hpp"

#include <stdexcept>
#include <string>

namespace clubhub {

namespace {

std::string_view triggerName(Trigger t) {
    using enum Trigger;
    switch (t) {
        case SeatFreed: return "seatFreed";
        case Cancel:    return "cancel";
        case CheckIn:   return "checkIn";
    }
    throw std::invalid_argument("Unknown Trigger value");
}

} // namespace

std::string_view toString(RegistrationStatus s) {
    using enum RegistrationStatus;
    switch (s) {
        case Registered: return "Registered";
        case Cancelled:  return "Cancelled";
        case CheckedIn:  return "CheckedIn";
        case Waitlisted: return "Waitlisted";
    }
    throw std::invalid_argument("Unknown RegistrationStatus value");
}

RegistrationStatus next(RegistrationStatus from, Trigger t) {
    using enum RegistrationStatus;
    switch (from) {
        case Waitlisted:
            if (t == Trigger::SeatFreed) return Registered;
            if (t == Trigger::Cancel)    return Cancelled;
            break;
        case Registered:
            if (t == Trigger::Cancel)    return Cancelled;
            if (t == Trigger::CheckIn)   return CheckedIn;
            break;
        case Cancelled:
        case CheckedIn:
            break;
    }

    throw IllegalTransition(
        "Illegal transition from " + std::string(toString(from)) +
        " on trigger " + std::string(triggerName(t)));
}

} // namespace clubhub