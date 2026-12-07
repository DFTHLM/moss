# moss - my os (that) sucks

A hobby x86 kernel built from scratch to poke around and learn how things work.

## Current State
* **CPU & Interrupts:** Custom GDT, IDT, PIC remapping, and CPU exception / IRQ handlers
* **Drivers & I/O:** PS/2 keyboard driver backed by a ring buffer, VGA TTY with backspace, enter, and cursor support
* **Misc & Debug:** Custom `printf`, QEMU debugcon logging, and an early `prog` layer in progress
* **Tooling:** Auto-generated PlantUML dependency diagrams (`make diag`)

## Requirements
* `gcc` (with 32-bit multilib support), `ld`, and `nasm`
* `grub-mkrescue` (and `xorriso`) to build the bootable ISO
* `qemu-system-x86_64` to run
* `python3` and `plantuml` *(optional, for `make diag`)*

## Usage
Build and run in QEMU:
```bash
make run
```

Generate the package diagram:
```bash
make diag
```

## Current arch state:
![moss include diagram](diagrams/includes.svg)
