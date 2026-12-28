# Registration State Transition Table 

Initial state (`[*]`) on `register`:
- `[seat free]` → `Registered`
- `[event full]` → `Waitlisted`

| Current State | `SeatFreed` | `Cancel` | `CheckIn` |
|---|---|---|---|
| **Registered** | illegal | `Cancelled` `[start - now >= 24 h]` | `CheckedIn` |
| **Waitlisted** | `Registered` | `Cancelled` `[start - now >= 24 h]` | illegal |
| **Cancelled** | illegal | illegal | illegal |
| **CheckedIn** | illegal | illegal | illegal |