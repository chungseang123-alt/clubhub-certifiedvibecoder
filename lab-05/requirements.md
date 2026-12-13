# Requirements (classified) · ITC Club Hub
Version 0.1 · 2026-12-09 · Team CertifiedVibeCoder

## User requirements
| UR | Statement | Needs | Type |
|----|-----------|-------|------|
| UR-01 | A student can browse upcoming events from every campus club on a single page. | N-01 | F |
| UR-02 | A student can sign up for an open event with their Student ID | N-02 | F |
| UR-03 | A student receives a confirmation ticket showing event details and start time right after signing up. | N-03 | F |
| UR-04 | A student can cancel their spot up to 24 hours before the event begins so another student can take it. | N-04, N-17 | F |
| UR-05 | A student can choose to get an event reminder 24 hours ahead of the start time. | N-06 | F |
| UR-06 | A student's contact details and attendance history stay private and restricted to authorised roles. | N-05 | NF |
| UR-07 | A club leader can publish an event with its title, room, start time, and seat limit while preventing overbooking and repeat sign-ups. | N-14, N-15, N-16 | F |
| UR-08 | An organiser can verify tickets at the door, block reuse of the same ticket, and see live check-in counts against capacity. | N-08, N-09 | F |
| UR-09 | An organiser can check each student in within roughly one second so the door queue keeps moving. | N-10 | NF |
| UR-10 | An organiser can keep checking students in at the door even when building Wi-Fi drops. | N-07, N-11 | NF |
| UR-11 | A club president can see how many registered students actually attended an event. | N-13 | F |
| UR-12 | An administrator can approve or reject new student clubs before those clubs post events. | N-18 | F |
| UR-13 | An administrator can generate monthly attendance summaries per club for semester funding. | N-19 | F |

## System functional requirements
| Id | Requirement | Refines | Rule / Notes |
|----|-------------|---------|--------------|
| FR-01 | The system shall list upcoming published events from approved clubs ordered by start time and hide events that have already started. | UR-01 | Past events hidden |
| FR-02 | The system shall allow an administrator to mark a newly registered student club as approved or rejected. | UR-12 | Club governance |
| FR-03 | The system shall block event creation and publishing for any club that has not been approved by an administrator. | UR-07, UR-12 | Business rule: only approved clubs publish events |
| FR-04 | The system shall require a title, room location, future start date/time, and maximum seat count greater than zero before publishing an event. | UR-07 | Event publication fields |
| FR-05 | The system shall register a student for an open future event when they submit a valid Student ID and current academic year. | UR-02 | Student sign-up |
| FR-06 | The system shall decline any sign-up request submitted after the event's scheduled start time. | UR-01, UR-02 | Business rule: no sign-up for past events |
| FR-07 | The system shall decline new sign-ups once active registrations equal the event's maximum room capacity. | UR-02, UR-07 | Business rule: room capacity is never exceeded |
| FR-08 | The system shall decline a sign-up request when the submitted Student ID already holds an active registration for that event. | UR-02, UR-07 | Business rule: one registration per student per event |
| FR-09 | The system shall generate a digital confirmation ticket with the event title, room, start time, and check-in code right after sign-up. | UR-03 | Confirmation ticket |
| FR-10 | The system shall allow a student to opt into a reminder at sign-up and send it 24 hours before the event starts. | UR-05 | Optional 24h reminder |
| FR-11 | The system shall cancel an active registration and release the seat back to available capacity when requested at least 24 hours before event start. | UR-04 | Business rule: 24-hour cancellation cutoff |
| FR-12 | The system shall block student self-cancellation requests made less than 24 hours before the scheduled event start time. | UR-04 | Business rule: 24-hour cancellation cutoff |
| FR-13 | The system shall verify a scanned QR code or Student ID against the event roster, mark the attendee present, and update the live headcount counter. | UR-08, UR-09 | Door check-in & live count |
| FR-14 | The system shall refuse check-in on any ticket already marked present or cancelled and show a warning on the organiser's screen. | UR-08 | Duplicate ticket check-in block |
| FR-15 | The system shall save door check-ins locally on the organiser's device while offline and upload them automatically once internet returns. | UR-10 | Offline check-in sync |
| FR-16 | The system shall display actual vs. registered headcounts per event to club presidents and export monthly club-level CSV attendance summaries for administrators. | UR-11, UR-13 | Attendance & funding reports |

