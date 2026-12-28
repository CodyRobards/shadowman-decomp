# Shadowman 64-bit PC port — work in progress

This directory is the experimental native x86_64 build harness for the direct
64-bit C port. It is **not yet a playable port**: boot, menu and level-package
initialization run through a scripted level load into the frame loop, and an
HLE RDP renderer produces real 320x240 framebuffer output (fill clears and
textured 2D rectangles), while full F3DEX geometry/RSP microcode, audio, and
input are still missing. Generated sources and objects live under `generated/`
and are ignored by Git.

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
  mirroring, RNC decompression, payload byte-swap fixups) work for the menu and
  level resources loaded at boot. Resource descriptor table `D_8002C2A0` (77
  12-byte entries) is seeded from the big-endian ROM image, and
  `func_8022EFF4`/`func_80230048` relocate resource header pointer tables while
  converting loaded data into host order.
- The in-build asm level package loader `func_802CF620`, block copy
  `func_80103480`, and callback `func_802D2A50` are ported as explicit-C
  helpers in `extra/`. Level package parsing now runs through chunk headers,
  model/motion/box tables, script command buffers, resource-pool allocation and
  script execution in the main loop without crashing.
- Cooperative OS threads/message queues/events run 10 of 11 game threads.
  The remaining `func_8010635C` PI/DMA manager thread entry (priority 125) is
  still an unresolved/no-op asm function. Audio command-queue traffic to
  `D_8004DF20` is discarded instead of blocking until the CPU mixer is wired.
- The model/skin/animation pipeline is exercised in the gameplay loop:
  `func_8023B8B8` loads model and auxiliary skin data from archive `D_8004AE48`,
  animation track resources are byte-swapped on load in `func_80230048`, and
  the player/HUD update paths (`func_8023CEE0`, `func_8023D030`,
  `func_80268F50`, `func_8023E2AC`, `func_8023EB4C`) run through without
  crashing. Computed-goto jump tables in game functions are rewritten to real
  host label tables, and low-address `D_1xxxxx` code aliases are resolved as
  absolute low-alias trampoline addresses rather than zeroed data slots.
- SP task submission, SP/DP completion events, VI retrace events (including
  `__osViSwapContext` event propagation), SI DMA event notifications, timers,
  and buffer swaps are emulated. `osSpTaskStartGo` executes a small F3DEX/RDP
  HLE renderer for the display-list commands used by the boot/menu fade path:
  segment/movemem state, scissor/color-image setup, `FILLRECT`, `LOADTLUT`, and
  `TEXRECT` with CI4/CI8/RGBA16/RGBA32 texture sampling into the 16-bit
  framebuffer. Full 3D vertex transforms, triangles, lighting/combiners, and
  RSP microcode are not implemented yet.
- The `OSTask` templates at `0x8002C1C0`, the viewport table at `0x8002C100`,
  and the static RDP setup list at `0x8002C120` are seeded from the ROM initial
  data segment so task type/flags and default ucode/stack sizes are present.
- Numeric constants in the low-alias ROM resource page are byte-swapped at
  boot and after each low-alias refresh from a generated table of ~2.2k typed
  literal addresses (`pc_low_fixups.h`), so low-address float/int constants read
  correctly in host order.
- 32-bit pointer layouts are handled for several generated patterns: N64
  pointer-slot loads/stores, pointer casts, pointer globals, `M2C_FIELD`
  pointer-to-pointer accesses, Pfs/controller-pak `queue` fields, sprite-list
  pointers, the pack display-list and controller-pak structs, and the `Global`
  scene struct. The allocator's `func_80103AFC` free-node unlinker uses the
  N64 20-byte block layout.

### Current smoke result

With `baserom.z64` present and the build helpers run from WSL Ubuntu:

```text
[rt] runtime init complete
[pc] calling func_80103060
[rt] OS init
[pc] func_80103060 returned; waiting for game threads
[rt] UNRESOLVED thread entry 0x10635c (t=0x8004b048)
[rt] wait done: frames=359 sp_tasks=352 swaps=353 threads=10/11 active
[rt] frame dump: 320x240 fb=0x829000 nonzero=76800 sum=523781852
[pc] done waiting
```

The loop runs through the boot/menu fade, level package loading and script
execution, submits SP tasks, swaps buffers, and renders the 320x240 menu
background with the HLE RDP path. Set `PC_FRAME_OUT=/tmp/frame.ppm` when
launching `shadowman-pc` to dump the last rendered framebuffer as a PPM and
print pixel checksum stats.

## What is still missing

- Full F3DEX geometry support in the HLE renderer: vertex transforms, lighting,
  triangles/tri-strips, combiner/blending semantics, and proper scissored/textured
  3D output. The current renderer covers the boot/menu 2D fill/texture path.
- More initialized data segment seeding. Only targeted tables (scene names,
  video keys, VI regs, OSTask/viewport/static-DL templates, etc.) are converted
  from big-endian ROM data at boot; many static tables are still zero-filled.
- Structs with embedded pointer fields beyond the patterns patched so far.
- Real-time pacing/presentation (e.g. X11/window output) and frame throttling;
  the loop currently renders as fast as possible and dumps PPM on request.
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
