# Shadowman 64-bit PC port — work in progress

This directory is the experimental native x86_64 build harness for the direct
64-bit C port. It is **not yet a complete playable port**: boot, menu/fade,
level-package loading, script/level initialization, gameplay update and an HLE
F3DEX2/RDP renderer run continuously in the main loop, producing a 320x240
framebuffer with textured 3D terrain and 2D menu/HUD sprites. Audio output and
real controller input/presentation are still absent. Generated sources and
objects live under `generated/` and are ignored by Git.

## What works today

- `build_game_objects.py` regenerates patched C from `progress/src`,
  `progress/include` and `progress/data`, then compiles with the system GCC for
  x86_64 (`compiled 3443 of 3443 objects`, `link rc 0`).
- Game data symbols are placed at their real N64 addresses in the
  `0x80000000–0x80800000` KSEG0 window; the low overlay/code alias window is
  `0x00100000–0x00400000`; runtime globals stay low.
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
  level resources loaded at boot. Resource descriptor tables and
  `func_8022EFF4`/`func_80230048` relocate resource header pointer tables while
  converting loaded data into host order.
- The in-build asm level package loader `func_802CF620`, block copy
  `func_80103480`, and callback `func_802D2A50` are ported as explicit-C
  helpers in `extra/`. Level package parsing runs through chunk headers,
  model/motion/box tables, script command buffers, resource-pool allocation and
  script execution in the main loop.
- Cooperative OS threads/message queues/events run all 11 game threads.
  `func_8010635C` now owns its PI/DMA queue thread and blocks idle while DMA is
  serviced synchronously by the runtime replacement; audio command-queue
  traffic to `D_8004DF20` is discarded instead of blocking until the CPU mixer
  is wired.
- Collision sweep probes: the 15 `SweepProbe` records at `D_80044EB0` plus the
  `D_800453D8` sweep header (count/probes pointer) are seeded from the ROM
  initial image. Player sweeps now generate contacts, resolve terrain hits and
  let the player settle/slide against level geometry instead of falling through
  the world. Contact-list/actor collision paths (`func_8023567C`,
  `func_802BD70C`, `func_802BA800`, `func_802BBD98`, `func_802BE2D0`,
  `func_802BAF28`, `func_802BD2B0`, `func_802C3274`, `func_802C413C`,
  `func_802CB828`, `func_802CBD70`) are in use during the gameplay loop.
- Model/skin/animation pipeline: `func_8023B8B8` loads model and auxiliary skin
  data from archive `D_8004AE48`, animation track resources are byte-swapped on
  load in `func_80230048`, and the player/HUD update paths (`func_8023CEE0`,
  `func_8023D030`, `func_80268F50`, `func_8023E2AC`, `func_8023EB4C`) run
  through without crashing. Computed-goto jump tables in game functions are
  rewritten to real host label tables, and low-address `D_1xxxxx` code aliases
  are resolved as absolute low-alias trampoline addresses.
- HLE F3DEX2/RDP renderer: SP task submission, SP/DP/VI/SI events and buffer
  swaps are emulated. `osSpTaskStartGo` runs an HLE RDP/F3DEX2 renderer covering
  segment/state/matrix commands, vertex loading, `TRI1`/`TRI2`/`QUAD`-style
  triangle rasterization with perspective projection and depth/alpha handling,
  `TEXRECT` and scissored fills, palette/TLUT and RGBA16/32 texture sampling.
  The frame dump path reports real geometry (`~101k` triangles and `~27k`
  texrects in a 5 s run) and a 320x240 PPM with all 76,800 pixels written.
- Font/sprite data: the low-alias font descriptors at `D_1007A0`, `D_100F80`
  and `D_101760` have their glyph records byte-swapped in place and glyph bitmap
  pages (`0x8001fe00..0x80026400`) copied from the ROM initial image; the
  channel-order table at `0x2025F0`, font descriptor pointers at `D_8002D180`
  and the 4bpp/8bpp selector at `D_8002C260` are seeded. The LP64 glyph layout
  and big-endian header sign-bit check in `func_802217EC`/`func_80221614` are
  corrected, so menu text renders with readable font0/font1 glyphs.
