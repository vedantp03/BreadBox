#!/bin/bash
# Compiles a program for the ESP32-C3 into a file that can be flashed to a real board.
#
#   firmware/build.sh NAME        makes firmware/NAME/NAME.bin from firmware/NAME/NAME.c
#
# Needs Homebrew's LLVM (`brew install llvm`) and an ld.lld. The one inside a Rust toolchain works.
# To put the result on a real C3 (chip revision 3 or newer): esptool write-flash 0 firmware/NAME/NAME.bin
set -euo pipefail
unset CDPATH

die() { echo "build.sh: $*" >&2; exit 1; }

[[ $# -eq 1 ]] || die "usage: firmware/build.sh NAME"
here=$(cd "$(dirname "$0")" && pwd -P)
name=$1
source=$here/$name/$name.c
[[ -f $source ]] || die "no such program: $source"

llvm=${LLVM_BIN:-/opt/homebrew/opt/llvm/bin}
[[ -x $llvm/clang ]] || die "no clang in $llvm: run \`brew install llvm\`, or set LLVM_BIN"
lld=${LLD:-$(command -v ld.lld || true)}
if [[ -z $lld ]] && command -v rustc >/dev/null; then
    root=$(rustc --print sysroot)
    lld=$(find "$root/lib/rustlib" -path '*/gcc-ld/ld.lld' -print -quit)
fi
[[ -n $lld ]] || die "no ld.lld found: run \`brew install lld\`, or set LLD"

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
flags=(--target=riscv32-unknown-none-elf -march=rv32imc_zicsr -mabi=ilp32)
"$llvm/clang" "${flags[@]}" -std=c17 -Os -Wall -Wextra -Werror -ffreestanding -fno-pic -ffunction-sections -c "$source" -o "$work/main.o"
"$llvm/clang" "${flags[@]}" -c "$here/common/start.S" -o "$work/start.o"
"$lld" --gc-sections -T "$here/common/c3.ld" "$work/start.o" "$work/main.o" -o "$work/$name.elf"
"$llvm/llvm-objcopy" -O binary --gap-fill 0xff "$work/$name.elf" "$work/$name.bin" 2>"$work/objcopy.log" || { cat "$work/objcopy.log" >&2; exit 1; }
[[ ${KEEP_ELF:-} ]] && cp "$work/$name.elf" "$KEEP_ELF"
cp "$work/$name.bin" "$here/$name/$name.bin"
if [[ $name == selftest ]]; then
    # The right answers come from the Mac's own processor.
    "$llvm/clang" -std=c17 -O2 -Wall -Wextra -Werror "$source" -o "$work/native"
    "$work/native" >"$here/$name/expected.txt"
fi
echo "made firmware/$name/$name.bin ($(stat -f %z "$here/$name/$name.bin") bytes)"
