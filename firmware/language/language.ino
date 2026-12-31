// Language
// Uses everything a BreadBox program can be made of. compare.sh gets the right answers from the Mac's compiler.
#include <Arduino.h>
#define LED 4
#define TWICE_LED (LED * 2)
#define PAUSE 2 /* minutes */ * 60 * 1000
#define LIGHT /* the pin */ 4 // and more
#define LONG_PAUSE 3 /* this one
  goes on below */ * PAUSE /**/
const int SIZE = 5;
const unsigned long BIG = 4000000000;
int counter = 10, other = -3;
unsigned long total = SIZE * 100UL;
int squares[SIZE];
const int primes[] = { 2, 3, 5, 7, 11, };
byte small[4] = { 250, 251 };
char word_[] = "hello";
const char* text = "café \"quoted\"\t|";
bool flag = true;
int twice(int x);
int from_call = twice(21);
enum Mode { SLOW, FAST = 7, FASTER };
Mode mode = FAST;
long negative = -2147483647 - 1;

int twice(int x) { return x * 2; }
int add(int a, int b, int c) { return a * 100 + b * 10 + c; }
int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
bool noisy(const char* name, bool result) { Serial.print(name); return result; }
int sum(const int values[], int count) { int s = 0; for (int i = 0; i < count; i++) s += values[i]; return s; }
void fill(int* list, int count) { for (int i = 0; i < count; ++i) list[i] = i * i; }
unsigned mix(unsigned a) { a ^= a << 13; a ^= a >> 17; a ^= a << 5; return a; }
int next() { static int n = 5; n++; return n; }
void nothing() {}
int hits = 0;
int hit() { hits++; return 10; }
int turn() { hits++; return hits; }
int other_text() { text = "XY"; return 1; }
char upper(char c) { if (c >= 'a' && c <= 'z') return c - 'a' + 'A'; return c; }

void kinds() {
  byte b = 255; b++; Serial.println(b);
  b -= 1; Serial.println(b);
  int8_t t = 127; t++; Serial.println(t);
  int16_t s = 32767; s += 2; Serial.println(s);
  uint16_t u = 0; u--; Serial.println(u);
  bool yes = 42; Serial.println(yes);
  char c = 'A' + 2; Serial.println(c);
  Serial.println((int)c); Serial.println((char)66); Serial.println((byte)300); Serial.println(int('z'));
  unsigned int x = 5; Serial.println(x - 6); Serial.println(-1 < 5u); Serial.println(-1 < 5);
  Serial.println(BIG); Serial.println(BIG / 3); Serial.println(BIG % 7); Serial.println((long)BIG);
  Serial.println(negative); Serial.println(-7 / 2); Serial.println(-7 % 2); Serial.println(-7 >> 1);
  int d = -7; int two = 2; Serial.println(d / two); Serial.println(d % two); Serial.println(d >> 1); Serial.println((unsigned)d >> 28);
  Serial.println(1 << 31); Serial.println(1u << 31); Serial.println(~0); Serial.println(!5); Serial.println(!0);
  Serial.println(255, HEX); Serial.println(-1, HEX); Serial.println(10, BIN); Serial.println(64, OCT); Serial.println(9, DEC);
  int ten = 10; Serial.println(-5, DEC); Serial.println(d, ten); Serial.println(negative, DEC); Serial.println(t, DEC); Serial.println(BIG, DEC); Serial.print(-5, DEC); Serial.println(); Serial.println(-5, OCT);
  Serial.println((int('z') - 97) * 2); Serial.println((byte(d) + 1) % 8); Serial.println((int)(byte(d))); Serial.println((unsigned(d) >> 28) + (Mode(7) == FAST));
  signed char tiny = -5; Serial.println(tiny < 0); Serial.println((int)tiny); Serial.println(tiny); tiny -= 124; Serial.println(tiny); char signed turned = 200; Serial.println(turned);
  Serial.println(0x1F + 0b101 + 010); Serial.println(sizeof(int)); Serial.println(sizeof(squares) / sizeof(squares[0])); Serial.println(sizeof(small));
}

void flow() {
  for (int i = 0, j = 10; i < j; i += 3, j--) { Serial.print(i); Serial.print(','); Serial.print(j); Serial.print(' '); }
  Serial.println();
  int i = 0;
  while (true) { i++; if (i == 3) continue; if (i > 6) break; Serial.print(i); }
  Serial.println();
  do { i--; Serial.print(i); } while (i > 3);
  Serial.println();
  for (int k = 0; k < 9; k++) {
    switch (k) {
      case 0: Serial.print("zero "); break;
      case 1: Serial.print("one-then-");
      case 2: Serial.print("two "); break;
      default: if (k == 7) continue; Serial.print("other "); break;
      case 'a' - 92: Serial.print("five "); { int z = k; Serial.print(z); } break;
      case FAST + 1: Serial.print("eight"); return;
    }
    Serial.print("| ");
  }
}

void logic() {
  if (noisy("a", false) && noisy("b", true)) Serial.println("no"); else Serial.println(" and");
  if (noisy("c", true) || noisy("d", true)) Serial.println(" or");
  bool r = noisy("e", true) && !noisy("f", false) && noisy("g", true); Serial.println(r);
  int x = 5; int y = x > 3 ? x < 5 ? 1 : 2 : 3; Serial.println(y);
  Serial.println(x > 3 ? "big" : "small"); Serial.println(x == 5 & x != 4 | 0); Serial.println(1 + 2 * 3 - 4 / 2 % 3 << 2 ^ 5);
  x = y = 9; Serial.println(x + y); x += y *= 2; Serial.println(x); x <<= 2; x |= 3; x &= ~1; x ^= 8; x %= 50; x /= 3; x -= 4; x >>= 1; Serial.println(x);
}

