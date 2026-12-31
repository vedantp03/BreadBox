"""Prints a program that calculates with random numbers and prints every answer: random_program.py SEED"""
import random
import sys

R = random.Random(int(sys.argv[1]))
VARIABLES = {
    "i0": "int", "i1": "int", "u0": "unsigned", "u1": "unsigned long", "l0": "long", "b0": "byte", "c0": "char",
    "t0": "int8_t", "x0": "signed char", "s0": "int16_t", "w0": "uint16_t", "yes": "bool",
}
LISTS = {"ai": "int", "ab": "byte", "as": "int16_t"}
PLAIN = "+ - * & | ^".split()
COMPARING = "< > <= >= == !=".split()
KINDS = ["int", "unsigned", "byte", "char", "int8_t", "int16_t", "uint16_t", "bool"]
CHANGING = "= += -= *= &= |= ^=".split()
# Each of these has a function that changes it as well.
CHANGED = ["i0", "u0", "b0", "x0", "s0"]


def number():
    return R.choice([
        str(R.randint(0, 20)), str(R.randint(0, 20)), hex(R.getrandbits(32)), str(R.getrandbits(31)),
        f"{R.getrandbits(32)}U", f"K{R.randint(0, 2)}", f"'{R.choice('azAZ09')}'",
    ])


def calculation(depth):
    """In brackets everywhere, so only what each operator does matters."""
    if depth == 0 or R.random() < 0.12:
        kind = R.random()
        if kind < 0.35:
            return number()
        if kind < 0.85:
            return R.choice(list(VARIABLES))
        return f"{R.choice(list(LISTS))}[{calculation(max(depth - 1, 0))} & 3]"
    a, b = calculation(depth - 1), calculation(depth - 1)
    kind = R.random()
    if kind < 0.39:
        return f"({a} {R.choice(PLAIN)} {b})"
    if kind < 0.45:
        return R.choice([f"min({a}, {b})", f"max({a}, {b})", f"constrain({a}, {b}, {calculation(depth - 1)})"])
    if kind < 0.55:
        return f"({a} {R.choice(['<<', '>>'])} ({b} & 31))"
    if kind < 0.63:
        return f"({a} {R.choice('/%')} (({b} & 1023) | 1))"
    if kind < 0.78:
        return f"({a} {R.choice(COMPARING)} {b})"
    if kind < 0.83:
        return f"({a} {R.choice(['&&', '||'])} {b})"
    if kind < 0.88:
        return f"({a} ? {b} : {calculation(depth - 1)})"
    if kind < 0.94:
        return f"({R.choice('-~!')}{a})"
    if kind < 0.97:
        return R.choice([f"({R.choice(KINDS)}){a}", f"({R.choice(KINDS)}({a}) {R.choice(PLAIN)} {b})"])
    return f"{R.choice(['minus', 'times'])}({a}, {b})"


def without_brackets(length):
    """Tests which operator goes first."""
    return calculation(0) + "".join(f" {R.choice(PLAIN + COMPARING + ['&&', '||'])} {calculation(0)}" for _ in range(length))


def step():
    kind = R.random()
    if kind < 0.6:
        return f"Serial.println((unsigned)({calculation(R.randint(1, 5))}));"
    if kind < 0.75:
        return f"Serial.println((unsigned)({without_brackets(R.randint(2, 7))}));"
    target = R.choice([v for v in VARIABLES if v != "yes"] + [f"ai[{R.randint(0, 3)}]", "ab[i0 & 3]", "as[u0 & 3]"])
    if kind < 0.88:
        return f"{target} {R.choice(CHANGING)} {calculation(R.randint(0, 3))}; Serial.println((int){target});"
    if kind < 0.91:
        name = R.choice(CHANGED)
        return f"{name} {R.choice(CHANGING)} change_{name}({calculation(R.randint(0, 2))}); Serial.println((int){name});"
    if kind < 0.93:
        name = R.choice(list(LISTS))
        return f"{name}[turn()] {R.choice(CHANGING)} turn(); " + " ".join(f"Serial.println((int){name}[{i}]);" for i in range(4))
    return f"Serial.println((int){R.choice([target + '++', target + '--', '++' + target, '--' + target])}); Serial.println((int){target});"


print("#include <Arduino.h>")
print(f"const int K0 = {R.randint(-99, 99)}; const unsigned K1 = {R.getrandbits(32)}U; const byte K2 = {R.randint(0, 255)};")
for name, kind in VARIABLES.items():
    print(f"{kind} {name} = (unsigned){R.getrandbits(32)}U;")
for name, kind in LISTS.items():
    print(f"{kind} {name}[4];")
print("int minus(int a, unsigned b) { return a - (int)b; }")
print("unsigned times(byte a, int b) { return a * b; }")
for name in CHANGED:
    print(f"int change_{name}(int by) {{ {name} += by; return {name} ^ by; }}")
print("int turn() { i1++; return i1 & 3; }")
PARTS = 9
for part in range(PARTS):
    print(f"void part{part}() {{")
    if part == 0:
        for i in range(4):
            print(f"  ai[{i}] = (int){R.getrandbits(32)}U; ab[{i}] = {R.randint(0, 255)}; as[{i}] = {R.randint(-32768, 32767)};")
    for _ in range(30):
        print("  " + step())
    print("}")
print("void setup() { " + " ".join(f"part{part}();" for part in range(PARTS)) + " }")
print("void loop() { delay(1000000); }")