- Pause/UI path: seeded the UI descriptor tables (`D_8002CAF8`, `D_8002D118`),
  localized level-name table (`D_800309F0`) and callback table (`D_8001E5B0`);
  fixed mixed-width endian conversion for UI page/text/image records, the
  low-half aliases `D_80052776`/`D_80052777` of big-endian `D_80052774`, and
  the framebuffer-snapshot copy's 16-bit byte order. Mixed-field UI data
  (`D_8002CAF8` TextValue records, controller/menu label pointer tables at
  `0x80046398..0x80046560`, key-name table `D_2D7100`, `VideoConfig` rows at
  `D_202520`, controller-style choices at `D_8002D428`) is converted/seeded.
  The HLE texrect sampler decodes IA4/IA8 glyphs, paletted CI4/CI8 sprite
  textures, modulates by PRIM color and blends alpha. VI retrace messages from
  `osViSetEvent` are delivered to the registered queue so frame deltas and menu
  fades advance. `func_801186D0` (sprintf wrapper) uses host variadic
  `vsprintf`, and LP64 layout/function-pointer issues in `func_80229840`,
  `func_802DB324`, `func_80229AAC` and `func_80229F98` are fixed. All pause
  menu pages (In-Game Options, Controller Configuration, Save/Restore
  Adventure, Quit/Back navigation) now run without crashing. Gameplay movement,
  attacks and animation transitions now run through the track/animation tables
  as well: the boot seed converts the full 798-record track table at
  `D_800374B4` and low-overlay model/actor tables at `0x200468`, `0x200E6C`,
  `0x203A10`, `0x216C5C` and `0x2177F4`; LP64 pointer-layout fixes were added
  for `func_802393D4`, `func_8026A828`, `func_8026B618`, `func_8026AF1C`,
  `func_8026B17C`, `func_802470A0`, `func_802C1DA0`, `func_802C24F0`,
  `func_802C4700` and `func_802C6C1C`. The legacy mesh display-list builder
  `func_802234F4` is ported as an extra object for old-format mesh geometry,
  packed `D_209890` s16 fields are read big-endian, and the PI/DMA thread
  entry is present.
- The save/restore menu path now uses N64 pointer layouts for `MenuItem`,
  `MenuList`, and `MenuOwner` (`func_802D9924`), fixing deep
  Save/Restore-screen traversal crashes; the option/controller-config pages and
  submenus were exercised with longer left/right/up/down sequences.
- DD polish retrofit: the decomp was polished (all 2,609 matched functions
  renamed semantically; 52 remaining camelCase game functions renamed to
  snake_case in the DB and `progress/`). The harness is rename-proof:
  `build_game_objects.py` canonicalizes each polished source back to
  `func_<VRAM>` symbols and pre-polish identifiers before the transform
  gates run — function and global names via the DB (`functions.vram`,
  `symbols`), locals/fields/types via a conservative line-aligned diff
  against `unpolished_source` (conflict-filtered, Jaccard-guarded, no
  field/header-type/function-name collisions, hex-suffix safe). Gates
  whose anchors reference polished locals carry canonical-local variants.
  `sqrtf`/`memcpy` keep their semantic names (host-libc collisions are
  handled by the existing transforms/SKIP list).
- A static N64-vs-LP64 struct-layout audit (offsets computed with 4-byte vs
  8-byte pointers) now tracks structs whose generated layout drifts from the
  N64 layout; the first fixes from it preserve 32-bit pointer fields in raw
  heap/global overlays: `R_401D0` in `func_802401D0` (was reading
  `D_8005E9EC+0x74` and zeroing the collision context `D_8005E9F0`, crashing
  later player sweeps in `func_80234CE8`), the raw `Model`/`Mesh` views in
  `func_8026CB74`/`func_8026CF68` (pointer fields and `count` must stay at
  N64 offsets over heap model data), the weapon/actor fields in
  `func_8026F6BC`, and `Obj.m64` in `func_802244AC`. The auto-generated weak
  stub list excludes libc symbols (`fprintf`, `stderr`, ...), so game sources
  may include `<stdio.h>` for diagnostics without stub conflicts.
- A hardware-watchpoint hunt (ptrace DR0 write-watch on a corrupted bone-list
  word) pinned the remaining stress crashes on one LP64 overlay defect:
  `func_802C3934` views `D_80075518` through a struct whose pointer field sits
  at N64 offset 0x44 but pads to 0x48 on LP64, so it read the skin pointer
  (`m48`) instead of the blend array (`m44`) and wrote its aim-smoothing
  floats over the skin: `skin+0x48` clobbered a bone parent index with float
  bits (later read by `func_8023CEE0` as a joint index -> wild matrix pointer
  -> crash) and `skin+0x78/0xA8/0x108` corrupted `Range.count/first`
  (out-of-bounds `fr` reads in `func_8023D030`). The same 8-byte-pointer-over-
  4-byte-field defect in `func_802C30D8` and `func_802C3274` is fixed too.
  `func_80104EC4` byte-reverses 2/4-byte elements and copies 6/12-byte
  elements raw, which showed the skin loader's payload and index swap loops
  double-converted already-converted data (garbage frame matrices); those two
  loops were removed while the ranges/triples loops (needed for raw copies)
  were kept. The HLE renderer now rejects implausible (`< 0x100000`)
  color-image addresses — some display lists parse past their end into vertex
  data and emit `SetColorImage` with a garbage address; those triangles are
  skipped instead of crashing (bounded `[rdp] implausible cimg` diagnostics
  remain as a tripwire).
