
# ITC Club Hub · Software Requirements Specification

Structure adapted from ISO/IEC/IEEE 29148:2018

| Version | Date | Author | Change |
|---------|------|--------|--------|
| 0.1 | 2026-12-09 | Team CertifiedVibeCoder | Initial SRS draft based on Task 2 requirements |
| 1.0 | 2026-12-13 | Team CertifiedVibeCoder | Baseline after peer review |
## 1 Introduction

### 1.1 Purpose

This document describes the software requirements for ITC Club Hub. It is intended for the Product Owner, developers, testers, club leaders, event organisers and administrators. It defines the system's functions, quality requirements, privacy rules, constraints and verification methods.

### 1.2 Scope

**In scope**
- Browse upcoming events from approved clubs.
- Register students for available events.
- Generate digital confirmation tickets.
- Cancel registrations within the allowed time.
- Check in attendees and prevent duplicate check-ins.
- Support offline check-in and later synchronisation.
- Manage club approval and event publication.
- View attendance information and generate monthly summaries.

**Out of scope**
- Online payment and paid ticket sales.
- In-app messaging or chat.
- Room booking and room availability management.
- Collecting student phone numbers for event registration.
- Managing academic records or student grades.

### 1.3 Product overview

**Users**
- Student: browses events, registers, receives tickets and cancels registrations.
- Club Leader: creates and publishes events for an approved club.
- Organiser: verifies tickets and checks in attendees.
- Club President: views registration and attendance summaries.
- Administrator: approves clubs and generates monthly reports.

**Main functions**

The system manages clubs, events, student registrations, tickets and attendance records. It checks event capacity and registration rules, prevents duplicate registrations and check-ins, and supports attendance reporting.

**Limitations**

The system is designed for C++20, CMake, a command-line interface and CSV or JSON file storage. It does not include online payments, room booking or in-app chat. Server failover and mobile-interface requirements depend on the final deployment design.

### 1.4 Definitions

| Term | Definition |
|------|------------|
| Club | An approved student organisation in ITC. |
| Event | An activity organised by a club with a date, time, room and capacity. |
| Registration | A student's request to reserve a place at an event. |
| Check-in | Recording that a registered student has arrived at an event. |
| Waiting list | A list of students waiting for a place when an event is full. |
| Organiser | A person authorised to manage event attendance. |
| Club Leader | A person responsible for managing a club and publishing its events. |
| Club President | A club representative who can view attendance summaries. |
| Administrator | A person authorised to manage club approval and system administration. |
| Capacity | The maximum number of active registrations allowed for an event. |
| Confirmation Ticket | A digital record containing event details and a check-in code. |
| Personal Data | Information that identifies or relates to a student or club member. |

## 2 References

- Lab-01: Project setup and initial requirements.
- Lab-02: User scenarios and quality attribute scenarios.
- Lab-03: Data inventory and privacy requirements.
- Lab-04: Design decisions and implementation constraints.
- ISO/IEC/IEEE 29148:2018: Requirements engineering standard.
- Lab-05 Task 2: Classified user and system requirements.
- Lab-05 Task 3: User stories and acceptance scenarios.

## 3 Specific requirements

### 3.1 External interfaces

**User interface**

The system shall provide a command-line interface (CLI) for students, club leaders, organisers and administrators. Available commands shall depend on the user's role.

**File interfaces**

- Club and event information shall be stored in CSV or JSON files.
- Registration and attendance records shall be stored in CSV or JSON files.
- The system shall validate file data before using it.
- The system shall display an error when a required file cannot be read or written.

**Input and output**

- Student registration shall accept a valid Student ID and current academic year.
- Event creation shall accept an event title, room, start date/time and capacity.
- Check-in shall accept a QR code or Student ID.
- Reports shall display registration and attendance totals.

### 3.2 Functions

Each functional requirement has one main system obligation.

**FR-01 — Browse upcoming events**

The system shall display published future events from approved clubs in ascending order of start time.

Priority: Must · Source: UR-01, US-05 · Verification: test

**FR-02 — Manage club approval**

The system shall allow an administrator to approve or reject a pending club.

Priority: Must · Source: UR-12, US-01 · Verification: test

**FR-03 — Restrict event publication**

The system shall prevent an unapproved club from publishing an event.

Priority: Must · Source: UR-07, US-02 · Verification: test

**FR-04 — Validate event details**

The system shall require an event title, room, future start date/time and positive capacity before publication.

Priority: Must · Source: UR-07, US-02 · Verification: test

**FR-05 — Register students**

The system shall register a student with a valid Student ID and current academic year for an open future event.

Priority: Must · Source: UR-02, US-04 · Verification: test

