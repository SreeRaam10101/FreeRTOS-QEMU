#!/usr/bin/env bash
set -uo pipefail

ELF="build/firmware.elf"
LOG="build/m0_output.log"

mkdir -p build
qemu-system-arm -M mps2-an385 -kernel "$ELF" -nographic > "$LOG" 2>&1 &
QEMU_PID=$!
sleep 3
kill "$QEMU_PID" 2>/dev/null
wait "$QEMU_PID" 2>/dev/null

CLEAN_LOG=$(tr -d '\r' < "$LOG" 2>/dev/null)
COUNT=$(echo "$CLEAN_LOG" | grep -c '^FreeRTOS: hello_task alive$')
COUNT=${COUNT:-0}

echo "hello_task count: $COUNT"

if [ "$COUNT" -lt 2 ]; then
    echo "FAIL: expected >=2 occurrences of hello_task output, got $COUNT"
    cat "$LOG"
    exit 1
fi

echo "PASS: FreeRTOS boots and hello_task runs repeatedly ($COUNT times)"
exit 0
