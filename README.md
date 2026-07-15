# FreeRTOS-QEMU — Official FreeRTOS on ARM Cortex-M3

![CI](https://github.com/SreeRaam10101/FreeRTOS-QEMU/actions/workflows/ci.yml/badge.svg)

The official FreeRTOS kernel (vendored as a git submodule, pinned to `V11.3.0`) running on
QEMU's ARM Cortex-M3 (`mps2-an385`) — the same board targeted by the companion
[from-scratch RTOS project](https://github.com/SreeRaam10101/RTOS).

Where that project proves "I can build an RTOS kernel from first principles," this project
proves the complementary skill: working *inside* a production kernel's codebase and API
surface, which is what most embedded/firmware jobs actually involve day to day.

## What's in here

- A hand-written board-support layer (vector table, reset handler, linker script) — modeled on
  FreeRTOS's official `CORTEX_MPS2_QEMU_IAR_GCC` demo, but with a correctness fix that demo's
  own linker script is missing (a proper flash-to-RAM `.data` copy).
- A periodic task via `vTaskDelayUntil()`.
- A producer/consumer pair over a real FreeRTOS queue (`xQueueCreate`/`xQueueSend`/`xQueueReceive`).

## Building and testing

```bash
make clean && make
./tests/m1_test.sh
```

Requires a full `arm-none-eabi-gcc` toolchain with newlib — see `CLAUDE.md` for why the
default Homebrew one on macOS won't work, and where to get one that does.

## Docs

- `docs/superpowers/specs/` — the design spec (includes a correction made after checking QEMU's
  actual source for what's really modeled on this board)
- `docs/superpowers/plans/` — the implementation plan
- `CLAUDE.md` — project status, toolchain provenance, relationship to the sibling project
