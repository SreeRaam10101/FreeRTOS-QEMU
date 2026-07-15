#!/usr/bin/env bash
set -uo pipefail

ELF="build/firmware.elf"
LOG="build/m1_output.log"

mkdir -p build
qemu-system-arm -M mps2-an385 -kernel "$ELF" -nographic > "$LOG" 2>&1 &
QEMU_PID=$!
sleep 3
kill "$QEMU_PID" 2>/dev/null
wait "$QEMU_PID" 2>/dev/null

CLEAN_LOG=$(tr -d '\r' < "$LOG" 2>/dev/null)

PERIODIC_COUNT=$(echo "$CLEAN_LOG" | grep -c '^periodic: tick=')
PERIODIC_COUNT=${PERIODIC_COUNT:-0}

VALUES=$(echo "$CLEAN_LOG" | grep '^consumer: received=' | sed 's/^consumer: received=//')
CONSUMER_COUNT=$(echo "$VALUES" | grep -c '^[0-9]')
CONSUMER_COUNT=${CONSUMER_COUNT:-0}

echo "periodic releases: $PERIODIC_COUNT"
echo "consumer receives: $CONSUMER_COUNT"

FAIL=0

if [ "$PERIODIC_COUNT" -lt 5 ]; then
    echo "FAIL: expected >=5 periodic releases in ~3s (200ms period), got $PERIODIC_COUNT"
    FAIL=1
fi

if [ "$CONSUMER_COUNT" -lt 10 ]; then
    echo "FAIL: expected >=10 consumer receives in ~3s (100ms producer period), got $CONSUMER_COUNT"
    FAIL=1
fi

EXPECTED=1
while IFS= read -r v; do
    if [ "$v" != "$EXPECTED" ]; then
        echo "FAIL: expected received=$EXPECTED next, got $v -- queue values not strictly sequential"
        FAIL=1
        break
    fi
    EXPECTED=$((EXPECTED + 1))
done <<< "$VALUES"

if [ "$FAIL" -eq 1 ]; then
    cat "$LOG"
    exit 1
fi

echo "PASS: periodic task released $PERIODIC_COUNT times; queue delivered $CONSUMER_COUNT values strictly sequential 1..$CONSUMER_COUNT"
exit 0
