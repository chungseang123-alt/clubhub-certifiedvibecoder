# User Stories & Acceptance Scenarios · ITC Club Hub
Version 1.0 · 2026-12-13 · Team: CertifiedVibeCoder
Standard: Agile User Stories & Gherkin BDD 

---
## 1. User Stories Overview

| Story ID | Title | Role | Priority | Points | Source FR |
| :--- | :--- | :--- | :---: | :---: | :---: |
| **US-01** | Approve a pending club |  Administrator | Must | 3 | FR-07 |
| **US-02** | Publish a club event | Club Leader | Must | 5 | FR-07 |
| **US-03** | Cancel an event registration | student | Must | 3 | FR-11 |
| **US-04** | Register for an event | Student | TBD | TBD | FR-05 |
| **US-05** | Browse upcoming events | Student | TBD | TBD | FR-01 |
| **US-06** | Check in attendees at the door | Organiser | TBD | TBD | FR-13, FR-14 |
---

## 2. Detailed Stories & Gherkin Acceptance Scenarios

---

### US-01 · Approve a pending club
As an administrator, I want to approve or reject a pending club registration so that only legitimate campus clubs are allowed to publish events.

Priority: Must

Source: FR-07

Size: To be discussed with team


```gherkin
Scenario: Approve a pending club
  Given a club named "Robotics Club" exists with status Pending
  And there is 1 club in the pending approval list
  When I approve "Robotics Club"
  Then the club status becomes Approved
  And the pending approval list count becomes 0
Scenario: Reject a pending club without providing a reason
  Given a club named "Robotics Club" exists with status Pending
  When I reject "Robotics Club" with an empty reason
  Then the action is rejected with "Rejection reason is required"
  And the club status remains Pending
```
### US-02 · Publish a club event
As a club leader, I want to publish an upcoming event with a date, venue, and seat capacity so that students can discover it and register for seats.

Priority: Must

Source: FR-07

Size: To be discussed with team

```gherkin
Scenario: Approved club publishes a valid future event
  Given my club "Robotics Club" has status Approved
  When I publish an event "AI Workshop" scheduled for "2026-12-20 14:00" with capacity 30
  Then the event status is Published with 30 available seats
  And the confirmation message "Event AI Workshop published" is displayed
Scenario: Pending club is blocked from publishing an event
  Given my club "Robotics Club" has status Pending
  When I attempt to publish an event "AI Workshop" scheduled for "2026-12-20 14:00" with capacity 30
  Then publishing is rejected with "Only approved clubs can publish events"
  And the published event count for "Robotics Club" remains 0
```
### US-03 · Cancel an event registration
As a student, I want to cancel my event registration before the 24-hour deadline so that my seat is freed for another student if I can no longer attend.

Priority: Must

Source: FR-11 

Size: To be discussed with team

```gherkin
Scenario: Cancel just before the 24-hour deadline (24h 01m before start)
  Given I have a Registered booking for "AI Workshop" starting at "2026-12-20 14:00"
  And "AI Workshop" currently has 10 registered students out of 30
  When I cancel my registration at "2026-12-19 13:59"
  Then my registration status becomes Cancelled
  And the registered count for "AI Workshop" becomes 9 with message "Registration cancelled"
Scenario: Cancel just after the 24-hour deadline (23h 59m before start)
  Given I have a Registered booking for "AI Workshop" starting at "2026-12-20 14:00"
  And "AI Workshop" currently has 10 registered students out of 30
  When I cancel my registration at "2026-12-19 14:01"
  Then the cancellation is rejected with "Cannot cancel within 24 hours of event start"
  And my registration status remains Registered
```
### US-04 · Register for an event

As a student, I want to register for an open future event using my student ID and academic year so that I can reserve a seat.

Priority: Must

Source: FR-05

Size: To be discussed with team

```gherkin
Scenario: Successful registration for an open future event
  Given Event "Bot Workshop" is in the future and has 5 open seats
  When RegistrationService.registerStudent is called with Student ID "S2026001" for "Bot Workshop"
  Then a Registration is created with RegistrationStatus "Registered"
  And open seats for "Bot Workshop" decrease by 1

Scenario: Event capacity cannot be exceeded
  Given Event "Bot Workshop" is in the future and has 0 open seats
  When RegistrationService.registerStudent is called with Student ID "S2026001" for "Bot Workshop"
  Then registration is declined with "Event is full"

Scenario: Student cannot register twice for the same event
  Given Student "S2026001" already has RegistrationStatus "Registered" for "Bot Workshop"
  When RegistrationService.registerStudent is called again with Student ID "S2026001" for "Bot Workshop"
  Then registration is declined with "Already registered for this event"

Scenario: Events in the past cannot be registered for
  Given Event "Bot Workshop" start time is in the past
  When RegistrationService.registerStudent is called with Student ID "S2026001" for "Bot Workshop"
  Then registration is declined with "Cannot register for past events"
```

