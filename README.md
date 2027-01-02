<img src="tools/icon/icon.png" width="96" alt="BreadBox icon: an open cardboard box with two ESP boards leaning in it">

# BreadBox

An ESP32-C3 emulator for the Mac, written from scratch in [Blood](https://github.com/anomalyco/blood).
It puts a small computer on a breadboard in 3D, with lights, buttons and other parts to plug in around it, so you can learn how these boards work before you buy one.
You don't need to know anything about electronics or programming to start.

**[Download BreadBox for Mac](https://github.com/vedantp03/BreadBox/releases/latest/download/BreadBox.zip)** (Apple Silicon, macOS 15 or later)

![BreadBox: "Make the light blink SOS" is typed, Claude writes the program, and the light on the board blinks SOS](docs/demo.webp)

This is the real app at its real speed, with about 3 seconds of waiting for Claude cut out.

> BreadBox is an early experiment, and it is being worked on right now.
> Blood itself is pre-alpha, so expect bugs.
> So far it has only been tried on one Mac, an M3 Pro with macOS 27.

## Start

1. Download [`BreadBox.zip`](https://github.com/vedantp03/BreadBox/releases/latest/download/BreadBox.zip) and unzip it.
2. Move `BreadBox.app` to your Applications folder and open it.
3. Press "Show me around", and then start with the first project, Blink.

Plugging in parts, the projects and the sound are new, and the download doesn't have them yet.
They come with the next version.
Until then, [build it yourself](#build-it-yourself) to try them.

The app is signed and notarized, which means that Apple has checked it for malware.
Each [release](https://github.com/vedantp03/BreadBox/releases) has a checksum too.
If you would rather not trust a download, [build it yourself](#build-it-yourself).

![BreadBox: the third step of the traffic light project, with three lights and three resistors plugged in, and two green rings where the next wire goes](docs/learn.png)

## What you can do

- **Learn with six projects.**
  Blink, Button, Traffic light, Knob, Night light and Melody each begin with an empty breadboard.
  BreadBox checks what is really connected and what the program really does, and goes on to the next step by itself.
  If you are stuck, it shows you where a part goes, or does the step for you.
- **Build your own circuit.**
  Take lights, resistors, buttons, knobs, light sensors, buzzers and wires from the tray, and plug them in where you like.
  If a light is in backwards or a wire is missing, BreadBox says so, and what to do about it.
- **Use what you built.**
  Hold a button down, turn a knob, or make it darker at a light sensor, and the program notices.
  You can hear the buzzer.
- **Look around.**
  Press "Show me around", or click any part to read what it is.
  Drag or use the arrow keys to turn the board, and scroll to zoom.
  A double click beside the parts or "Reset view" goes back to the first view.
- **Say what it should do.**
  Type "Add a button that turns the light on", and Claude plugs in the button, writes the program, and the board runs it.
  If there is a mistake in it, Claude gets to put it right.
- **Ask.**
  Type "Why does the light need a resistor?", and the view moves to each part while the answer talks about it.
- **Change the program yourself.**
  Open "Code", turn a 500 into a 100, and press Run.
  You can't break anything.
  Command+Z brings the old program back, and Undo in the tray does the same for the parts.

![BreadBox: asked for a button that turns the light on, Claude has plugged in a button with two wires, and its program is running on the board](docs/screenshot.png)

## Things to try

Ask for something new:

- "Make the light breathe"
- "Add a green light that is on when the red one is off"
- "Play a scale on a buzzer"
- "Print a number each time I press the button"

Ask how it works:

- "How does the current get to the light?"
- "What does this program do, line by line?"
- "What would happen without the resistor?"
- "Why doesn't my light go on?"

## How it works

1. Claude writes a program, or you do.
2. BreadBox's own compiler turns it into instructions for the chip.
3. An emulated ESP32-C3 runs them, 20 million each second.
4. When the program switches a pin on, BreadBox works out how much current flows through the parts that are wired to it, and how bright that makes a light.

So the blinking isn't an animation.
The light is on because a program is running and has switched it on, and because the wires lead there.

The chip, the compiler and the 3D drawing are all written from scratch in Blood, without a game engine or another emulator underneath.

## What it can't do yet

- There is one board, and the parts are those in the tray: no motors, screens or other sensors.
- Wi-Fi and Bluetooth don't work, and neither does the color light on the board.
- Sketches from the Arduino app only run if they use what is listed under [Programs](#programs).

Nothing here has been compared with a real chip yet, and programs written in BreadBox haven't been tried on one.
The [full list](#what-is-missing) is further down.

## Programs

Programs look like Arduino programs, with `setup` and `loop`.
BreadBox has its own small compiler for them, so there is nothing else to install.

It knows whole numbers, text in quotes, lists of numbers, functions, `if`, `for`, `while` and `switch`.
It also knows `pinMode`, `digitalWrite`, `digitalRead`, `analogRead`, `analogWrite`, `tone`, `delay`, `millis`, `random`, `map`, `Serial.print` and their closest relatives.
It doesn't know numbers with a decimal point, `String`, `struct`, pointers or libraries yet, and it says so in plain words when a program uses one.

Your program and your circuit are kept in `~/Library/Application Support/BreadBox` for the next time, and so is what you did in each project.
A file you open is never changed.

## What Claude sees

The chat needs [Claude Code](https://claude.com/claude-code), installed and signed in.
Everything else works without it.

- It uses your own Claude Code account, and nothing is sent before you ask something.
- With each question go your circuit, your program, its name, how it is doing, which pins are on, the step of the project you are at, and the last 15 lines the program printed.
- Claude gets no tools here, so it can't read your files or run anything on your Mac.
  All it can do is answer, point, plug parts into the breadboard in the window, and write a program for it.
- The conversation isn't saved, and closing the window or pressing "New chat" ends it.

Claude can be wrong, so check with the board's documentation before you wire up a real one.
Other assistants aren't supported yet.

## Ideas and problems

Ideas are welcome, also from people who have never held a board.
[Open an issue](https://github.com/vedantp03/BreadBox/issues) for an idea or for something that goes wrong.
If you would like to add a feature yourself, send a pull request, and run the [checks](#tests) first.

## Build it yourself

You need an Apple Silicon Mac and Blood 0.0.25.

```sh
blood run --release app.main                            # the window
blood run --release app.main -- path/to/program.ino     # the window, with a program from a file (or a .bin)
blood run --release app.headless.main -- firmware/blink/blink.bin 3    # no window: prints 3 seconds of what happens
```

Keep `--release`, because a development build is too slow for real time.

A `.bin` file is read again when you press Restart, so you can rebuild it and try it at once.

To make a Mac app:

```sh
blood build --release app.main -o build/breadbox
tools/bundle.sh build/breadbox ~/Applications
```

## For developers

### What works underneath

- The processor: every RV32IMC instruction, the basic control registers and traps.
- Pins as outputs and inputs, with the resistors inside the chip that hold an input up or down.
- The circuit that dims lights and plays notes, the first of the two that measure voltages (one measurement at a time), the first serial port (sending only), the system timer's first counter, and all of the chip's memory except its ROM.
- The electricity around the chip: resistors, lights, a potentiometer, a light sensor, switches, and how much current a pin can give.
  The values are typical ones, such as 1.8 volts for a red light to begin to glow, and 2.7 for a blue one.
- Files built for the real chip, if they are made for direct boot, like the two in `firmware`.

### What is missing

- Files made by the Arduino app or ESP-IDF.
  They start through a bootloader and use code inside the chip's own ROM.
- The chip's ROM, and the control registers that count cycles, protect memory, help a debugger or switch pins fast.
  A program that uses one of these stops there.
- Interrupts, I2C, SPI, Wi-Fi and Bluetooth, and fading by the dimming circuit itself.
  A register that isn't modelled keeps what was written to it, and `headless` lists the ones a program used.
- Parts for `headless`, which runs the chip with nothing wired to it.
  It prints every pin that changes, but not the fast switching that dims a light.
- Time in the circuit: there are no capacitors, and a button doesn't bounce.
- Watchdogs.
  They never restart the chip here, so `headless` lists the registers of one that a program turns on.
  It leaves out those of one that stays off, because turning a watchdog off works.
- Exact timing.
  Every instruction counts as one cycle at 20 MHz, which is the speed the chip starts at.
  The system timer is right, but a program that waits by counting instructions runs a little fast.

### Programs in C

`firmware` has two programs in C that are built the usual way.
After changing `firmware/blink/blink.c`, build it again:

```sh
brew install llvm lld
firmware/build.sh blink
```

Without `lld`, the script uses the linker that comes with Rust, if you have that.

The result, `firmware/blink/blink.bin`, is meant to run on a real ESP32-C3 (revision 3 or newer) as it is.

### Tests

```sh
blood check && blood lint && blood test --release
```

The expected answers don't come from the emulator:

- `firmware/selftest` runs 43 operations on 625 pairs of numbers each, and compares them with what the Mac's own processor gets.
- All 65,536 two-byte values are compared with LLVM's reading of them, through `tools/compressed_table.py`.
- `firmware/language` uses everything a program written in BreadBox can be made of, and has to print what it prints when the Mac's own compiler builds it.
  `firmware/language/compare.sh` does the same with random programs.
- `firmware/blink` has to switch the light within 5 microseconds of every half second.
- The drawing is checked against geometry: areas, volumes, and where a shadow has to fall.
- Currents and voltages in the circuits are compared with ones worked out by hand.
- The finished circuit and program of every project go through the same steps a person does, and wrong ones have to fail.

### Where things are

| Folder | What it is |
|---|---|
| `pkg/rv32` | The processor. It knows nothing about the chip around it. |
| `pkg/c3` | The chip: memory, pins, dimming, serial port and timer. |
| `pkg/sketch` | The compiler, from a program's text to the chip's instructions. |
| `pkg/solid` | Draws solid shapes: camera, light and soft shadows. It uses the processor, not the graphics card. |
| `pkg/circuit` | The breadboard as electricity: what is joined, what flows, and what is wrong with it. |
| `pkg/board` | The parts on the desk, their sizes and shapes, and what each one is for. |
| `pkg/learn` | The projects, their steps, and how it is checked that one is done. |
| `pkg/sound` | Plays the buzzers on the Mac's speakers, with a small piece in C. |
| `pkg/guide` | Talks to Claude Code, and reads where its answers point, and the circuits and programs in them. |
| `pkg/view` | What the window shows around the drawing, with the projects, the chat and the code editor. |
| `pkg/gallery` | Draws the window to pictures, to check how it looks. |
| `app` | The window's loop, and `headless`. |
| `firmware` | Programs for the chip, for the tests. |
| `tools` | Scripts: for the Mac app, the signed download, the icon, and a test's answers from LLVM. |

`tools/release.sh` makes the signed download, and `tools/icon/make.sh` makes the icon again from its drawing.

## License

BreadBox is [MIT licensed](LICENSE).
The app also contains work by others, listed in [THIRD-PARTY.md](THIRD-PARTY.md).
