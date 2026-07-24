# FreeRTOS-QEMU — Claude Memory

> Getting the real, production FreeRTOS kernel running on QEMU (ARM Cortex-M3,
> `mps2-an385`) — the same board as the from-scratch RTOS project at
> `/Users/raam/Desktop/Notes/LLM/RTOS`. That project hand-writes a tiny kernel
> to learn every line; this one proves the same board/toolchain workflow
> against a real, vendored, production-grade kernel (`FreeRTOS-Kernel` git
> submodule) instead.
> `docs/superpowers/` (spec + plan) is gitignored and not tracked in this repo;
> keep working design/plan docs there locally as before, they just won't be
> committed.

## Status

Both tasks complete, final-reviewed, and **now public on GitHub**
(`github.com/SreeRaam10101/FreeRTOS-QEMU`) with passing CI:

| Task | Description | Status |
|------|-------------|--------|
| 1 | Bootstrap — FreeRTOS boots on QEMU, `hello_task` prints repeatedly | done |
| 2 | Periodic task + producer/consumer queue demo | done |
| 3 | Docs (this file + `tests/README.md`) + public repo + CI + `README.md` | done |

`tests/m1_test.sh` is the current pass/fail gate against `HEAD`. See
`tests/README.md` for why `tests/m0_test.sh` is expected to fail now.

**CI note:** `.github/workflows/ci.yml` does NOT use the local `~/opt/`
toolchain below — Ubuntu's `apt-get install gcc-arm-none-eabi` bundles
newlib properly (unlike the macOS Homebrew formula), so CI just apt-installs
it and overrides the Makefile's local path via `make CROSS=arm-none-eabi-`
(GNU Make command-line variables win over any value set inside the
Makefile — no Makefile edits needed for CI to work). Verified green by
watching the actual run (`gh run watch --exit-status`), not just pushing
the workflow file.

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

## Next steps (career-development roadmap, spans repos)

This project was step 3 of a broader embedded/firmware roadmap (see the
sibling RTOS project's `CLAUDE.md` for the original discussion). Remaining,
roughly in priority order:

1. **Zephyr** — a second production RTOS, deliberately deferred until this
   FreeRTOS work was done, so CMake/Kconfig/devicetree wasn't learned at the
   same time as FreeRTOS's much simpler Makefile-based build. Likely its own
   sibling repo, same board-comparison approach if QEMU supports it.
2. Real Raspberry Pi Pico hardware (not yet ordered as of this writing) —
   unlocks real GPIO/I2C/SPI peripheral-driver work that QEMU's `mps2-an385`
   can't provide (its GPIO is an unimplemented stub — see this project's
   spec for how that was discovered and why the demo uses a periodic UART
   task instead of GPIO).
3. Tickless idle / low-power work.
4. MISRA-C static analysis pass (lower priority — not targeting a specific
   safety-critical industry currently).

## Conventions

- Keep explanations brief.
- No `Co-Authored-By: Claude` trailer in commits (project-wide convention,
  matches the sibling RTOS project).
