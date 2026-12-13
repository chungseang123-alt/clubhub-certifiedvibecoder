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