### US-05 · Browse upcoming events

As a student, I want to browse approved upcoming events from every campus club on one page so that I can see event details, times, and open seats.

Priority: Must

Source: FR-01

Size: To be discussed with team

```gherkin
Scenario: Upcoming approved events shown and past or unapproved events hidden
  Given approved Event "Bot Workshop" starts tomorrow, "Old Seminar" started yesterday, and "Draft Event" is unapproved
  When I browse upcoming events
  Then I see "Bot Workshop"
  And I do not see "Old Seminar" or "Draft Event"

Scenario: No upcoming events available
  Given no upcoming approved Events exist
  When I browse upcoming events
  Then I see "No upcoming events available"
```

### US-06 · Check in attendees at the door

As an organiser, I want to scan a ticket or enter a student ID at the door and see live check-in counts against capacity so that entry is fast and accurate.

Priority: Must

Source: FR-13, FR-14

Size: To be discussed with team

```gherkin
Scenario: Valid check-in updates status and live count
  Given Student "S2026001" has RegistrationStatus "Registered" for "Bot Workshop"
  When RegistrationService.checkIn is called for "S2026001" and "Bot Workshop"
  Then RegistrationStatus becomes "CheckedIn"
  And the live checked-in counter increases by 1

Scenario: Duplicate or cancelled ticket rejected
  Given Student "S2026001" already has RegistrationStatus "CheckedIn" or "Cancelled" for "Bot Workshop"
  When RegistrationService.checkIn is called for "S2026001" and "Bot Workshop"
  Then check-in is refused with a warning on the organiser's screen

Scenario: Unregistered student rejected
  Given Student "S2026999" has no active registration for "Bot Workshop"
  When RegistrationService.checkIn is called for "S2026999" and "Bot Workshop"
  Then check-in is refused with "Student not registered for this event"
```

### US-07 · Register a club

As a club leader, I want to register my club with a name, description and my student ID so that it can be reviewed and then publish events once approved.

Priority: TBD

Source: FR-10

Size: To be discussed with team

```gherkin
Scenario: New club is created with Pending status
  Given no club named "Robotics Club" exists
  When I register "Robotics Club" with a description and my student ID "S2026010"
  Then the club status is Pending
  And the administrator sees "Robotics Club" in the pending approval list

Scenario: Duplicate club name is rejected
  Given a club named "Robotics Club" exists
  When I register "Robotics Club" with a description and my student ID "S2026011"
  Then the registration is rejected with "Club name already used"
  And the number of clubs named "Robotics Club" remains 1

Scenario: Missing student ID is rejected
  Given no club named "Chess Club" exists
  When I register "Chess Club" with a description and an empty student ID
  Then the registration is rejected with "Student ID is required"
  And no club named "Chess Club" is created
```

### US-08 · View attendance for an event

As an organiser, I want to see how many registered students actually checked in for my event so that I can report the real turnout to my club.

Priority: TBD

Source: FR-14

Size: To be discussed with team

```gherkin
Scenario: Attendance summary after check-in
  Given "Bot Workshop" has 20 Registered students and 15 of them are CheckedIn
  When I open the attendance page for "Bot Workshop"
  Then I see "15 of 20 checked in"
  And I see the 5 students who did not check in

Scenario: Event with no check-ins yet
  Given "Bot Workshop" has 20 Registered students and none are CheckedIn
  When I open the attendance page for "Bot Workshop"
  Then I see "0 of 20 checked in"

Scenario: Organiser cannot view another club's attendance
  Given "Chess Night" belongs to "Chess Club" and I organise events for "Robotics Club" only
  When I open the attendance page for "Chess Night"
  Then access is refused with "You can only view attendance for your own club's events"
  And no student names are displayed
```

### US-09 · View the monthly activity report

As an administrator, I want to see a monthly report of events and attendance across all clubs so that Student Affairs can see which clubs are active.

Priority: TBD

Source: FR-15

Size: To be discussed with team

