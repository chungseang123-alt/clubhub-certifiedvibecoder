# SRS Review · ITC Club Hub

We reviewed the SRS from Team CertifiedVibeCoder.
Reviewer: Team Crayon Munchers, 2026-12-13

| Id | Location | Characteristic violated | Finding | Suggestion | Severity |
|----|----------|-------------------------|---------|------------|----------|
| R-01 | 3.6 | Complete | We couldn't find any privacy requirements, even though PR is in your glossary. | Add at least 3 from your Lab-03 data (who sees it, how long you keep it, when it's deleted). | Major |
| R-02 | NFR-03 | Verifiable | "At least 100%" is confusing, and it doesn't say how many students you test. | Say "all" and give the number of students. Include the 3 steps in the measure too. | Major |
| R-03 | NFR-02 | Consistent | 100 check-ins in 10 minutes is only 10 per minute, but your target is 20. | Test with at least 200 check-ins, or lower the target. | Major |
| R-04 | NFR-01 | Feasible | It talks about server and database failure, but your system is a CLI with CSV/JSON files. | Decide if there is a server. If not, change it to recovery after the app crashes. | Major |
| R-05 | FR-15, NFR-07 | Complete | Where does the offline data sync to? What if two devices check in the same person? | Name where the data goes and add a rule for duplicates. | Major |
| R-06 | FR-05, FR-10 | Complete | Reminders are for students who opted in, but they are never asked to opt in or give contact details. | Add this to registration and say how the reminder is sent. | Major |
| R-07 | Section 3 | Complete | Users have different roles, but there is no login or way to give roles. | Add requirements for login and roles. | Major |
| R-08 | FR-09, FR-13 | Unambiguous | Is the "check-in code" the same as the QR code? How does a CLI scan it? | Use one name and explain how it's entered. | Major |
| R-09 | 1.4 | Complete | Waiting list is defined but no requirement uses it. | Add a requirement or remove it. | Minor |
| R-10 | FR-15, FR-16 | Singular | Each one does two things. | Split them. | Minor |
| R-11 | 3.6 | Conforming | NFR-05 and NFR-06 are not about security or privacy. | Move them to their own sections. | Minor |
| R-12 | Version table | Correct | It already says 1.0 after peer review, but the review wasn't done yet. | Add 1.0 after you fix the findings. | Minor |
| R-13 | 3.7 | Id and source | The design constraints have no id or source. | Give each one an id (for example C-01) and say where it comes from. | Minor |

## Checklist

| # | Check | Yes/No | Findings |
|---|-------|--------|----------|
| 1 | Every requirement has a unique id and a source | No | R-13 |
| 2 | Unambiguous: no weak words (fast, easy, user-friendly, etc.) | No | R-02, R-08 |
| 3 | Singular: one "shall" per requirement | No | R-10 |
| 4 | Testable: a test or inspection can pass or fail | No | R-02, R-03 |
| 5 | Complete: errors and boundaries (full, past, 24 h) covered | No | R-05, R-06, R-07, R-09 |
| 6 | Consistent: no two requirements contradict | No | R-03, R-04, R-08 |
| 7 | Feasible: buildable in C++20 with a CLI in two sprints | No | R-04, R-08 |
| 8 | Every NFR has a measure and a load or condition | Yes | All have both, but see R-02 and R-03 |
| 9 | Each personal data field has visibility and retention | No | R-01 |
| 10 | Scope lists what is out of scope | Yes | Listed in 1.2 |
