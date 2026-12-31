// What a program needs from Arduino, for the Mac. Numbers are as large as they are on the chip.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#define long int
typedef uint8_t byte; typedef bool boolean;
#define HIGH 1
#define LOW 0
#define OUTPUT 3
#define DEC 10
#define HEX 16
#define OCT 8
#define BIN 2
static unsigned clock_us;
inline void delay(unsigned ms) { clock_us += ms * 1000; }
inline unsigned millis() { return clock_us / 1000; }
inline void pinMode(int, int) {}
static int levels[32];
inline void digitalWrite(int p, int v) { levels[p] = v; }
inline int digitalRead(int p) { return levels[p]; }
template<class A, class B, class C> inline auto constrain(A x, B l, C h) { return x < l ? l : x > h ? h : x; }
template<class A, class B> inline auto max(A a, B b) { return a > b ? a : b; }
template<class A, class B> inline auto min(A a, B b) { return a < b ? a : b; }
inline int map(int x, int a, int b, int c, int d) { return (x - a) * (d - c) / (b - a) + c; }
struct Port {
  void begin(int) {}
  explicit operator bool() { return true; }
  void digits(unsigned v, int b) { char t[33]; int n = 0; do { t[n++] = "0123456789ABCDEF"[v % b]; v /= b; } while (v); while (n) putchar(t[--n]); }
  void print(const char* s) { fputs(s, stdout); }
  void print(char c) { putchar(c); }
  void print(int v) { printf("%d", v); }
  void print(unsigned v) { printf("%u", v); }
  void print(size_t v) { printf("%zu", v); }
  void print(ptrdiff_t v) { printf("%td", v); }
  void print(bool v) { print((int)v); } void print(uint8_t v) { print((int)v); } void print(int8_t v) { print((int)v); } void print(short v) { print((int)v); } void print(uint16_t v) { print((int)v); }
  void print(int v, int b) { if (b == 10 && v < 0) { putchar('-'); v = -v; } digits(v, b); }
  void print(unsigned v, int b) { digits(v, b); } void print(size_t v, int b) { digits(v, b); }
  template<class T> void println(T v) { print(v); putchar('\n'); }
  template<class T> void println(T v, int b) { print(v, b); putchar('\n'); }
  void println() { putchar('\n'); }
};
static Port Serial;
void setup(); void loop();
int main() { setup(); for (int i = 0; i < 3; i++) loop(); }
