# Shadowman N64 Mupen64Plus debugger tools

This directory contains a debugger-enabled Mupen64Plus build for headless ROM
testing, interactive R4300 debugging, and playing Shadowman in a WSLg window.

## Files

- `mupen64plus` — console frontend (`mupen64plus-ui-console` 2.6.0, debugger support)
- `lib/libmupen64plus.so.2.0.0` — debugger-enabled core library
- `plugins/` — RSP HLE, Rice video, SDL audio, and SDL input plugins
- `data/` — Mupen64Plus ROM database, cheat data, and plugin INI files
- `mupen-debug` — interactive debugger wrapper (dummy video/audio/input, pure interpreter)
- `mupen_smoke.py` — headless smoke test for a Shadowman ROM
- `mupen-play` — visible WSLg/X11 window: Rice video, SDL audio/input, cached interpreter
- `logs/` — smoke-test transcripts

The smoke test and debugger use the **dummy video/audio/input plugins** and
`--emumode 0` (pure interpreter), so they run without a display or controller.

## Play in a window (WSLg)

```bash
tools/mupen64plus-debug/mupen-play [ROM]
```

By default it plays `build/game.z64` (or `$SHADOWMAN_ROM`) at 960x720 with
Rice video, SDL audio/input, and `--emumode 1` (cached interpreter).

**Why not the dynamic recompiler?** With `--emumode 2`, Shadowman's boot hits
an exception vector that jumps to `0x00117730`; the TLB entry for that low
virtual alias is missing, so the CPU loops forever between the exception
vectors (`0x80000180` / `0x80000000`) and the window stays black. The cached
interpreter (`--emumode 1`) and pure interpreter (`--emumode 0`) boot the game
normally. Use `--emumode 1` for play and also for debugger sessions that need
to run past boot.

Default keyboard mapping (from `data/InputAutoCfg.ini`):

- D-pad: `W` `A` `S` `D`; analog stick: arrow keys
- Start: `Enter`; Z: `Z`; L: `X`; R: `C`
- A: Left Shift; B: Left Ctrl; C-buttons: `I` `J` `K` `L`

The play plugins need a few runtime libraries not present in a minimal WSL
Ubuntu install: `libspeexdsp1` (for `mupen64plus-audio-sdl`),
`libboost-filesystem1.83.0` (for `mupen64plus-video-glide64mk2`), and the
Debian packages `mupen64plus-video-rice`, `mupen64plus-audio-sdl`, and
`mupen64plus-input-sdl`. Their `.so` files and `data/*.ini` are extracted into
`plugins/`, `lib/`, and `data/` here.

## Smoke test

Run from the repository root:

```bash
python3 tools/mupen64plus-debug/mupen_smoke.py
```

By default it tests `build/game.z64`. To test another build:

```bash
python3 tools/mupen64plus-debug/mupen_smoke.py --rom build/shadowman-plus.z64
```

The smoke test currently verifies that the ROM boots through these physical
(KSEG0-masked) addresses:

- `0x00103060` — `func_80103060`, game boot entry
- `0x001030A0` — post-entry initialization path
- `0x001034E0` — boot setup call
- `0x001069C0` — boot data initialization call
- Memory marker `0x00075B10` (`D_80075B10`) equals `0x000000FF`

Exit code 0 means all breakpoints and the memory check passed. A transcript is
saved under `logs/`.

## Interactive debugger

```bash
tools/mupen64plus-debug/mupen-debug [ROM]
```

With no ROM argument it uses `../../build/game.z64` (or `$SHADOWMAN_ROM`).
Pass `--debug` commands through stdin, for example:

```text
bp add 0x00103060 0 8
run
bp trig
pc
asm 0x00103060 8
regs
mem /16b 0x00103060
translate 0x80103060
step 1
exit
```

Supported debugger commands in this build include:

- `run`, `pause`, `step [n]`
- `bp add 0xADDR [size] [flags]`, `bp add pc`, `bp list`, `bp trig`, `bp rm 0xADDR|index`
- `pc`, `pc-1`, `regs`, `asm [addr [size [flags]]]`
- `mem /COUNT[SIZE] 0xADDR`, `dumpmem 0xADDR 0xLEN FILE`, `translate 0xADDR`
- `write 0xADDR [b|h|w|d] VALUE`
- `exit` / `quit`

Notes:

- Breakpoints use **physical** addresses (`0x00103060` for virtual `0x80103060`).
- `asm`, `pc`, `translate` work with N64 memory addresses; `translate` converts
  a virtual address to the physical address used by breakpoints.
- The frontend prints the prompt `(dbg) `; commands are case-sensitive.
- Dummy plugins mean there is no video/audio output or input; use this harness
  for execution and memory inspection, not visual verification.
- In debugger mode, `pause` and `step` stop the core through its debug break
  mechanism; use `--emumode 0` or `1` for anything that runs past boot.

## Rebuilding the debugger

The binaries were copied from the debugger-enabled Mupen64Plus build in
`/home/d00mnukem/projects/mupen64plus-debug` (`core`, `ui-console`, and
`rsp-hle`). If that build is updated, copy the new frontend, core library, and
RSP plugin back into this directory.
