# Lab 06 task 3: provisional consistency review

The team page has no project and My diagrams is empty. The team diagram and its generated C++ skeleton are needed to verify this mapping. Rows are not yet checked.

| Model item | Code |
|---|---|
| Club | club.hpp: Club |
| Club.id | id_ / id() |
| Club.name | name_ / name() |
| Club.status | status_ / status() |
| Club -> Event composition (0..*) | vector<Event> events_ / events() |
| Club.approve, publish | approve(), publish(Event) |
| Event | event.hpp: Event |
| Event.id | string id_ / id() (brief says int; CSV uses E001) |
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
| Registration -> Event (1) | int eventId_ / eventId() (teammate API; Event IDs are strings, so this association needs reconciliation) |
| Registration -> Student (1) | studentId_ / studentId() |
| Registration.cancel, checkIn | cancel(now, eventStart), checkIn() |
| ClubStatus.Pending | ClubStatus::Pending |
| ClubStatus.Approved | ClubStatus::Approved |
| ClubStatus.Rejected | ClubStatus::Rejected |
| RegistrationStatus.Registered | RegistrationStatus::Registered |
| RegistrationStatus.Cancelled | RegistrationStatus::Cancelled |
| RegistrationStatus.CheckedIn | RegistrationStatus::CheckedIn |
| RegistrationStatus.Waitlisted | RegistrationStatus::Waitlisted |

## Code-to-diagram review still needed

Existing Event also exposes hasStarted, parseTimePoint and formatTimePoint. Student retains remindersByEmail, consent methods, redacted and maskId from prior work. Constructors, getters and RegistrationError are implementation details. Verify whether these belong in the team diagram rather than claiming a match.

## Generator comparison

Pending: export C++ from the actual team class diagram and record two observed differences. The course describes pointer associations and optional-phone omissions as examples, not observations of this team diagram.

## Build

A clean build-lab06 was configured with locally cached GoogleTest and rapidcsv sources. CTest passed all 12 tests after integrating the teammate registration rules.
