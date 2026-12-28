#include <gtest/gtest.h>

#include <chrono>

#include "clubhub/registration.hpp"
#include "clubhub/registration_rules.hpp"

using clubhub::IllegalTransition;
using clubhub::Registration;
using clubhub::RegistrationError;
using clubhub::RegistrationStatus;
using clubhub::Trigger;
using clubhub::next;

// Legal transitions (4)

TEST(RegistrationRules, WaitlistedBecomesRegisteredWhenSeatFreed) {
    EXPECT_EQ(next(RegistrationStatus::Waitlisted, Trigger::SeatFreed),
              RegistrationStatus::Registered);
}

TEST(RegistrationRules, WaitlistedCanBeCancelled) {
    EXPECT_EQ(next(RegistrationStatus::Waitlisted, Trigger::Cancel),
              RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, RegisteredCanBeCancelled) {
    EXPECT_EQ(next(RegistrationStatus::Registered, Trigger::Cancel),
              RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, RegisteredCanCheckIn) {
    EXPECT_EQ(next(RegistrationStatus::Registered, Trigger::CheckIn),
              RegistrationStatus::CheckedIn);
}

// Illegal transitions (3)

TEST(RegistrationRules, CheckedInCannotBeCancelled) {
    EXPECT_THROW(next(RegistrationStatus::CheckedIn, Trigger::Cancel),
                 IllegalTransition);
}

TEST(RegistrationRules, CancelledCannotCheckIn) {
    EXPECT_THROW(next(RegistrationStatus::Cancelled, Trigger::CheckIn),
                 IllegalTransition);
}

TEST(RegistrationRules, WaitlistedCannotCheckIn) {
    EXPECT_THROW(next(RegistrationStatus::Waitlisted, Trigger::CheckIn),
                 IllegalTransition);
}

// Guard check (BR-03)

TEST(Registration, CancelLessThan24hBeforeStartThrows) {
    const std::chrono::sys_seconds eventStart =
        std::chrono::sys_days{std::chrono::year{2026} / std::chrono::October / 15} +
        std::chrono::hours{14};
    const std::chrono::sys_seconds registeredAt = eventStart - std::chrono::hours{72};
    const std::chrono::sys_seconds now = eventStart - std::chrono::hours{23};

    Registration reg{1, 12, "e20230001", registeredAt};
    EXPECT_THROW(reg.cancel(now, eventStart), RegistrationError);
    EXPECT_EQ(reg.status(), RegistrationStatus::Registered);
}