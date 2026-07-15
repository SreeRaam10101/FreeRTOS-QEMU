# Tests

Each `tests/mN_test.sh` is a **point-in-time regression check** for the demo
that existed in `app/main.c` at that task's merge commit — not a permanent
suite where every script passes simultaneously against the current tree.

This project has only two tasks, and Task 2's demo overwrote Task 1's
`main.c`:

| Script | Task | Demo | Status against current HEAD |
|--------|------|------|------------------------------|
| `m0_test.sh` | 1 | Bare boot — `hello_task` prints repeatedly | stale, expected to fail |
| `m1_test.sh` | 2 | Periodic task + producer/consumer queue | expected to pass |

To verify Task 1's test, check out its merge commit in a scratch worktree,
rebuild there (`make clean && make`), and run `tests/m0_test.sh` from there.
