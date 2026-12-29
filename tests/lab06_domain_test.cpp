#include "clubhub/club.hpp"
#include "clubhub/registration.hpp"
#include "clubhub/registration_rules.hpp"
#include "clubhub/student.hpp"
#include <gtest/gtest.h>
#include <chrono>
#include <stdexcept>

using namespace clubhub;
using namespace std::chrono;

TEST(Lab06Domain, ApprovedClubOwnsPublishedEvent) {
    Club club(1, "Robotics", "Hands-on robotics", {"S001", "S002"});
    ASSERT_EQ(club.memberStudentIds().size(), 2u);
    EXPECT_EQ(club.memberStudentIds().front(), "S001");
    EXPECT_EQ(club.description(), "Hands-on robotics");
    Event event("E001", "Workshop", sys_seconds{seconds{100000}}, "Lab", 25, "Hands-on session");
    EXPECT_THROW(club.publish(event), std::logic_error);
    EXPECT_TRUE(club.events().empty());
    club.approve();
    club.publish(event);
    ASSERT_EQ(club.events().size(), 1u);
    EXPECT_EQ(club.events().front().id(), 1);
    EXPECT_EQ(club.events().front().description(), "Hands-on session");
}

TEST(Lab06Domain, CancellationCutoffAndCheckIn) {
    const sys_seconds start{seconds{100000}};
    Registration r(1, 1, "S001", sys_seconds{});
    EXPECT_THROW(r.cancel(start - hours{24} + seconds{1}, start), RegistrationError);
    EXPECT_EQ(r.status(), RegistrationStatus::Registered);
    r.cancel(start - hours{24}, start);
    EXPECT_EQ(r.status(), RegistrationStatus::Cancelled);
    EXPECT_THROW(r.checkIn(), IllegalTransition);
    Registration checked(2, 1, "S002", sys_seconds{});
    checked.checkIn();
    EXPECT_EQ(checked.status(), RegistrationStatus::CheckedIn);
    EXPECT_THROW(checked.checkIn(), IllegalTransition);
}

TEST(Lab06Domain, StudentPhoneIsOptional) {
    Student student("S001", "Dara", "dara@example.com");
    EXPECT_FALSE(student.phone().has_value());
}


TEST(Lab06Domain, EventIdMapping) {
    const auto start = sys_seconds(seconds(100000));
    EXPECT_EQ(Event("E002", "X", start, "L", 1).id(), 2);
    EXPECT_EQ(Event(1000, "X", start, "L", 1).id(), Event("E1000", "X", start, "L", 1).id());
    EXPECT_THROW(Event("E01", "X", start, "L", 1), std::invalid_argument);
    EXPECT_THROW(Event("E0001", "X", start, "L", 1), std::invalid_argument);
    EXPECT_THROW(Event("E999999999999999999", "X", start, "L", 1), std::invalid_argument);
    EXPECT_THROW(Event(-1, "X", start, "L", 1), std::invalid_argument);
}
