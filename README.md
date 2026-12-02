# Synapse OS Foundation — development preview
Synaptix Lab • Blake Crawford

This hardware-neutral reconstruction is based on the November 2, 2026 Inventory Wand source. It preserves the nested-struct philosophy, not binary or source compatibility
 with every distro. No product apps, proprietary assets or board-specific drivers are bundled. All GPIO assignments are -1. The default Arduino entry point is headless
and performs no peripheral initialization.

## Start here
Read `src/Synapse.h` for the embedded architectural commentary. `docs/LIBRARY_MAP.md` maps the recovered legacy dependencies. `docs/PORTING.md` explains how to
instantiate a screen. `tests/smoke.cpp` is a host-side test. PlatformIO configuration selects a generic ESP32-S3 target for compilation, not a hardware pin map. Select
the actual board before flashing.

Host verification: `g++ -std=c++14 -Wall -Wextra -pedantic tests/smoke.cpp -o smoke && ./smoke`.
This test passed in the packaging environment. Arduino/ESP32 compilation and physical hardware tests have not been performed. Allocation failure, resource budgets, and
driver integration require additional validation before deployment.

## Release status
This is a functional core preview, not the complete union of every historical distro. Graphics are basic opaque RGB565 surfaces; advanced text rendering, PNG, touch
gesture recognition, taskbar, modal keyboard drawing, file systems, codecs, sensor and bus drivers remain porting work. Service callbacks are interfaces, not
implementations. No custom libraries are redistributed here. The original proprietary notice is retained in intent: no new public license is granted by this package. The
copyright holder must choose distribution terms before public release.
