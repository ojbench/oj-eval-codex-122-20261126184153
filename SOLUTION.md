# Memo solution

`src.hpp` implements the interface using the judge-provided `event.h`.
The full specification is in the attachment PDFs under
`/workspace/data/122/memo/`; the README's problem statement is empty.

Each hour has a manually managed FIFO linked list. Adding an event appends
one node to its first reminder hour. Tick removes completed events, prints
notifications through virtual dispatch, and appends recurring reminders to
their next hour. Nodes are reused when rescheduled. Events remain owned by
the caller. No STL containers are used in the solution.

For D hours, E additions, and R reminder visits, total time is O(D + E + R)
and space is O(D + E). Reminders beyond the simulation duration are discarded.

## Local validation

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -fsanitize=address,undefined -g \
  -I. -I/workspace/data/122/memo tests/memo_test.cpp -o /tmp/memo_test
/tmp/memo_test
```

Passed: same-hour ordering, advance and recurring notifications, completion
cancellation, custom generator timing, and destruction with pending nodes.

The submission client was repaired by adding its missing `submit_code`
method, using the documented source-submission endpoint.

## Judge results

- Solution commit: `7750f4a208111aca40d54d5874b2802e3e94ceca`.
- Submission `879617`: Accepted, 100/100, all eight groups passed.
- Submission `879618`: Accepted, 100/100, all eight groups passed.
- Both requests initially timed out but later appeared in the submission
  list. A further request returned HTTP 502 without an additional submission
  appearing in the list. No further submissions were needed.
- All four event-category correctness groups and their memory-check groups
  passed. No repository changes were made while judging was in progress.
