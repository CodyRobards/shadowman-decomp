# Shadowman 64-bit PC port — work in progress

This directory is the experimental native x86_64 build harness for the direct
64-bit C port. It is **not yet a playable port**. Generated sources and objects
live under `generated/` and are ignored by Git.

## What works today

- `build_game_objects.py` regenerates patched C from `progress/src`,
  `progress/include` and `progress/data`, then compiles with the system GCC for
  x86_64:
  - 3,435 of 3,435 objects compile with the permissive probe flags:
    2,592 game functions (the 18 SDK/libc-replaced functions are left to the
    runtime) and 843 matched data units.
- `add_fixed_objects.sh` compiles the generated fixed symbols (ROM offsets,
  boot globals, RSP placeholders).
- `find_undefined.py` + `link_stub_test.py` add auto-generated zeroed storage,
  a 5 MB low-address PC game heap (`pc_game_heap`), weak runtime stubs, and link
  a non-PIE x86_64 executable (`generated/bin/shadowman-pc`).

### Step 1 result: heap allocator layout ported

The boot path's custom allocator has been adapted for the low-address x86_64
model, keeping the N64 structures at their original 16/20-byte sizes with
32-bit pointer slots:

- `func_801034E0` — heap root uses `u32` pointer slots and `pc_game_heap`
  instead of `&D_110000 | 0x80000000`.
- `func_801035A4` — 20-byte node pool initializes 4-byte next pointers.
- `func_80103E10` — `Node` keeps `u32 next` (size 20 bytes).
- `func_80103660` — `Blk103660`/`List103660` use 4-byte pointer slots.
- `memBlockAppend`, `func_80103FA8`, `func_80103BD8` — block-list link/unlink
  use 4-byte offsets.
- `func_80103060` — skips the alias-based N64 `.bss` clear loop; the host
  loader zero-initializes `.bss`.

Result: `func_80103060` now runs to completion without crashing. It initializes
the allocator, allocates the thread object (0x230 bytes) and stack, and calls
the thread create/start runtime stubs (`func_80116790`, `func_801171A0`).

## What breaks next

The boot thread call showed the next required runtime step:

```text
[stub] func_80116790 t=0x20348f90 id=0 entry=0x103298 arg=0 sp=0x203495c0 pri=0
[stub] func_801171A0 t=0x20348f90
```

`entry=0x103298` is the N64 low alias of `func_80103298`; the host thread
runtime must remap low N64 function aliases like this to the compiled host
function and actually run the created threads. Next: implement threads/message
queues/timers (starting from `port_glue/threads.c` and `port_wasm/host.c`),
then ROM/PI DMA so the thread entry can load its segment.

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
