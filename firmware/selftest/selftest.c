// Checks the processor: runs every calculating, comparing, loading and storing instruction on awkward numbers
// and prints one hash for each.
//
// The same file also builds as an ordinary Mac program, where plain C works the answers out instead of the
// instructions. What that program prints is what the chip has to print: see firmware/selftest/expected.txt.
#include <stdint.h>

#ifdef __riscv
#include "../common/registers.h"

static void print(const char *text)
{
    for (; *text != '\0'; text++) {
        while (UART_TX_WAITING(UART0_STATUS) >= 126) { }
        UART0_FIFO = (uint32_t)*text;
    }
}

#define TWO(name, instruction, answer) \
    static uint32_t name(uint32_t a, uint32_t b) { uint32_t r; __asm__(instruction " %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
#define ONE(name, instruction, constant, answer) \
    static uint32_t name(uint32_t a, uint32_t b) { uint32_t r; (void)b; __asm__(instruction " %0, %1, " #constant : "=r"(r) : "r"(a)); return r; }
#define BRANCH(name, instruction, answer) \
    static uint32_t name(uint32_t a, uint32_t b) { uint32_t r; __asm__("li %0, 1\n" instruction " %1, %2, 1f\nli %0, 0\n1:" : "=&r"(r) : "r"(a), "r"(b)); return r; }
#define LOAD(name, instruction, offset, answer) \
    static uint32_t name(uint32_t a, uint32_t b) { uint32_t r, m[2] = {a, b}; __asm__(instruction " %0, " #offset "(%1)" : "=r"(r) : "r"(m), "m"(m)); return r; }
#define STORE(name, instruction, offset, answer) \
    static uint32_t name(uint32_t a, uint32_t b) { uint32_t m[2] = {a, a}; __asm__(instruction " %1, " #offset "(%2)" : "+m"(m) : "r"(b), "r"(m)); return m[0] * 31 + m[1]; }
#else
#include <stdio.h>
static void print(const char *text) { fputs(text, stdout); }
#define TWO(name, instruction, answer) static uint32_t name(uint32_t a, uint32_t b) { return (uint32_t)(answer); }
#define ONE(name, instruction, constant, answer) static uint32_t name(uint32_t a, uint32_t b) { const int32_t k = constant; (void)b; (void)k; return (uint32_t)(answer); }
#define BRANCH TWO
#define LOAD(name, instruction, offset, answer) static uint32_t name(uint32_t a, uint32_t b) { const uint64_t m = a | (uint64_t)b << 32; return (uint32_t)(answer); }
#define STORE(name, instruction, offset, answer) static uint32_t name(uint32_t a, uint32_t b) { const uint64_t m = answer; return (uint32_t)m * 31 + (uint32_t)(m >> 32); }
#endif

#define S(x) ((int32_t)(x))
#define WIDE(a) ((uint64_t)(a) | (uint64_t)(a) << 32)
#define PUT(mask, at) ((WIDE(a) & ~((uint64_t)(mask) << (at))) | (uint64_t)(b & (mask)) << (at))

TWO(op_add, "add", a + b)
TWO(op_sub, "sub", a - b)
TWO(op_sll, "sll", a << (b & 31))
TWO(op_slt, "slt", S(a) < S(b))
TWO(op_sltu, "sltu", a < b)
TWO(op_xor, "xor", a ^ b)
TWO(op_srl, "srl", a >> (b & 31))
TWO(op_sra, "sra", S(a) >> (b & 31))
TWO(op_or, "or", a | b)
TWO(op_and, "and", a & b)
TWO(op_mul, "mul", a * b)
TWO(op_mulh, "mulh", (int64_t)S(a) * S(b) >> 32)
TWO(op_mulhsu, "mulhsu", (int64_t)S(a) * (int64_t)(uint64_t)b >> 32)
TWO(op_mulhu, "mulhu", (uint64_t)a * b >> 32)
// The specification fixes the answers C leaves open: dividing by zero, and the smallest number by -1.
TWO(op_div, "div", b == 0 ? -1 : a == 0x80000000 && b == 0xFFFFFFFF ? S(a) : S(a) / S(b))
TWO(op_divu, "divu", b == 0 ? 0xFFFFFFFF : a / b)
TWO(op_rem, "rem", b == 0 ? S(a) : a == 0x80000000 && b == 0xFFFFFFFF ? 0 : S(a) % S(b))
TWO(op_remu, "remu", b == 0 ? a : a % b)
ONE(op_addi, "addi", -2048, a + (uint32_t)k)
ONE(op_slti, "slti", -1, S(a) < k)
ONE(op_sltiu, "sltiu", -1, a < (uint32_t)k)
ONE(op_xori, "xori", -1366, a ^ (uint32_t)k)
ONE(op_ori, "ori", 1365, a | (uint32_t)k)
ONE(op_andi, "andi", -256, a & (uint32_t)k)
ONE(op_slli, "slli", 7, a << k)
ONE(op_srli, "srli", 31, a >> k)
ONE(op_srai, "srai", 13, S(a) >> k)
BRANCH(op_beq, "beq", a == b)
BRANCH(op_bne, "bne", a != b)
BRANCH(op_blt, "blt", S(a) < S(b))
BRANCH(op_bge, "bge", S(a) >= S(b))
BRANCH(op_bltu, "bltu", a < b)
BRANCH(op_bgeu, "bgeu", a >= b)
LOAD(op_lb, "lb", 3, (int8_t)(m >> 24))
LOAD(op_lbu, "lbu", 5, (uint8_t)(m >> 40))
LOAD(op_lh, "lh", 2, (int16_t)(m >> 16))
LOAD(op_lhu, "lhu", 6, (uint16_t)(m >> 48))
LOAD(op_lw, "lw", 4, m >> 32)
LOAD(op_lw_unaligned, "lw", 1, m >> 8)
STORE(op_sb, "sb", 5, PUT(0xFFu, 40))
STORE(op_sh, "sh", 2, PUT(0xFFFFu, 16))
STORE(op_sw, "sw", 4, PUT(0xFFFFFFFFu, 32))
STORE(op_sw_unaligned, "sw", 3, PUT(0xFFFFFFFFu, 24))

static const struct { const char *name; uint32_t (*run)(uint32_t, uint32_t); } OPERATIONS[] = {
    {"add", op_add}, {"sub", op_sub}, {"sll", op_sll}, {"slt", op_slt}, {"sltu", op_sltu}, {"xor", op_xor}, {"srl", op_srl},
    {"sra", op_sra}, {"or", op_or}, {"and", op_and}, {"mul", op_mul}, {"mulh", op_mulh}, {"mulhsu", op_mulhsu},
    {"mulhu", op_mulhu}, {"div", op_div}, {"divu", op_divu}, {"rem", op_rem}, {"remu", op_remu}, {"addi", op_addi},
    {"slti", op_slti}, {"sltiu", op_sltiu}, {"xori", op_xori}, {"ori", op_ori}, {"andi", op_andi}, {"slli", op_slli},
    {"srli", op_srli}, {"srai", op_srai}, {"beq", op_beq}, {"bne", op_bne}, {"blt", op_blt}, {"bge", op_bge},
    {"bltu", op_bltu}, {"bgeu", op_bgeu}, {"lb", op_lb}, {"lbu", op_lbu}, {"lh", op_lh}, {"lhu", op_lhu}, {"lw", op_lw},
    {"lw unaligned", op_lw_unaligned}, {"sb", op_sb}, {"sh", op_sh}, {"sw", op_sw}, {"sw unaligned", op_sw_unaligned},
};

static const uint32_t NUMBERS[] = {
    0, 1, 2, 3, 7, 31, 32, 33, 0x7F, 0x80, 0xFF, 0x7FFF, 0x8000, 0xFFFF, 0x12345678, 0x55555555, 0x7FFFFFFF,
    0x80000000, 0x80000001, 0x89ABCDEF, 0xAAAAAAAA, 0xFFFF8000, 0xFFFFFF80, 0xFFFFFFFE, 0xFFFFFFFF,
};
#define COUNT(array) (sizeof(array) / sizeof((array)[0]))

// Starts with a value in RAM, so this also checks that the start code copies such variables from flash.
static uint32_t hash_start = 0x811C9DC5;

int main(void)
{
    for (uint32_t i = 0; i < COUNT(OPERATIONS); i++) {
        uint32_t hash = hash_start;
        for (uint32_t a = 0; a < COUNT(NUMBERS); a++)
            for (uint32_t b = 0; b < COUNT(NUMBERS); b++)
                hash = (hash ^ OPERATIONS[i].run(NUMBERS[a], NUMBERS[b])) * 0x01000193;
        char digits[9];
        for (int d = 0; d < 8; d++) digits[d] = "0123456789abcdef"[hash >> (28 - 4 * d) & 15];
        digits[8] = '\0';
        print(OPERATIONS[i].name);
        print(" ");
        print(digits);
        print("\n");
    }
    print("done\n");
#ifdef __riscv
    for (;;) { }
#endif
    return 0;
}
