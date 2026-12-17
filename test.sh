#!/bin/sh
set -eu
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cc -std=c11 -Wall -Wextra -Werror slot.c -o "$dir/slot"
check() {
    expected=$1
    shift
    code=0
    "$dir/slot" "$@" >/dev/null 2>&1 || code=$?
    [ "$code" = "$expected" ] || { echo "Failed: $*"; exit 1; }
}
check 0 09:00 10:00 08:00 09:00 10:00 11:00
check 1 09:00 10:00 08:00 09:00 09:59 11:00
check 1 09:00 10:00 08:00 11:00
check 2 24:00 10:00 08:00 11:00
check 2 09:00 09:00 08:00 11:00
check 2 09:00 10:00 08:00 11:00 12:00 11:00
echo "6 checks passed"
