# Shadowman 64-bit PC port — work in progress

This directory is the experimental native x86_64 build harness for the direct
64-bit C port. It is **not yet a playable port**. Generated sources and objects
live under `generated/` and are ignored by Git.

## What works today

- `build_game_objects.py` regenerates patched C from `progress/src`,
  `progress/include` and `progress/data`, then compiles with the system GCC for
  x86_64:
  - 2,592 game functions (the 18 SDK/libc-replaced functions are left to the
    runtime) compile as objects;
  - 843 matched data units compile as objects;
  - 3,435 of 3,435 objects compile with the permissive prototype flags.
- `add_fixed_objects.sh` compiles the generated fixed symbols (ROM offsets,
  boot globals, RSP placeholders).
- `find_undefined.py` + `link_stub_test.py` add auto-generated zeroed storage
  for un-migrated data symbols, weak stubs for missing runtime functions, and
  link a non-PIE x86_64 executable (`generated/bin/shadowman-pc`).
- Running it reaches `func_80103060` and enters the game's custom heap
  allocator (`func_801035A4`, `func_80103660`, `func_80103E10`).

## What breaks next

The current crash is the expected 64-bit struct-layout problem: the game's
allocator nodes are 20-byte N64 structures with a 4-byte pointer at offset
`0x10`, while C `struct Node` declarations with `struct Node *next` become
24 bytes on x86_64. Data-unit drafts also contain 32-bit pointer layouts
(for example `D_8004AD78`, `D_8004AD70`). The next porting work is to migrate
these pointer fields and the allocator to `uintptr_t`/`uint32_t` low-address
storage (or `#ifdef PORT` definitions), then continue through boot with a real
libultra/OS runtime (threads, message queues, VI/PI/SP/AI, input, renderer).

## Torch 32MB ROM note

The pinned Torch build treats any raw offset with byte 24 set
(`0x01000000`–`0x1FFFFFFF`) as an N64 segmented address. Shadowman is a 32MB
ROM, so 906 of its 944 asset-map resources read the wrong bytes. A local
patched Torch build (only `IS_SEGMENTED` changed to ignore raw offsets) now
extracts 944 of 944 resources as the exact ROM bytes. The original binary is
kept as `torch.orig` in the decompdecomp toolchain folder.

## Reproducing the probe

From WSL Ubuntu (system `gcc`, `nm`):

```bash
python3 pc-port/build_game_objects.py
bash pc-port/add_fixed_objects.sh
python3 pc-port/find_undefined.py
python3 pc-port/link_stub_test.py
pc-port/generated/bin/shadowman-pc
```
