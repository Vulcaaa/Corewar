# Corewar

![Corewar pMARS visualization](https://upload.wikimedia.org/wikipedia/commons/thumb/c/c2/Core_War_PMars_Screenshot.png/600px-Core_War_PMars_Screenshot.png)

*Memory battle visualized in pMARS — each color represents a warrior's footprint in the shared arena.*

---

## 🕹️ What is Core War?

Core War is a **programming game** invented in 1984 by D.G. Jones and A.K. Dewdney, popularized through a famous column in *Scientific American*. Two or more programs — called **warriors** — are loaded into a shared circular memory arena and fight for survival. Each warrior is written in **Redcode**, a minimalist assembly-like language designed specifically for the game.

The VM executing the warriors is called **MARS** (*Memory Array Redcode Simulator*). Each cycle, every warrior executes one instruction. The goal: make your opponent's processes crash by overwriting their code, while keeping yours alive.

It's not just a game — it's a playground for low-level thinking: self-modifying code, process forking, bombing strategies, imps, dwarf programs... warriors can be surprisingly elegant.

---

## About this project

A **MARS virtual machine** implemented from scratch in **C**, capable of loading and running multiple Redcode warrior programs simultaneously. The VM faithfully implements the full Corewar instruction set and lifecycle rules.

## Features

- **Full Redcode instruction set** — `live`, `ld`, `st`, `add`, `sub`, `and`, `or`, `xor`, `zjmp`, `ldi`, `sti`, `fork`, `lld`, `lldi`, `lfork`, `aff`
- **Virtual machine core** — circular 6 KB memory arena (`MEM_SIZE = 6144`), 16 registers per process, big-endian byte handling
- **Multi-process execution** — each warrior can `fork` new processes; all run concurrently, one instruction per cycle
- **Cycle-to-die mechanism** — processes that don't report `live` within `CYCLE_TO_DIE` cycles are killed; the counter decreases over time
- **Champion loader** — parses binary `.cor` files (magic header, name, size, bytecode) and loads up to 4 warriors into the arena
- **Dump mode** — `--dump N` prints the full memory state after N cycles
- **Bonus: ncurses visualizer** — real-time color display of the arena (`make bonus`), showing each warrior's memory occupation as the battle unfolds

## Build

Requires a C compiler and `make`.

```bash
make          # build corewar
make bonus    # build corewar_bonus (with ncurses visualizer)
```

## Usage

```bash
./corewar [-dump N] <champion1.cor> [champion2.cor] ...
```

- `-dump N` — dump memory after N cycles and exit
- champions are `.cor` binary files (compiled from `.s` Redcode sources)

Example with 2 warriors:

```bash
./corewar warrior1.cor warrior2.cor
```

With the ncurses visualizer:

```bash
./corewar_bonus warrior1.cor warrior2.cor
```

## Credits

Team project realized as part of the Epitech curriculum — **Systems Programming** module.

- Nielsen Combe-Bracciale
- Mathys Aberkane