## System non-functional requirements
| Id | Requirement | Refines | Category | Source |
|----|-------------|---------|----------|--------|
| NFR-01 | When a server or database crash occurs under heavy opening traffic (150 users in 2 minutes), the system shall fail over and resume normal service in <= 30 s with monthly downtime <= 43.8 minutes. | UR-02 | Reliability | Lab-02 QAS-01 |
| NFR-02 | During busy door arrival (100 students in 10 minutes), at least 95 of 100 check-ins shall complete within <= 2 s (targeting ~1 s response) at >= 20 check-ins/min with 0 lost or double-counted entries. | UR-09 | Performance efficiency | Lab-02 QAS-02 |
| NFR-03 | The mobile sign-up page shall use a single form of <= 3 steps so 100% of test students submit their Student ID and academic year in <= 45 s. | UR-02 | Interaction capability | Lab-02 QAS-03 |
| NFR-04 | Across 20 unauthorised attempts to view attendee lists via altered event IDs or unprivileged accounts, 20 of 20 requests shall be denied and logged by event ID while exposing 0 student IDs, names, emails, or attendance rows (and 0 real student records in public test data). | UR-06 | Security | Lab-02 QAS-04 |
| NFR-05 | Adding a new registration field to the C++20 data structures and CSV/JSON storage layer shall require changing <= 3 source files while all existing registration and check-in tests pass and saved files stay readable. | UR-02 | Maintainability | Lab-02 QAS-05 |
| NFR-06 | Moving, building, and running the C++20 / CMake 3.28+ project from Windows to an Ubuntu Linux server shall take one person <= 2 hours and <= 2 changed source files while passing all tests and reading existing CSV/JSON files. | UR-01 | Flexibility | Lab-02 QAS-06 |
| NFR-07 | Door check-in on a pre-loaded organiser device shall keep working throughout hall Wi-Fi outages and sync 100% of offline check-ins with 0 lost records once reconnected. | UR-10 | Reliability | N-07, N-11 |
| NFR-08 | Student IDs shall be visible only to the student, the hosting event's organiser/club leader, and administrators, and anonymised from event rosters 12 months after the academic year ends. | UR-06 | Security | Lab-03 |
| NFR-09 | Student names and academic years shall be visible only to the student and the hosting club's organiser/leader during active events, and deleted from rosters 12 months after the event date. | UR-06 | Security | Lab-03 |
| NFR-10 | Student institutional emails shall be visible only to the student and administrators (used automatically for tickets and reminders, hidden from organisers), and deleted within 30 days of graduation. | UR-06 | Security | Lab-03 |
| NFR-11 | Student phone numbers shall not be collected for event sign-ups (never shown to organisers); club leader contact numbers are restricted to administrators and deleted 30 days after leadership handover. | UR-06 | Security | Lab-03 |
| NFR-12 | Per-student attendance records shall be visible only to that student and the hosting event's organiser/president (administrators see monthly club totals only), and anonymised 6 months after semester funding review. | UR-06 | Security | Lab-03 |

## Rejected or deferred needs
| Need | Feature | Reason |
|------|---------|--------|
| N-12 | Student phone numbers for organisers to call no-shows | Rejected: Conflicts with the Lab-03 data inventory and exposes personal contact data; optional 24-hour reminders (`UR-05`) reduce no-shows instead and use of email to contact instead.|
| Deferred (Release 1) | Paid tickets and online payments | Deferred: Release 1 covers free campus club activities only, leaving payment processing out of scope. |
| Deferred (Release 1) | In-app club and student chat | Deferred: Release 1 only delivers confirmation tickets and 24-hour reminders rather than live messaging. |
| Deferred (Release 1) | Campus room booking | Deferred: Club leaders enter rooms already reserved through ITC's campus office rather than booking venues inside the app. |
