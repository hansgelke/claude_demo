# claude_demo

Zephyr RTOS demo in C for the **Raspberry Pi Pico 2 (RP2350)**, edited in **Zed**, versioned with **git**.

First task: `blinking_led` toggles the user LED (GPIO25) every 1 s.
Console/log output goes to UART0 on **GPIO0 (TX) / GPIO1 (RX)**, 115200 8N1 – the debug probe's UART.

Tested build: Zephyr v4.5.0, board `rpi_pico2/rp2350a/m33_0` (35 KB flash, 9 KB RAM).

## Folder layout

```
CLAUDE_DEMO/                 Zephyr west workspace (not in git)
├── .venv/                   Python venv with west
├── .west/
├── zephyr/                  Zephyr kernel
├── modules/                 HALs (hal_rpi_pico, cmsis_6, ...)
└── claude_demo/             <- this project = git repo = Zed project
    ├── CMakeLists.txt       sources + default board
    ├── prj.conf             Kconfig options
    ├── app.overlay          devicetree: UART0 on GPIO0/GPIO1
    ├── src/
    │   └── main.c           main() + task blinking_led
    ├── .zed/
    │   ├── tasks.json       build / flash / monitor tasks
    │   └── settings.json    clangd + Zephyr code style
    ├── .clangd              clangd tweaks for GCC flags
    └── .gitignore
```

Planned growth (hierarchical, one file per task):

```
src/
├── main.c
└── tasks/
    ├── blinking_led.c / .h
    └── ...
```

## Wiring (Raspberry Pi Debug Probe)

| Debug Probe | Pico 2            |
|-------------|-------------------|
| UART RX     | GPIO0 (pin 1, TX) |
| UART TX     | GPIO1 (pin 2, RX) |
| GND         | GND (pin 3)       |
| SWD         | 3-pin debug header |

## Command line

```sh
cd CLAUDE_DEMO/claude_demo
source ../.venv/bin/activate
west build -d build .                # build
west flash -d build -r probe-rs      # flash via debug probe
west flash -d build -r uf2           # or: flash a Pico in BOOTSEL mode
tio -b 115200 /dev/ttyACM0           # serial console (macOS: /dev/cu.usbmodem*)
```