**FR-06 — Reject registration after event start**

The system shall reject a registration request submitted at or after the event start time.

Priority: Must · Source: UR-02 · Verification: test

**FR-07 — Enforce event capacity**

The system shall reject a new registration when active registrations equal the event capacity.

Priority: Must · Source: UR-02 · Verification: test

**FR-08 — Prevent duplicate registration**

The system shall reject a second active registration by the same student for the same event.

Priority: Must · Source: UR-02 · Verification: test

**FR-09 — Generate confirmation tickets**

The system shall generate a confirmation ticket containing the event title, room, start time and check-in code after successful registration.

Priority: Must · Source: UR-03 · Verification: inspection and test

**FR-10 — Send event reminders**

The system shall send a reminder 24 hours before an event to each student who opted in to receive it.

Priority: Should · Source: UR-05 · Verification: test

**FR-11 — Cancel registration within the allowed period**

The system shall allow a student to cancel an active registration at least 24 hours before the event start time.

Priority: Must · Source: UR-04, US-03 · Verification: test

**FR-12 — Reject late cancellation**

The system shall reject a student's cancellation request submitted less than 24 hours before the event start time.

Priority: Must · Source: UR-04, US-03 · Verification: test

**FR-13 — Check in registered attendees**

The system shall verify a QR code or Student ID against the event roster and record a valid attendee as present.

Priority: Must · Source: UR-08, US-06 · Verification: test and demonstration

**FR-14 — Prevent invalid check-ins**

The system shall reject a check-in attempt for a cancelled, unregistered or already checked-in ticket.

Priority: Must · Source: UR-08, US-06 · Verification: test

**FR-15 — Support offline check-in**

The system shall save check-in records locally when the internet connection is unavailable and synchronise them when the connection returns.

Priority: Must · Source: UR-10 · Verification: demonstration and test

**FR-16 — Provide attendance reports**

The system shall display registered and actual attendance totals to club presidents and provide monthly club attendance summaries to administrators.

Priority: Must · Source: UR-11, UR-13 · Verification: test and inspection

### 3.3 Usability (interaction capability)

**NFR-03 — Registration interaction**

The system shall allow a test student to complete registration using no more than three CLI interaction steps within 45 seconds.

Measure: At least 100% of test students complete the task within 45 seconds.

Condition: Test with students using the normal registration workflow.

Source: Lab-02 QAS-03 · Verification: demonstration and timed test.

### 3.4 Performance

**NFR-02 — Check-in performance**

The system shall process at least 95 of 100 check-in requests within two seconds each.

Measure: At least 20 successful check-ins per minute, with zero lost or double-counted records.

Condition: Test with 100 student check-ins within 10 minutes.

Source: Lab-02 QAS-02 · Verification: performance test.

### 3.5 Reliability

**NFR-01 — Service recovery**

When deployed with a server and database, the system shall resume service within 30 seconds after a server or database failure.

Measure: Recovery within 30 seconds and monthly downtime no greater than 43.8 minutes.

Condition: Test under a load of up to 150 users and simulate a server or database failure.

Source: Lab-02 QAS-01 · Verification: failure and recovery test.

**NFR-07 — Offline data reliability**

The system shall preserve every locally recorded offline check-in and synchronise it when connectivity returns.

Measure: 100% of offline records synchronised, with zero lost or duplicated records.

Condition: Disconnect the network during check-in and reconnect it afterwards.

Source: Lab-02 N-07, N-11 and UR-10 · Verification: demonstration and test.

### 3.6 Security and privacy

**NFR-04 — Access control**

The system shall deny unauthorised access to student attendance lists and record each denied access attempt.

Measure: All 20 unauthorised test attempts are denied and logged, with zero student records exposed.

Condition: Test using 20 unauthorised access attempts.

Source: Lab-02 QAS-04 · Verification: security test and log inspection.

**NFR-05 — Maintainability**

The system shall allow a new registration field to be added without changing more than three existing source files.

Measure: Existing registration and check-in tests pass, and saved files remain readable after the change.

Condition: Add one test registration field.

Source: Lab-02 QAS-05 · Verification: inspection and regression test.

**NFR-06 — Portability**

The system shall build and run on Windows and Ubuntu using the documented CMake build process.

Measure: Porting shall require no more than two hours of work and no more than two source-file changes; all tests shall pass and CSV/JSON files shall remain readable.

Condition: Build and test on both operating systems.

Source: Lab-02 QAS-06 · Verification: demonstration and test.

**Privacy requirements**

**PR-01 — Student ID**

The system shall restrict Student ID visibility to the student, the hosting event's authorised organiser or club leader, and administrators.

