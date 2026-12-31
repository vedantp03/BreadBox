#!/bin/bash
# Compares BreadBox's compiler and chip with the Mac's own compiler and processor.
#
#   blood build --release app.headless.main -o build/headless
#   firmware/language/compare.sh build/headless [COUNT]
#
# Writes expected.txt, the right answers to language.ino, and checks COUNT random programs (32 unless told otherwise).
set -euo pipefail
unset CDPATH

die() { echo "compare.sh: $*" >&2; exit 1; }

[[ $# -eq 1 || $# -eq 2 ]] || die "usage: firmware/language/compare.sh HEADLESS [COUNT]"
headless=$1
count=${2:-32}
[[ -x $headless ]] || die "no such program: $headless"
[[ $count =~ ^[0-9]+$ ]] || die "not a number: $count"
here=$(cd "$(dirname "$0")" && pwd -P)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

on_the_mac() {
    # What is undefined in C++ but not here: numbers that get too large start again from the other end.
    xcrun clang++ -std=c++20 -O1 -fwrapv -funsigned-char -w -Wno-error=parentheses -I"$here" -x c++ "$1" -o "$work/native"
    "$work/native"
}
on_the_chip() { "$headless" "$1" "$2" 2>"$work/errors" | sed -n 's/^[0-9.]*  serial  //p'; }

on_the_mac "$here/language.ino" >"$here/expected.txt"
on_the_chip "$here/language.ino" 1.9 >"$work/got" || { cat "$work/errors" >&2; die "language.ino didn't run"; }
diff "$here/expected.txt" "$work/got" || die "language.ino gives other answers"

answers=0
for ((seed = 1; seed <= count; seed++)); do
    python3 "$here/random_program.py" "$seed" >"$work/random.ino"
    on_the_mac "$work/random.ino" >"$work/want"
    on_the_chip "$work/random.ino" 1 >"$work/got" || { cat "$work/errors" >&2; die "the random program $seed didn't run"; }
    diff "$work/want" "$work/got" >&2 || die "the random program $seed gives other answers"
    answers=$((answers + $(wc -l <"$work/want")))
done
echo "language.ino and $count random programs with $answers answers: all the same"
