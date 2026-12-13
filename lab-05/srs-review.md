# SRS Review Checklist & Peer Review Report

**Reviewer Team:** CertifiedVibeCoder  
**Reviewed Team:** Crayon Munchers   
**Reviewed Document:** `clubhub/lab05/srs.md`  
**Standard:** ISO/IEC/IEEE 29148:2018  
**Review Date:** 2026-12-13

---

## 1. Review Checklist

| No. | Inspection Item | Result | Findings |
|---|---|---|---|
| 1 | Purpose and scope are clearly defined | Pass | Purpose and scope are provided. |
| 2 | Functional requirements are included | Fail | Section 3.2 is empty. |
| 3 | Usability requirements are measurable | Fail | Section 3.3 is empty. |
| 4 | Performance requirements are measurable | Fail | Section 3.4 is empty. |
| 5 | Reliability requirements are defined | Fail | Section 3.5 is empty. |
| 6 | Security and privacy requirements are included | Pass | Privacy and data protection requirements are provided. |
| 7 | Requirements are clear and non-duplicated | Fail | NFR-06 and NFR-20 overlap. |
| 8 | Requirements have verification methods | Partial | Verification methods are listed but lack detailed acceptance criteria. |
| 9 | Design constraints are specified | Pass | C++20, CMake, CSV/JSON and CLI are specified. |
| 10 | Assumptions and dependencies are documented | Pass | Assumptions and dependencies are provided. |

## 2. Review Findings and Recommendations

| Finding ID | Section | Problem | Recommendation |
|---|---|---|---|
| R-01 | 3.2 | Functional requirements are missing. | Add specific functional requirements with unique IDs. |
| R-02 | 3.3 | Usability requirements are missing. | Add measurable usability requirements. |
| R-03 | 3.4 | Performance requirements are missing. | Define measurable response-time requirements. |
| R-04 | 3.5 | Reliability requirements are missing. | Specify reliability and recovery requirements. |
| R-05 | 3.6 | NFR-06 and NFR-20 contain overlapping access-control rules. | Combine them or clarify their differences. |
| R-06 | 3.6 | Graduation-based deletion depends on graduation information, but its source is unclear. | Explain how graduation dates are obtained and verified. |
| R-07 | 3.6 | Email and SMS consent rules are not clearly distinguished. | Define separate consent rules for email and SMS. |
| R-08 | 3.6 | NFR-16 does not explain what happens to original attendance records after aggregation. | Specify whether original identified records are deleted. |
| R-09 | 3.7 | NFR-18 allows CSV or JSON without defining the selected format. | Specify the format or explain when each format is used. |
| R-10 | 4 | Verification methods lack detailed acceptance criteria. | Define how each requirement will be tested or inspected. |