Retention: Student IDs in event rosters shall be anonymised 12 months after the academic year ends.

Source: Lab-03 data inventory · Verification: access-control test and data inspection.

**PR-02 — Student name and academic year**

The system shall restrict student names and academic years to the student and the hosting club's authorised organiser or leader during active events.

Retention: These details shall be deleted from event rosters 12 months after the event date.

Source: Lab-03 data inventory · Verification: access-control test and data inspection.

**PR-03 — Institutional email**

The system shall restrict institutional email visibility to the student and administrators.

Use: Institutional email shall be used for tickets and opted-in reminders and shall not be visible to event organisers.

Retention: Institutional email shall be deleted within 30 days after graduation.

Source: Lab-03 data inventory · Verification: access-control test and data inspection.

**PR-04 — Phone numbers**

The system shall not collect student phone numbers for event registration.

Retention: Club leader contact numbers shall be visible only to administrators and deleted 30 days after leadership handover.

Source: Lab-03 data inventory · Verification: data inspection.

**PR-05 — Attendance records**

The system shall restrict individual attendance records to the student and the hosting event's authorised organiser or president.

Use: Administrators shall receive monthly attendance totals rather than individual attendance records.

Retention: Individual attendance records shall be anonymised six months after the semester funding review.

Source: Lab-03 data inventory · Verification: access-control test and data inspection.

### 3.7 Design constraints

- The system shall be developed using C++20.
- The project shall use CMake as its build system.
- The system shall use CSV or JSON files for data storage.
- The system shall provide a command-line interface.
- The system shall not require a paid online service for its core registration and check-in functions.
- The system shall validate input and handle missing or invalid data files.

## 4 Verification

Every requirement shall be verified using the method listed below.

| Requirement ID | Verification method |
|----------------|---------------------|
| FR-01 | Test event listing, ordering and filtering. |
| FR-02 | Test administrator approval and rejection. |
| FR-03 | Test publication attempts by an unapproved club. |
| FR-04 | Test missing, invalid and valid event details. |
| FR-05 | Test valid Student ID and academic year registration. |
| FR-06 | Test registration before and at/after event start. |
| FR-07 | Test registration when event capacity is reached. |
| FR-08 | Test duplicate registration attempts. |
| FR-09 | Inspect generated ticket details and check-in code. |
| FR-10 | Test opt-in reminder scheduling and delivery. |
| FR-11 | Test cancellation at least 24 hours before the event. |
| FR-12 | Test cancellation less than 24 hours before the event. |
| FR-13 | Demonstrate valid QR code and Student ID check-in. |
| FR-14 | Test cancelled, unregistered and duplicate check-ins. |
| FR-15 | Demonstrate offline check-in and later synchronisation. |
| FR-16 | Test attendance totals and monthly report output. |
| NFR-01 | Simulate failure and measure recovery time under the specified load. |
| NFR-02 | Run 100 check-ins and measure response time and throughput. |
| NFR-03 | Time registration tasks and count interaction steps. |
| NFR-04 | Run 20 unauthorised access attempts and inspect logs. |
| NFR-05 | Add a registration field and run regression tests. |
| NFR-06 | Build and test on Windows and Ubuntu. |
| NFR-07 | Disconnect and reconnect the network; compare saved and synchronised records. |
| PR-01 | Inspect Student ID access permissions and anonymisation. |
| PR-02 | Inspect name and academic-year permissions and deletion. |
| PR-03 | Inspect email permissions and deletion. |
| PR-04 | Inspect collected fields and club contact permissions. |
| PR-05 | Inspect attendance permissions, reports and anonymisation. |

## 5 Appendices

### 5.1 Assumptions and dependencies

- Students have valid ITC Student IDs and current academic-year information.
- Events are created by approved clubs.
- Organisers have permission to access the event roster.
- The system uses the local date and time configured for ITC.
- CSV or JSON files are available and writable when the system is operating.
- Offline check-in records can be synchronised when connectivity returns.
- Server/database failover in NFR-01 depends on a server-based deployment being confirmed. The current CLI and file-storage constraints do not, by themselves, provide server failover.
- The registration interaction requirement in NFR-03 is written for the CLI because the design constraints specify a command-line interface.

### 5.2 Glossary

| Abbreviation | Meaning |
|--------------|---------|
| FR | Functional Requirement |
| NFR | Non-Functional Requirement |
| PR | Privacy Requirement |
| UR | User Requirement |
| QAS | Quality Attribute Scenario |
| CLI | Command-Line Interface |
| CSV | Comma-Separated Values |
| JSON | JavaScript Object Notation |
| SRS | Software Requirements Specification |
| ITC | Institute of Technology of Cambodia |