- Randomized input stress (`PC_PAD_STRESS=1`, optionally
  `PC_PAD_STRESS_SEED=<n>` to vary the button/stick sequence) drives long
  multi-seed gameplay/menu runs. The stress runs exposed and fixed a batch of
  LP64/N64-layout bugs: `func_8023B8B8` model/skin output pointers now
  read/write 32-bit N64 pointer slots (`modelOut`/`auxOut`), the
  `func_8022F17C` UI-image struct keeps N64 pointer-field offsets, the
  resource-slot helpers `func_80230D88`/`func_802308A4`/`func_80296738`
  forward their output pointers and keep 0x28-byte slot layout, and
  `func_80263DFC`, `func_80266C04`/`func_80266D74` and `func_802C296C` read
  N64 pointer fields as 32-bit slots. The generated-source `memcpy`
  declaration filter is declaration-only, so real `memcpy` calls in model,
  texture and save/load paths are preserved.
- 32-bit pointer layouts and ABI fixes are handled for many generated patterns:
  N64 pointer-slot loads/stores, pointer casts, pointer globals, `M2C_FIELD`
  pointer-to-pointer accesses, Pfs/controller-pak `queue` fields, sprite-list
  pointers, pack display-list/controller-pak structs, `Global` scene struct,
  `Sweep`/`SweepProbe` layouts, collision mesh/contact structs, F3DEX texture
  descriptors, `Sprite`/`LTex` sprite records, font/entry lists, and more.
  Float/int mismatches in `func_80234CE8`, `func_8023641C`, `func_802363A0`,
  `func_8023567C`, `func_80235FD8` and `func_802657F8` are corrected.
- Texture access is bounds-checked in the HLE sampler; invalid texture pointers
  for unsupported/unloaded resources draw transparently instead of crashing.
- Low-alias constants/tables are byte-swapped from generated typed fixup tables
  and targeted boot fixups.

### Current smoke result

With `baserom.z64` present and the build helpers run from WSL Ubuntu:

```text
[rt] runtime init complete
[pc] calling func_80103060
[rt] OS init
[pc] func_80103060 returned; waiting for game threads
[rt] wait done: frames=1012 sp_tasks=1002 swaps=1002 threads=11/11 active
[pc] done waiting
```

Recent runs completed an 8 s no-input smoke (~1,000 frames), a 12 s
`PC_PAD_TEST=1` input cycle (~1,550 frames), 20 s `PC_PAD_PLAY_CYCLE` (~3,300
frames) and `PC_PAD_ROAM` (~6,400 frames) synthetic gameplay cycles
(movement, run, jump, attacks, weapon/strafe cycles), scripted pause-menu
navigation across In-Game Options, Controller Configuration, Save/Restore
Adventure and Quit (all rc=0), and three 90 s `PC_PAD_STRESS` runs with
distinct `PC_PAD_STRESS_SEED` values (~1k-35k frames each) without a
crash. The pause overlay renders the dimmed gameplay snapshot, level title,
menu options, colored status icons and controller-configuration key labels. The pause overlay renders the dimmed
gameplay snapshot, level title, menu options, colored status icons and
controller-configuration key labels. Set
`PC_FRAME_OUT=/tmp/frame.ppm` when launching `shadowman-pc` to dump the last
rendered framebuffer as a PPM and print pixel checksum stats. `PC_RUN_SECONDS`
controls the smoke duration. `PC_PAD_TEST` injects a small synthetic button
pattern for input-loop testing; `PC_PAD_MENU_HOLD` presses Start only after
gameplay is ready and keeps the pause menu open. `PC_PAD_MENU_NAV=1` with
`PC_PAD_NAV_SEQ=down,a,cr,cr,...` drives scripted menu navigation/option edits
(`down/up/left/right/cr/cl/a/b/z/start/l/r` tokens).
`PC_PAD_PLAY_CYCLE=1` drives a repeating synthetic gameplay input cycle (stick
movement, running, A/B/Z/L/R/C-button actions) for crash and animation testing.
`PC_PAD_ROAM=1` walks a longer multiphase route with jumps/actions for level
and animation stress testing.

## What is still missing

- Full hardware-exact RSP/RDP microcode: the HLE renderer is an approximation
  (simplified combiner/blender/lighting and rasterizer edge rules), not cycle-
  or bit-accurate N64 output.
- Remaining unresolved libultra/asm helper functions are still weak stubs
  (audio, TLB, and some in-build asm geometry helpers).
- Broader initialized static data seeding: many tables in the initial ROM image
  are still zero-filled or need per-table endian conversion/fixups (only the
  tables exercised by the boot/menu/level paths so far are converted).
- Remaining embedded-pointer/bitfield struct layout gaps in less-used generated
  functions; a few bitfield structs still rely on host little-endian layout and
  need explicit byte-order handling when exercised.
- Audio output/mixer, controller input mapping, and final window/VI presentation
  and real-time pacing; the loop currently runs as fast as possible.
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