```gherkin
Scenario: Report for a month with activity
  Given "Robotics Club" held 2 events in "2026-11" with 40 total check-ins
  And "Chess Club" held 1 event in "2026-11" with 12 total check-ins
  When I open the monthly report for "2026-11"
  Then I see "Robotics Club: 2 events, 40 check-ins"
  And I see "Chess Club: 1 event, 12 check-ins"

Scenario: Month with no events
  Given no club held an event in "2027-01"
  When I open the monthly report for "2027-01"
  Then I see "No events in this period"
```

## INVEST Check (Three Stories)

### US-04 · Register for an event
| Letter | Check |
| :--- | :--- |
| **I** | Can be tested independently with sample student and event records before reporting or attendance features are built. |
| **N** | Form prompts and confirmation wording can be adjusted while keeping seat capacity, duplicate-registration, and future-event rules fixed. |
| **V** | Lets students reserve seats for upcoming club events and receive clear feedback if an event is full or already joined. |
| **E** | Straightforward validation and registration status updates make effort easy to estimate. |
| **S** | Focused on a single event registration flow that fits comfortably in one sprint. |
| **T** | Clear pass/fail scenarios cover open future registration, full event, duplicate registration, and past event. |

### US-05 · Browse upcoming events
| Letter | Check |
| :--- | :--- |
| **I** | Can be tested independently against sample event data without waiting for registration or check-in. |
| **N** | Display layout and sorting options can be refined while keeping past and unapproved events hidden. |
| **V** | Gives students one place to view approved upcoming events and open seats across clubs. |
| **E** | Simple filtering on approval status and start time makes sizing clear. |
| **S** | Scoped to browsing upcoming events so filtering and sorting stay lightweight for one sprint. |
| **T** | Verifiable scenarios check that upcoming approved events appear while past or unapproved events and empty states behave as expected. |

### US-06 · Check in attendees at the door
| Letter | Check |
| :--- | :--- |
| **I** | Can be tested independently using sample registration records and check-in counts. |
| **N** | Ticket input method (QR scan or Student ID entry) can be adapted while keeping duplicate and cancelled ticket rules intact. |
| **V** | Speeds up door entry and displays live check-in numbers against event capacity. |
| **E** | Clear status transitions (`Registered` to `CheckedIn`) and duplicate checks make effort straightforward to estimate. |
| **S** | Focused on door check-in and live count updates without mixing in post-event reporting. |
| **T** | Distinct scenarios cover valid check-in, duplicate or cancelled tickets, and unregistered students. |

### US-10 · Receive a digital confirmation ticket
| Letter | Check |
| :--- | :--- |
| **I** | Can be tested independently with sample student and event records right after sign-up. |
| **N** | Ticket layout and check-in code format can be adjusted while keeping core event details visible. |
| **V** | Gives students immediate proof of registration and all details needed for door entry. |
| **E** | Generating a ticket record on successful sign-up has a clear scope and is easy to estimate. |
| **S** | Focused strictly on ticket generation and display without mixing in door scanning logic. |
| **T** | Clear pass/fail scenarios verify ticket creation on sign-up and no ticket when the event is full. |

### US-11 · Opt into and receive a 24-hour event reminder
| Letter | Check |
| :--- | :--- |
| **I** | Can be tested independently using a mock clock and sample registration records. |
| **N** | Notification channel (email or in-app) and message wording can be refined while keeping the 24-hour timing. |
| **V** | Helps opted-in students remember upcoming events and reduces no-shows. |
| **E** | Adding an opt-in flag and a 24-hour scheduled reminder job is straightforward to estimate. |
| **S** | Scoped to opting in and sending a single 24-hour reminder, fitting comfortably in one sprint. |
| **T** | Scenarios clearly verify that opted-in students get a reminder and non-opted-in students do not. |

### US-12 · Save door check-ins offline and auto-sync
| Letter | Check |
| :--- | :--- |
| **I** | Can be tested independently by simulating offline mode and reconnecting with sample check-in data. |
| **N** | Local storage mechanism and sync retry interval can be adjusted while keeping offline check-in reliable. |
| **V** | Keeps the door queue moving without interruption when campus Wi-Fi drops. |
| **E** | Local queuing, duplicate checks, and auto-upload on reconnect are well-defined to estimate. |
| **S** | Focused on offline storage and syncing for check-ins without altering post-event reporting. |
| **T** | Scenarios verify local pending storage, automatic upload on reconnect, and offline duplicate blocking. |