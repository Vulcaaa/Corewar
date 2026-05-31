# Corewar

![Corewar memory battle](https://raw.githubusercontent.com/Vulcaaa/Corewar/main/preview.png)

*Each color is a warrior's footprint in the shared memory arena — the last one standing wins.*

> **Core War** is a programming game invented in 1984 by D.G. Jones and A.K. Dewdney (*Scientific American*). Warriors — programs written in **Redcode**, a minimalist assembly language — fight inside a shared circular memory. The VM running them is called **MARS** (*Memory Array Redcode Simulator*). Strategies range from simple bombers to self-replicating imps and forking swarms.

## About

A **MARS virtual machine** implemented from scratch in **C**, loading and running Redcode warrior programs in a shared 6 KB arena. Includes a **ncurses visualizer** (bonus) to watch the battle in real time.

## Features

- Full **Redcode instruction set** — `live`, `ld`, `st`, `add`, `sub`, `and`, `or`, `xor`, `zjmp`, `ldi`, `sti`, `fork`, `lld`, `lldi`, `lfork`, `aff`
- Circular **6 KB memory arena**, 16 registers per process, big-endian byte handling
- **Multi-process execution** — warriors can `fork`; all processes run concurrently
- **Cycle-to-die** — processes that don't report `live` in time are killed
- **`-dump N`** — print the full memory state after N cycles
- **Bonus: ncurses visualizer** — real-time color display of the arena (`make bonus`)

## Build

```bash
make          # standard VM
make bonus    # with ncurses visualizer
```

## Usage

```bash
./corewar [-dump N] <warrior1.cor> [warrior2.cor] ...
./corewar_bonus warrior1.cor warrior2.cor   # with visualizer
```

## Credits

Team project realized as part of the Epitech curriculum — **Systems Programming** module.

- Nielsen Combe-Bracciale
- Mathys Aberkane