void lists() {
  fill(squares, SIZE); Serial.println(sum(squares, SIZE)); Serial.println(sum(primes, 5));
  int here[6] = { 9, twice(4), counter }; Serial.println(sum(here, 6));
  here[2]++; ++here[2]; here[0]--; here[1] += 5; here[here[4] + 5] = 77; Serial.println(sum(here, 6)); Serial.println(here[2]++ + here[5]); Serial.println(here[2]);
  small[1]++; small[1] += 10; small[3] = 512 + 9; for (int i = 0; i < 4; i++) { Serial.print(small[i]); Serial.print(' '); } Serial.println();
  for (int i = 0; word_[i] != '\0'; i++) word_[i] = upper(word_[i]); Serial.println(word_); Serial.println(sizeof(word_));
  Serial.println(text); Serial.println("joined " "text"); Serial.println(text[0]); Serial.println("xyz"[1]); text = "changed"; Serial.println(text);
  short wide[3] = { -1, -25536, 7 }; Serial.println(wide[0] + wide[1] + wide[2]); bool bits[3] = { 1, 0, true }; Serial.println(bits[2]);
  char row[12] = "ab"; row[2] = 'c'; Serial.println(row); Serial.println((int)row[7]);
}

void order() {
  int here[4] = { 0, 5, 7, 9 }; int i = 1;
  hits = 1; hits += hit(); Serial.println(hits); hits *= 2 + hit(); Serial.println(hits); i -= i++; Serial.println(i);
  hits = 0; here[turn()] = turn(); Serial.println(here[1]); Serial.println(here[2]);
  hits = 0; here[turn()] += turn(); Serial.println(here[1]); Serial.println(here[2]);
  i = 2; here[i] = i++; Serial.println(here[2]); Serial.println(here[3]);
  hits = 0; here[here[turn()] = 3] = here[turn()] = 8; for (i = 0; i < 4; i++) { Serial.print(here[i]); Serial.print(' '); } Serial.println();
  text = "ab"; Serial.println(text[other_text()]);
}

void choices() {
  unsigned large = 3000000000; byte b = 200; byte less = 100; char c = 'a';
  Serial.println(max(large, 5UL)); Serial.println(min(large, 5)); Serial.println(max(-1, 1u)); Serial.println(min(-1, 1u)); Serial.println(max(b, less)); Serial.println(max(c, 'b')); Serial.println(min(c, 98));
  Serial.println(constrain(large, 0, 10)); Serial.println(constrain(-5, 0, 10u)); Serial.println(constrain(-5, 0u, 10)); Serial.println(constrain(5, 10u, -1)); Serial.println(constrain(-5, 0, 10)); Serial.println(constrain(c, 'b', 'z')); Serial.println(constrain(b, 10, less));
}

unsigned same(unsigned long number) { return number; }
unsigned long most() { return 4294967295; }
int least() { return -2147483648; }

void large() {
  unsigned long big = 4000000000; unsigned u = 5; byte b = 200; int x = 3000000000; int low = -2147483648; bool any = 3000000000; static unsigned long kept = 2147483648;
  unsigned long all[3] = { 3000000000, (4000000000) }; all[2] = 2147483649; byte small = 4000000001;
  Serial.println(big); Serial.println(x); Serial.println(low); Serial.println(any); Serial.println(kept); Serial.println(all[0]); Serial.println(all[1]); Serial.println(all[2]); Serial.println(small);
  Serial.println(same(3000000000)); Serial.println(most()); Serial.println(least()); Serial.println((int)3000000000); Serial.println(unsigned(4000000000) / 7); Serial.println((unsigned)-2147483648); Serial.println(x < (int)3000000001);
  Serial.println(big > 3999999999U); Serial.println(u < 3000000000U); Serial.println(b >= 3000000000U); Serial.println(u - 3000000000U); Serial.println((big + 4294967000U) / 2u); Serial.println(3000000000U * 3u / 3u); Serial.println(max(u - 3000000000U, 5u));
  Serial.println(b > 100 ? 3000000000U : 4000000000U); Serial.println(constrain(big, 10u, 3000000000U)); Serial.println(!3000000000U); Serial.println(3000000000U && u);
  big -= 3000000000U; Serial.println(big); big = 3000000000; Serial.println(big); switch (big) { case 3000000000U: Serial.println("three"); }
}

void setup() {
  Serial.begin(115200); while (!Serial) {}
  pinMode(LED, OUTPUT); digitalWrite(LED, HIGH); Serial.println(digitalRead(LED)); digitalWrite(LED, !digitalRead(LED)); Serial.println(digitalRead(LED));
  kinds(); flow(); Serial.println(); logic(); lists(); order(); choices(); large();
  Serial.println(PAUSE); Serial.println(LIGHT); Serial.println(LONG_PAUSE);
  Serial.println(from_call); Serial.println(total); Serial.println(counter + other); Serial.println(TWICE_LED); Serial.println(mode); Serial.println(FASTER);
  Serial.println(add(1, add(0, 0, 2), twice(2))); Serial.println(fib(15)); Serial.println(mix(12345)); next(); next(); Serial.println(next());
  Serial.println(constrain(50, 0, 20)); Serial.println(map(512, 0, 1023, 0, 255)); Serial.println(abs(-5)); Serial.println(min(3, -4)); Serial.println(max(3, -4));
  int counter = 99; { int counter = 100; Serial.println(counter); } Serial.println(counter);
  nothing();
}
void loop() { static int rounds; rounds++; Serial.println(rounds); Serial.println(millis() / 700); delay(700); }
