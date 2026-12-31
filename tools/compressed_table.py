#!/usr/bin/env python3
"""Asks LLVM what every 2-byte RISC-V instruction means, as a check that owes nothing to the emulator.

    tools/compressed_table.py OUT     writes 65,536 little-endian words: the 4-byte instruction that each
                                      2-byte value stands for on an RV32IMC processor, or 0 if none

The hash it prints is the one in pkg/rv32/expand_tests.blood. Needs Homebrew's LLVM, or LLVM_BIN.
"""
import os, re, struct, subprocess, sys, tempfile

LLVM = os.environ.get("LLVM_BIN", "/opt/homebrew/opt/llvm/bin")
ATTRS = "+m,+c,+zicsr"


def run(*args):
    return subprocess.run(args, check=True, capture_output=True, text=True).stdout


def text_section(obj, work):
    out = os.path.join(work, "text.bin")
    run(f"{LLVM}/llvm-objcopy", "-O", "binary", "-j", ".text", obj, out)
    with open(out, "rb") as f:
        return f.read()


def main():
    with tempfile.TemporaryDirectory() as work:
        halves = [h for h in range(0x10000) if h & 3 != 3]
        asm, obj = os.path.join(work, "a.s"), os.path.join(work, "a.o")
        with open(asm, "w") as f:
            f.write("".join(f".insn 2, {h}\n" for h in halves))
        run(f"{LLVM}/llvm-mc", "-triple=riscv32", f"-mattr={ATTRS}", "-filetype=obj", asm, "-o", obj)
        listing = run(f"{LLVM}/llvm-objdump", "-d", "-M", "no-aliases", f"--mattr={ATTRS}", obj)
        plain = run(f"{LLVM}/llvm-objdump", "-d", f"--mattr={ATTRS}", obj)

        def parse(text):
            found = {}
            for line in text.splitlines():
                m = re.match(r"\s*([0-9a-f]+):\s+([0-9a-f]{4})\s+(\S.*)$", line)
                if m:
                    found[int(m[1], 16)] = (int(m[2], 16), m[3].strip())
            return found

        exact, friendly = parse(listing), parse(plain)
        source, kept = [".option norvc", ".option norelax"], []
        for at, (half, ins) in friendly.items():
            if "<unknown>" in ins or ins.startswith((".", "<")):
                continue
            ins = re.sub(r"\s*<[^>]*>", "", ins)
            # Jumps are listed with the address they go to: turn that back into a distance.
            m = re.match(r"(j|jal|beqz|bnez)\s+(.*?)(0x[0-9a-f]+)$", ins)
            if m:
                distance = (int(m[3], 16) - at + 2**31) % 2**32 - 2**31
                ins = f"{m[1]} {m[2]}.+({distance})"
            # Hints: they change nothing, and LLVM lists them by their short name.
            ins = re.sub(r"^c\.nop\s+(\S+)$", r"addi zero, zero, \1", ins)
            ins = re.sub(r"^c\.(addi|slli|srli|srai)\s+(\w+), (\S+)$", r"\1 \2, \2, \3", ins)
            ins = re.sub(r"^c\.li\s+(\w+), (\S+)$", r"addi \1, zero, \2", ins)
            ins = re.sub(r"^c\.lui\s+(\w+), (\S+)$", r"lui \1, \2", ins)
            ins = re.sub(r"^c\.mv\s+(\w+), (\w+)$", r"add \1, zero, \2", ins)
            ins = re.sub(r"^c\.add\s+(\w+), (\w+)$", r"add \1, \1, \2", ins)
            # The specification defines a copy as an add. LLVM lists it as `mv`, which it would build differently.
            ins = re.sub(r"^mv\s+(\w+), (\w+)$", r"add \1, zero, \2", ins)
            hint = re.match(r"^c\.ntl\.(p1|pall|s1|all)$", ins)
            if hint:
                ins = "add zero, zero, " + {"p1": "x2", "pall": "x3", "s1": "x4", "all": "x5"}[hint[1]]
            if ins == "unimp" or ins.startswith("c."):
                ins = "#left out: " + ins
            source.append(ins)
            kept.append((half, ins, exact[at][1]))
        hints = [k for k in kept if k[1].startswith("#")]
        kept = [k for k in kept if not k[1].startswith("#")]
        source = source[:2] + [k[1] for k in kept]
        with open(asm, "w") as f:
            f.write("\n".join(source) + "\n")
        run(f"{LLVM}/llvm-mc", "-triple=riscv32", "-mattr=+m,+c,+zicsr", "-filetype=obj", asm, "-o", obj)
        words = struct.unpack(f"<{len(kept)}I", text_section(obj, work))
    table = [0] * 0x10000
    for (half, _, _), word in zip(kept, words):
        table[half] = word
    data = struct.pack("<65536I", *table)
    with open(sys.argv[1], "wb") as f:
        f.write(data)
    hash = 0xCBF29CE484222325
    for byte in data:
        hash = (hash ^ byte) * 0x100000001B3 % 2**64
    print(f"{sum(word != 0 for word in table)} valid, {len(hints)} left out, FNV-1a hash {hash:#018x}")
    for half, ins, _ in hints[:20]:
        print(f"  {half:#06x} {ins[1:]}")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main()
