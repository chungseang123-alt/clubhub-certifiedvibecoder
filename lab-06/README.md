# Lab-06 UML models (v1.0, 2026-12-28)


| Diagram or file | Content | Led by |
| :--- | :--- | :--- |
| `Club Hub use cases` | actors and goals, 1 `<<include>>`, 1 `<<extend>>` | Oeung Keangheang |
| `lab-06/use-case-notes.md` | justification of the two relationships, use case to story table | Oeung Keangheang |
| `Club Hub domain classes` | 4 domain classes, 2 enums, multiplicities, 1 composition | Pheng Sopheak |
| `include/clubhub/*.hpp`, `src/club.cpp`, `src/registration.cpp` | C++20 headers and implementations matching domain diagram | Sok Chungseang |
| `lab-06/consistency.md` | bidirectional diagram ↔ code consistency table and generator notes | Seng Sarak |
| `Register for an event` | sequence diagram with `alt` fragment and real C++ method names | SONG PANHASETH |
| `Check-in at the door` | activity diagram with swimlanes, 2 decisions, fork/join | SONG PANHASETH |
| `Registration life cycle` | state machine with 4 states, events, and 3 guards | Sok Chungseang |
| `lab-06/state-table.md` | state transition table matching the diagram cell by cell | Sok Chungseang |
| `include/clubhub/registration_rules.hpp`, `src/registration_rules.cpp` | `Trigger`, `IllegalTransition`, `toString`, `next` switch | Sok Chungseang |
| `tests/registration_rules_test.cpp` | 8 GoogleTest cases (4 legal, 3 illegal, BR-03 24-hour guard) | Sok Chungseang |

## Inputs reused

| Input | Version / commit |
| :--- | :--- |
| `lab05/user-stories.md` | fd79f7c28e833fa759a473cf0c9b097e6585c918 |
| `lab05/use-case-register.md` | 48f3c8d9dcc56ce37898589d228a525838f66a93 |
| `lab05/srs.md` | 77b13dd7cc96d4104066c77048ac8a43958f2530 |
| `lab05/traceability.csv` | 0af65bc805d3c17aa7f1a7a86976e7fa8caa0348 |

## Change log

| Date | Change | Reason |
| :--- | :--- | :--- |
| 2026-12-28 | Lab-06 models, headers, state machine rules, tests, and exported diagrams created | Lab-06 |
| 2026-12-28 | Added Club and Student domain code, updated Event and CMake, added domain tests, and drafted a provisional consistency review; all 12 tests passed | Task 3 progress; diagram review, generator comparison, Event ID alignment, and team header commits remain pending |
| 2026-12-28 | Added Task 2 domain class diagram (`Club Hub domain classes`, version `Lab-06 v1.0`) and exported `.puml`/`.svg` to `docs/diagrams/` | Task 2 completed |
| 2026-12-29 | Added Challenge notes (`lab-06/challenge/notes.md`) and exported `Monthly report` and `Monthly report classes` diagrams (`.svg`) | Challenge progress |