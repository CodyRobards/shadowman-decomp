# Shadowman 64-bit PC port — work in progress

This directory is the experimental native x86_64 build harness for the direct
64-bit C port. It is **not yet a playable port**: boot and menu initialization
now run continuously in a frame loop, but no RSP microcode/RDP rasterizer is
executed yet, so no pixels are rendered from the display lists. Generated
sources and objects live under `generated/` and are ignored by Git.

## What works today

- `build_game_objects.py` regenerates patched C from `progress/src`,
  `progress/include` and `progress/data`, then compiles with the system GCC for
  x86_64:
  - 2,594 game functions (the SDK/libc-replaced functions are left to the
    runtime) and 843 matched data units compile with the permissive probe flags.
  - Game data symbols are placed at their real N64 addresses in the
    `0x80000000–0x800FFFFF` window; runtime globals stay low.
- `add_fixed_objects.sh` compiles the generated fixed symbols (ROM offsets,
  boot globals, RSP placeholders).
- `find_undefined.py` + `link_stub_test.py` add auto-generated zeroed storage,
  a 5 MB low-address PC game heap (`pc_game_heap`), weak runtime stubs, and link
  a non-PIE x86_64 executable (`generated/bin/shadowman-pc`).
- `runtime/pc_runtime.c` maps the N64 ROM, KSEG0/data RAM, the low overlay alias
  window, and RCP MMIO, and provides a cooperative pthread scheduler, message
  queues, events, low-1 MB stacks, low-address code trampolines, and ROM/SP/VI/SI
  runtime services.

### Implemented port layers

- Heap allocator and boot path (`func_80103060`, allocator block/list layouts)
  run to completion with N64-sized structures and 32-bit pointer slots.
- ROM resource loading and decompression (PI-DMA style copies, low-alias
  mirroring, RNC decompression, payload byte-swap fixups) work for the menu
  resources loaded at boot.
- Cooperative OS threads/message queues/events run 10 of 11 game threads.
  The remaining `func_8010635C` thread entry (priority 125) is still an
  unresolved/no-op asm function.
- SP task submission, SP/DP completion events, VI retrace events, SI DMA event
  notifications, timers, and buffer swaps are emulated. `osSpTaskStartGo`
  currently completes tasks through synthetic SP/DP events without interpreting
  the RSP ucode or RDP commands.
- The `OSTask` templates at `0x8002C1C0` are seeded from the ROM initial data
  segment so task type/flags and default ucode/stack sizes are present.
- 32-bit pointer layouts are handled for several generated patterns: N64
  pointer-slot loads/stores, pointer casts, pointer globals, `M2C_FIELD`
  pointer-to-pointer accesses, and Pfs/controller-pak `queue` fields.

### Current smoke result

With `baserom.z64` present and the build helpers run from WSL Ubuntu:

```text
[rt] runtime init complete
[pc] calling func_80103060
[rt] OS init
[pc] func_80103060 returned; waiting for game threads
[rt] UNRESOLVED thread entry 0x10635c (t=0x8004b048)
[rt] wait done: frames=15420 sp_tasks=15418 swaps=15419 threads=10/11 active
[pc] done waiting
```

The main loop runs at full speed through menu initialization and repeated
frame/task/swap cycles without crashing.

## What is still missing

- A software RSP/RDP renderer (or HLE display-list interpreter) so the display
  lists actually draw into the framebuffers; today the framebuffer contents are
  not produced by the GPU path.
- More initialized data segment seeding. Only targeted tables (scene names,
  video keys, VI regs, OSTask templates, etc.) are converted from big-endian ROM
  data at boot; many static tables are still zero-filled.
- Structs with embedded pointer fields beyond the patterns patched so far.
- The unresolved PI/DMA manager thread entry `func_8010635C`.
- Audio output/mixer, controller input mapping, and final input/VI presentation.
- Remaining missing/unknown symbols reported by decompdecomp.

## Reproducing the probe

From WSL Ubuntu (system `gcc`, `nm`):

```bash
python3 pc-port/build_game_objects.py
bash pc-port/add_fixed_objects.sh
python3 pc-port/find_undefined.py
python3 pc-port/link_stub_test.py
pc-port/generated/bin/shadowman-pc
```

`baserom.z64` is read-only input and must never be committed; built artifacts,
generated sources, and extracted assets stay out of Git.
