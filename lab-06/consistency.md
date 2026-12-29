# Lab 06 Task 3: consistency review

Compared against `docs/diagrams/club-hub-domain-classes.puml`, the submitted GIC version 1 snapshot, and the team diagram shared in Telegram. The live GIC diagram is not available in this account. Representation differences are noted below.

| Model item | Code |
|---|---|
| Club | club.hpp: Club |
| Club.id | id_ / id() |
| Club.name | name_ / name() |
| Club.description | description_ / description() |
| Club.status | status_ / status() |
| Club -> Event composition (0..*) | vector<Event> events_ / events() |
| Club <-> Student membership (0..* each) | Club::memberStudentIds_ / memberStudentIds(); reverse lookup requires external search |
| Club.approve, publish | approve(), publish(Event) |
| Event | event.hpp: Event |
| Event.id | int id_ / id(); legacy E001 maps to 1 |
| Event.title | title_ / title() |
| Event.start | sys_seconds start_ / start() |
| Event.location | location_ / location() |
| Event.capacity | capacity_ / capacity() |
| Event.description | description_ / description() |
| Event.isInPast | isInPast(now) |
| Student | student.hpp: Student |
| Student.studentId | id_ / studentId() |
| Student.name | name_ / name() |
| Student.email | email_ / email() |
| Student.phone 0..1 | optional<string> phone_ / phone() |
| Registration | registration.hpp: Registration |
| Registration.id | id_ / id() |
| Registration.status | status_ / status() |
| Registration.registeredAt | sys_seconds registeredAt_ / registeredAt() |
| Registration -> Event (1) | int eventId_ / eventId(); ID-based link rather than a pointer |
| Registration -> Student (1) | studentId_ / studentId() |
| Registration.cancel, checkIn | cancel(now, eventStart), checkIn() |
| ClubStatus.Pending | ClubStatus::Pending |
| ClubStatus.Approved | ClubStatus::Approved |
| ClubStatus.Rejected | ClubStatus::Rejected |
| RegistrationStatus.Registered | RegistrationStatus::Registered |
| RegistrationStatus.Cancelled | RegistrationStatus::Cancelled |
| RegistrationStatus.CheckedIn | RegistrationStatus::CheckedIn |
| RegistrationStatus.Waitlisted | RegistrationStatus::Waitlisted |

## Code-to-diagram differences

The implementation also exposes Event.hasStarted and time parsing/formatting helpers. Student retains remindersByEmail, consent methods, redacted, and maskId from prior work. Constructors, getters, and RegistrationError are implementation details not shown in the reviewed model.

## Generator comparison

The submitted GIC snapshot generated C++ in which Event stores vector<Registration*> registrations for the reverse association; production instead links each Registration by eventId_. The generator also omitted Student.phone, reporting that "string [0..1]" is not a C++ type; production uses optional<string> for this field.

## Build

A clean build-lab06 was configured with locally cached GoogleTest and rapidcsv sources. CTest passed all 12 tests after integrating the teammate registration rules.
A fresh build-task3-current using MinGW Makefiles and cached dependencies built successfully; CTest passed all 12 tests after the Club description change.
After Event ID alignment, `cmake --build build-task3-current --parallel 4` succeeded and `ctest --test-dir build-task3-current --output-on-failure` passed all 13 tests.
The string constructor accepts canonical E-prefixed IDs (at least three digits, no extra leading zeroes) and rejects malformed or out-of-range values; direct integer IDs are non-negative.