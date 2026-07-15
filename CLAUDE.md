# FreeRTOS-QEMU — Claude Memory

> Getting the real, production FreeRTOS kernel running on QEMU (ARM Cortex-M3,
> `mps2-an385`) — the same board as the from-scratch RTOS project at
> `/Users/raam/Desktop/Notes/LLM/RTOS`. That project hand-writes a tiny kernel
> to learn every line; this one proves the same board/toolchain workflow
> against a real, vendored, production-grade kernel (`FreeRTOS-Kernel` git
> submodule) instead.
> Spec: `docs/superpowers/specs/2026-07-13-freertos-qemu-design.md`.
> Plan: `docs/superpowers/plans/2026-07-14-freertos-qemu-bootstrap.md`.

## Status

Both tasks complete:

| Task | Description | Status |
|------|-------------|--------|
| 1 | Bootstrap — FreeRTOS boots on QEMU, `hello_task` prints repeatedly | done |
| 2 | Periodic task + producer/consumer queue demo | done |

`tests/m1_test.sh` is the current pass/fail gate against `HEAD`. See
`tests/README.md` for why `tests/m0_test.sh` is expected to fail now.

## Toolchain — the non-obvious dependency

The machine's default `arm-none-eabi-gcc` (Homebrew, used by the sibling
from-scratch RTOS project) was built `--without-headers` — a bare bootstrap
compiler with **no libc at all**. That's fine for the sibling project (it
never includes a single libc header), but the real FreeRTOS-Kernel source
genuinely needs `stdlib.h`, `string.h`, `memcpy`, `memset`, etc., which that
compiler cannot provide.

Fix: the full Arm GNU Toolchain 15.2.Rel1 (with newlib) was downloaded
directly from Arm and extracted (no sudo) to:

```
~/opt/arm-gnu-toolchain-15.2.rel1-darwin-arm64-arm-none-eabi/
```

Download URL (if `~/opt/` is ever wiped, this is how to get it back):

```
https://armkeil.blob.core.windows.net/developer/files/downloads/gnu/15.2.rel1/binrel/arm-gnu-toolchain-15.2.rel1-darwin-arm64-arm-none-eabi.tar.xz
```

The `Makefile`'s `CROSS` variable points directly at that path's
`bin/arm-none-eabi-` prefix. The existing Homebrew `arm-none-eabi-gcc`/
`arm-none-eabi-gdb` are untouched and still used by the sibling project —
nothing here modifies them.

## Build / test

```
make clean && make
./tests/m1_test.sh
```

## Conventions

- Keep explanations brief.
- No `Co-Authored-By: Claude` trailer in commits (project-wide convention,
  matches the sibling RTOS project).
