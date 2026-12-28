# Lab-06 · Use case notes

Diagram: **Club Hub use cases** (gicitc.com, saved as version `Lab-06 v1.0`)

## Actors

| Actor | Role in the system |
|-------|--------------------|
| Student | Finds events, registers, cancels |
| Club Leader | Registers a club and publishes its events |
| Organiser | Checks students in at the door and views attendance |
| Administrator | Approves clubs and reads the monthly report |
| Email Service | External system that delivers reminders |

## Include and extend

**Include: Register for event → Identify student.** Every registration needs to know which student is registering, so identifying the student is a mandatory step that always happens inside "Register for event". We separated it because the check-in flow needs the same step, so it can be reused.

**Extend: Join waiting list → Register for event.** Joining the waiting list only happens in one special case: the student tries to register and the event is already full (BR-01). Normal registration works without it, so it is an optional extension and not part of the base flow.

## Use cases and user stories

| Use case | Actor(s) | Stories |
|----------|----------|---------|
| Browse events | Student | US-05 |
| Register for event | Student | US-04 |
| Cancel registration | Student | US-03 |
| Register club | Club Leader | US-07 |
| Publish event | Club Leader | US-02 |
| Check in student | Organiser | US-06 |
| View attendance | Organiser | US-08 |
| Approve club | Administrator | US-01 |
| View monthly report | Administrator | US-09 |
| Send reminder | Email Service | none yet (FR-10) |
| Join waiting list | Student | none yet (Should) |
| Identify student | included in Register for event | US-04 |

All Must stories (US-01 to US-07) appear in at least one row.