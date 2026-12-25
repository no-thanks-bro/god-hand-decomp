# God Hand (PS2) decompilation

A matching decompilation of *God Hand* (PlayStation 2, USA, `SLUS-215.03`): the main executable and the 81
loadable code modules for rooms, events and the memory card. The goal is C and C++ source that compiles to a
byte-identical copy of the original code. Work in progress.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/progress-dark.svg">
  <img src="docs/progress-light.svg" alt="Progress bar" width="100%">
</picture>

<!-- progress:begin -->
**0.33%** of the game's code is matching C: 72 of 6,355 functions, 8,316 of 2,540,420 bytes.
<!-- progress:end -->

## Building

This repository contains no game data. To build it you need your own copy of the game:
[docs/building.md](docs/building.md). Until a function is written in C++, the build takes it from your copy, so
that all 82 files already come out byte for byte.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
