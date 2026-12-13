# Lab-05 · Requirement Engineering
Version 1.0 · 2026-12-13 · Team CertifiedVibeCoder

## Files
| File | Content |
|------|---------|
| interview-script.md | Script of the 20-minute client interview |
| interview-notes.md | Client answers per question and open questions |
| raw-needs.csv | Raw needs in the stakeholders' own words |
| requirements.md | Classified user and system requirements |
| conflicts.md | Resolution of conflicts C1 to C3 with the client's agreement |
| user-stories.md | User stories with Gherkin scenarios and INVEST checks |
| use-case-register.md | UC-02 Register for an event with Mermaid flowchart |
| srs.md | Short software requirements specification (ISO/IEC/IEEE 29148) |
| srs-review.md | Review of the partner team's SRS |
| backlog.csv | Prioritised backlog (MoSCoW, points, value, sprint, issue) |
| traceability.csv | Requirement to story to test-name matrix |
| README.md | This file |

## Inputs reused
| Input | File | Version, tag or commit |
|-------|------|------------------------|
| Problem statement and stakeholders | lab01/... | <run: git log -1 --format=%h -- lab01/> |
| Quality attribute scenarios | lab02/... | <run: git log -1 --format=%h -- lab02/> |
| Data inventory | lab03/... | <run: git log -1 --format=%h -- lab03/> |
| Process and iteration plan | lab04/... | <run: git log -1 --format=%h -- lab04/> |

(Write "fallback from the Setup table" for any input that was missing.)

## Backlog
Sprint 1 (14 SP): US-07, US-01, US-02, US-05. Sprint 2 (16 SP): US-04, US-06, US-03, US-08.

Must share: 27 SP / 35 SP = 77 % (limit 60 %). Not yet met.
Renegotiation with the client: <record which Must stories were moved to Should or Could, or which new Should/Could stories were added, and the new share>.

## Value vs effort
x = points / 5 (largest story is 5 SP), y = value / 5. Positions are nudged slightly so the labels do not overlap.

```mermaid
quadrantChart
    title Must and Should stories: value vs effort
    x-axis Low effort --> High effort
    y-axis Low value --> High value
    quadrant-1 Plan carefully
    quadrant-2 Do first
    quadrant-3 Fill in later
    quadrant-4 Defer
    US-01 Approve club: [0.57, 0.80]
    US-02 Publish event: [0.90, 0.97]
    US-03 Cancel: [0.60, 0.60]
    US-04 Register: [0.95, 0.90]
    US-05 Browse: [0.63, 0.84]
    US-06 Check-in: [0.88, 0.92]
    US-07 Register club: [0.60, 0.76]
    US-08 Attendance: [0.62, 0.58]
```

Reading: every story has 3 or 5 points, so all sit on the high-effort side. Sprint 1 takes the cheaper stories (US-07, US-01, US-05) first because a club must exist and be approved before events can be published, then US-02.

## Traceability gaps
- FR-09 (confirmation tickets), FR-10 (reminders), FR-15 (offline check-in): no story yet
- NFR-01, NFR-05, NFR-06, NFR-07: no story; NFR-05 and NFR-06 also have no test name
- PR-01 to PR-04: no story and no test name (PR-04 is verified by data inspection)
- US-07 Register a club: no matching FR in srs.md

## Change log
| Date | Version | What changed | Who |
|------|---------|--------------|-----|
| 2026-12-13 | 1.0 | First backlog, traceability matrix, GitHub issues and README | <names> |