# UC-02 · Register for an event
Version 0.1 · 2026-12-13 · Team CertifiedVibeCoder

- **Primary actor:** Student
- **Level:** User goal
- **Stakeholders and interests:**
  - **Student:** Wants to reserve a seat in an upcoming event and receive a confirmation ticket immediately.
  - **Club leader / Organiser:** Wants event capacity and one-registration-per-student rules enforced so rooms do not overbook.
  - **Administrator:** Wants accurate registration records and event capacities across clubs.
- **Precondition:** The Student is logged in with a valid Student ID and viewing an upcoming published Event.
- **Trigger:** The Student submits a registration request for the selected Event (`FR-05`).

## Main success scenario
1. Student selects an Event from the upcoming events list (`FR-01`).
2. System checks that the Event start time is in the future (`FR-06`).
3. System checks that the Student does not already have an active registration for this Event (`FR-08`).
4. System checks that active registrations are below the Event's room capacity (`FR-07`).
5. System records the Student's registration as `Registered` and updates available capacity (`FR-05`, `FR-07`).
6. System generates and displays a confirmation ticket with event details and check-in code (`FR-09`).

## Alternative flows
- **2a. The event is in the past:**
  1. System detects that the Event's scheduled start time has already passed (`FR-06`).
  2. System declines registration with `"Cannot register for past events"` and ends the use case without changing registrations or capacity.
- **3a. The student is already registered:**
  1. System finds an existing active registration for the same Student ID and Event (`FR-08`).
  2. System declines registration with `"Already registered for this event"` and ends the use case without changing capacity.
- **4a. The event is full:**
  1. System sees that active registrations have reached the Event's seat limit (`FR-07`).
  2. System declines registration with `"Event is full"` and ends the use case without creating a registration.

## Postcondition
- **Success:** A `Registered` record is saved for the Student and Event, available capacity reflects the new registration, and a confirmation ticket is provided.
- **Failure:** No new registration is created and Event capacity remains unchanged.

```mermaid
flowchart TD
    A([Student selects Register]) --> B{Event in future?}
    B -- No --> C[Decline: Cannot register for past events]
    C --> Z([End: Unchanged])

    B -- Yes --> D{Already registered?}
    D -- Yes --> E[Decline: Already registered for this event]
    E --> Z

    D -- No --> F{Open seats available?}
    F -- No --> G[Decline: Event is full]
    G --> Z

    F -- Yes --> H[Save Registration as Registered]
    H --> I[Update available capacity]
    I --> J[Show confirmation ticket]
    J --> Y([End: Registered])
```