# Cochlea

An ESP32-C3 emulator for the Mac, written from scratch in [Blood](https://github.com/anomalyco/blood).
It runs the same file you would put on a real chip, so you can learn how these boards work before you buy one.

The name is a placeholder.

## What works

- The processor: every RV32IMC instruction, the basic control registers and traps.
- Pins as outputs, the first serial port (sending only), the system timer's first counter, and all of the chip's memory except its ROM.
- A window with the board on a breadboard in 3D, wired to a light on pin 4, and what the program prints.
  Drag or use the arrow keys to turn it, and scroll to zoom.
  A double click or the Reset view button goes back to the first view.

## What doesn't work yet

- Ordinary Arduino and ESP-IDF programs.
  They start through a bootloader and use code inside the chip's own ROM.
  Only programs built for direct boot run so far, like the two in `firmware`.
- The chip's ROM, and the control registers that count cycles, protect memory, help a debugger or switch pins fast.
  A program that uses one of these stops there.
- Interrupts, buttons and other inputs, PWM, I2C, SPI, Wi-Fi and Bluetooth.
  A register that isn't modelled keeps what was written to it, and `headless` lists the ones a program used.
- Changing the wiring, or clicking a part.
  The light stays on pin 4, so the window doesn't show what a program does with other pins.
  `headless` prints every pin that changes.
- Watchdogs.
  They never restart the chip here, so `headless` lists the registers of one that a program turns on.
  It leaves out those of one that stays off, because turning a watchdog off works.
- Exact timing.
  Every instruction counts as one cycle at 20 MHz, which is the speed the chip starts at.
  The system timer is right, but a program that waits by counting instructions runs a little fast.

Nothing here has been compared with a real chip yet.

## Run it

You need an Apple Silicon Mac and Blood 0.0.25.

```sh
blood run --release app.main                            # the window, with the blink example
blood run --release app.main -- path/to/program.bin     # the window, with your own program
blood run --release app.headless.main -- firmware/blink/blink.bin 3    # no window: prints 3 seconds of what happens
```

Keep `--release`, because a development build is too slow for real time.

Restart reads the file again, so you can rebuild a program and press it.

To make a Mac app:

```sh
blood build app.main -o build/cochlea
tools/bundle.sh build/cochlea ~/Applications
```

## Change the blink program

The program is `firmware/blink/blink.c`.
After changing it, build it again:

```sh
brew install llvm lld
firmware/build.sh blink
```

Without `lld`, the script uses the linker that comes with Rust, if you have that.

The result, `firmware/blink/blink.bin`, is meant to run on a real ESP32-C3 (revision 3 or newer) as it is.

## Tests

```sh
blood check && blood lint && blood test
```

The expected answers don't come from the emulator:

- `firmware/selftest` runs 43 operations on 625 pairs of numbers each, and compares them with what the Mac's own processor gets.
- All 65,536 two-byte values are compared with LLVM's reading of them, through `tools/compressed_table.py`.
- `firmware/blink` has to switch the light within 5 microseconds of every half second.
- The drawing is checked against geometry: areas, volumes, and where a shadow has to fall.
- The wires are followed from pin 4 through the resistor and the light to ground, strip by strip.

## Where things are

| Folder | What it is |
|---|---|
| `pkg/rv32` | The processor. It knows nothing about the chip around it. |
| `pkg/c3` | The chip: memory, pins, serial port and timer. |
| `pkg/solid` | Draws solid shapes: camera, light and soft shadows. It uses the processor, not the graphics card. |
| `pkg/board` | The parts on the desk, their sizes, and how they are wired. |
| `pkg/view` | What the window shows around the drawing. |
| `pkg/gallery` | Draws the window to pictures, to check how it looks. |
| `app` | The window's loop, and `headless`. |
| `firmware` | Programs for the chip, in C. |
| `tools` | Scripts: one makes the Mac app, and one asks LLVM for a test's answers. |
