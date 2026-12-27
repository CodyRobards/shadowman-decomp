# Shadowman Plus — N64 Enhancement Roadmap & Design

**Project:** Shadowman (N64, North America) decompilation → enhanced N64 ROM hack
**Working name:** Shadowman Plus
**Repository baseline:** 2,610 matched C functions, 0 in-build open functions, 57 in-build assembly functions, 47 archived entries
**Document status:** Planning baseline for the post-matching phase

---

## 1. Vision

Create a “Shadowman Plus” version of the N64 game that preserves the original game and its hardware-era character while improving what the original release left rough:

- smoother and more stable performance where the hardware allows;
- quality-of-life and bug fixes;
- restored or improved sound effects and music where assets can be legally and technically sourced;
- higher-quality or restored textures within N64 limits;
- recovery of unused or cut content when it can be reconstructed responsibly;
- optional, clearly separated enhancements so the original experience remains available.

The primary target is a **playable, distributable N64 ROM patch** built from the matching decompilation. A standalone 64-bit PC port remains a valuable long-term side project, but it is **not** a prerequisite for Shadowman Plus and must not block ROM-hack work.

### Non-goals for the first release

- Replacing the original game design wholesale.
- Requiring a PC port or modern engine to play Shadowman Plus.
- Shipping ROMs, extracted copyrighted assets, or assets from other commercial versions.
- Guaranteeing 60 FPS before profiling shows where the frame time actually goes.
- Converting every SDK/hardware assembly function to C merely for completeness.

---

## 2. Current Baseline

### 2.1 Decompilation status

| Category | Count | Meaning |
| :--- | ---: | :--- |
| Matched C functions | 2,610 | Rebuild byte-identically from source |
| In-build open functions | 0 | No unmatched C targets in the current build |
| In-build assembly functions | 57 | Intentionally kept as assembly or set aside |
| Archived entries | 47 | 31 open + 16 assembly entries outside the current build |

The 57 in-build assembly functions include:

- verified SDK/library assembly;
- hardware-specific code (coprocessor 0, `cache`, trap/overflow instructions);
- handwritten or ABI-specific routines;
- agent-set-aside functions, mostly library detections, boundary cases, or “no pure C” conclusions.

For an N64 ROM hack, the 57 assembly functions are **not blockers**: they can remain assembly while matched C functions are edited, optimized, or extended.

### 2.2 Build and repository state

The repository contains:

- `baserom.z64` — the user’s own 32 MB Shadowman N64 ROM;
- `src/` — matched C source;
- `asm/` — extracted assembly and data (generated, ignored by Git);
- `splat.yaml`, `symbol_addrs.txt`, `reloc_addrs.txt` — splat split configuration;
- `build.json`, `build.py`, `export_entry.py` — build manifest and rebuild driver;
- `progress/` — decompdecomp progress, manifests, notes, and best sources;
- `assets/` — game-derived assets, kept local;
- `build/` — generated build output, including `build/game.z64`.

**Baseline repaired (2026-12-27):** the repository export/build had become stale after function boundaries were split/renamed (`build.json` referenced old function entries and `symbol_addrs.txt` contained a duplicate `pad_80272800` symbol). A fresh rebuildable export from the current project database (commit `d45b7aea`) replaced the stale build files and removed the duplicate. A clean extraction + `build.py` run now reports `identical` (`cfb99dd949fdb2b2a0002ef595ab1813fe865b2c`).

### Test debugger tooling

`tools/mupen64plus-debug/` contains the debugger-enabled Mupen64Plus 2.6.0
frontend/core/RSP build and headless smoke-test harness for Shadowman ROMs.
Run `python3 tools/mupen64plus-debug/mupen_smoke.py [--rom PATH]` to verify the
ROM reaches the boot entry (`0x00103060`), early init calls, and the
`D_80075B10` boot-state marker. See `tools/mupen64plus-debug/README.md` for
interactive debugger commands.

### 2.3 Verified build baseline (exit criterion for Step 1)

Step 1 is complete only when all of the following pass:

1. `splat` can split the ROM without duplicate-symbol or missing-assembly errors.
2. `python3 build.py` rebuilds from source and reports the output ROM is **identical** to the configured original SHA-1.
3. A clean Git checkout plus a local copy of `baserom.z64` can reproduce that build.
4. The vanilla rebuilt ROM boots in at least one emulator and reaches gameplay.
5. A patch workflow exists: original ROM + patch → modified ROM; no ROM is committed.

---

## 3. Technical Architecture

### 3.1 Two build modes

Maintain two build modes from the same source tree:

1. **Vanilla matching build (default)**
   - Must remain byte-identical.
   - Used to validate toolchain, splits, and unmodified source.
   - All enhancements are disabled unless explicitly requested.

2. **Shadowman Plus build**
   - Uses a build flag/config switch (proposed: `SHADOWMAN_PLUS=1`) or a dedicated build target.
   - Enables modified C, added assets, new data tables, and optional feature flags.
   - Never required for the default matching build.

This separation prevents enhancement work from making normal decomp validation impossible.

### 3.2 Change organization

- **C changes:** modify `src/<segment>/<function>.c` or add new files where the build pipeline supports them.
- **Assembly changes:** only where hardware behavior or original code cannot be expressed cleanly in C; document why.
- **Data changes:** keep original tables intact where practical; add new tables and point references to them when a feature is enabled.
- **Headers:** shared types/prototypes in `include/`; avoid game-specific mod types leaking into unchanged files.
- **ASM untouched by default:** the 57 assembly functions and existing SDK code remain stable unless an optimization or feature explicitly targets them.

Use feature flags where possible so experimental changes can be disabled without reverting source:

- `SPEED_OPTIMIZATIONS`
- `RESTORED_AUDIO`
- `IMPROVED_TEXTURES`
- `RESTORED_CONTENT`
- `QOL_*`

For binary-level features, make a single feature manifest that maps flags to source/asset selections and records the ROM build variant.

### 3.3 Build outputs

Proposed per-build outputs:

```text
build/
  game.z64                  # vanilla matching output
  shadowman-plus.z64        # enhanced output when enabled
  shadowman-plus.xdelta     # patch against the user's original ROM
  manifest.json             # build options, feature flags, hashes, tool versions
  logs/                     # build logs for reproducibility
```

Rules:

- `baserom.z64` and `shadowman-plus.z64` are never committed.
- Release artifacts are patches plus tools/source; users build from their own ROM.
- Every enhanced build records the exact source revision, feature flags, asset pack hash, and output SHA-1.

### 3.4 Patch and distribution strategy

- Distribute an **xdelta (or equivalent) patch** against the exact supported ROM revision.
- Keep asset packs separate from patches where assets are user-supplied or copyrighted.
- Provide scripts that verify the user’s base ROM SHA-1 before patching.
- Keep a compatibility table for emulators and flashcarts.

---

## 4. Workstreams

### Workstream 0 — Build, Sync, and Test Harness (immediate)

**Goal:** a trustworthy baseline before content work.

Tasks:

- Repair repository export/sync stale-boundary problem.
- Remove duplicate symbol generation at its source (not by hand-editing generated files after the fact).
- Verify `build.py` ends with `identical`.
- Add a smoke-test checklist: boot to title, start new game, load save, enter gameplay, play 2–3 minutes.
- Choose primary test emulator(s) (one accuracy-focused, one fast/debug-focused) and optionally a flashcart/real-hardware test path.
- Set up patch generation/verification.

**Exit:** clean rebuild, boot smoke test, patch workflow, documented command to reproduce.

### Workstream 1 — Profiling and Diagnostics

**Goal:** measure before optimizing.

Metrics:

- Frame time / VI rate by scene and gameplay segment;
- CPU usage (VR4300) by function/segment;
- RSP graphics and audio microcode time;
- RDP fill/texture bandwidth;
- RAM use and Expansion Pak behavior;
- loading times and overlay transitions.

Tools/approaches:

- Emulator built-in frame/profiler output where available;
- Instrumented ROM builds with timing counters written to an unused RAM buffer or debug output;
- Function-level timing around known hot loops;
- Differential tests between vanilla and optimized builds.

Outputs:

- A baseline performance table per scene;
- Ranked CPU hotspot list;
- Ranked RSP/RDP bottleneck list;
- Go/no-go criteria for optimization targets.

### Workstream 2 — ROM Hack Build Framework

**Goal:** make enhancements repeatable and safe.

Tasks:

- Add feature-flag/build configuration layer around `build.py`.
- Add a manifest of mod data (texture replacements, audio replacements, text/script overrides).
- Define save-format compatibility rules (do not break existing saves unless an opt-in is documented).
- Define where new content can live (unused ROM space, expanded ROM, compressed assets).
- Establish a per-change test record: build hash, emulator results, known issues.

### Workstream 3 — N64 Performance Optimization

**Goal:** improve frame rate/stability without compromising gameplay correctness.

Principles:

- Optimize measured hot paths first; never guess.
- Separate CPU improvements from SDK/microcode changes.
- Measure every optimization against the vanilla baseline on same scenes/inputs.
- Prefer algorithmic/data-layout wins over risky micro-optimizations.

Candidate areas:

1. **Hot C functions** — rewrite or simplify algorithms while preserving behavior; use profiling to find CPU-heavy functions.
2. **Compiler flags per function** — only where proven, and never for vanilla matching build.
3. **RSP/RDP microcode** — evaluate upgrading or replacing audio/graphics microcode (for example, L3DEX 2.08 support in the port context; for N64, consider compatible Fast3D microcode improvements or custom microcode only if well understood).
4. **Draw call / display list overhead** — reduce redundant state changes or geometry overhead where safe.
5. **Audio CPU cost** — optimize mixer/voice work if profiling shows audio microcode or CPU audio calls as a bottleneck.
6. **Memory/overlay loading** — reduce stalls or repeated copies if profiling shows them.
7. **Optional overclock/expansion settings** — never assume emulator-only advantages; keep real-hardware defaults.

Realistic targets:

- First pass: measurable improvement in known slow scenes (target TBD after profiling).
- Do not promise a wholesale FPS multiplier until CPU vs RSP/RDP split is measured.

### Workstream 4 — Audio and SFX Restoration

**Goal:** restore missing/alternate sound effects and music where available and legally usable.

Inventory first:

- Extract/list N64 audio assets: sequences, banks, samples, sound effects, streams.
- Identify audio formats, compression, sample rates, bank capacity, and sound IDs.
- Compare N64 asset list against official versions the user owns (PC remaster, Dreamcast/PS1/PC original, etc.) to identify missing or changed SFX/music.
- Separate:
  - already-present unused audio IDs;
  - assets available in another official version;
  - brand-new/custom assets.

Technical work:

- Build/convert utilities for the N64 audio format(s);
- Preserve or replace samples within bank limits;
- Map sound IDs to gameplay events and verify trigger coverage;
- Handle sequence/music data separately from SFX samples;
- Check ROM space impact and compression requirements.

Risks:

- N64 audio banks may be tightly packed or compressed;
- Some missing SFX may never have existed on N64 or may require engine changes;
- Higher-quality audio may not fit or may exceed mixer limits without custom engine work.

### Workstream 5 — Textures and Visual Assets

**Goal:** improve and restore visual assets within N64 hardware constraints.

N64 constraints to respect:

- TMEM (4 KB texture memory) and texture cache limits;
- texture formats (CI4/CI8/IA4/IA8/IA16/RGBA16/RGBA32), palette limits, tile sizes;
- RDP fill rate and texture bandwidth;
- ROM capacity and decompression costs;
- compatibility with existing display lists and renderer behavior.

Inventory:

- Catalogue textures and asset resources (the readiness report lists ~2.8 MB of images and ~944 mapped resources overall).
- Identify textures that differ between N64 and other official versions, and unused texture slots in the ROM.
- Mark priorities: UI/HUD, key characters, environment landmarks, optional polish.

Pipeline:

1. Source or create candidate texture in a lossless master format.
2. Convert to N64-compatible format/resolution using a repeatable script.
3. Validate in emulator and real hardware where possible.
4. Check TMEM/upload size and frame time impact.
5. Compare against vanilla for fidelity/performance.

Possible enhancements:

- higher-resolution or cleaner versions of existing textures where dimensions/formats allow;
- restored unused textures if references can be found;
- improved fonts/UI icons;
- optional “enhanced texture” packs when ROM size permits.

### Workstream 6 — Gameplay, QoL, and Cut Content

Candidate low-risk items:

- bug fixes verified against original behavior;
- QoL options (camera/control tweaks, subtitles/readability, save convenience, frame-pacing options);
- restoring disabled debug/development functionality if safe;
- re-enabling cut content only when assets, scripts, and triggers are understood.

Rules:

- Every gameplay change is opt-in or documented if it alters difficulty/balance.
- Keep a vanilla-matching baseline.
- Avoid randomizer-scale scope until core tooling is solid.

### Workstream 7 — Standalone 64-bit PC Port (deferred side track)

Keep as a later branch when the N64 Plus baseline is healthy. It requires:

- converting remaining game-owned assembly to C or `#ifdef PORT` fallbacks;
- resolving port readiness blockers (PC compile/link, data symbols, asset map, L3DEX renderer support, ROM scan gaps);
- behavior/visual/audio verification.

This is not allowed to block N64 ROM-hack delivery.

---

## 5. Milestones

### M0 — Trustworthy Baseline (immediate)

- [x] Repair repository export/build stale-boundary issue (including duplicate symbol fix at source).
- [x] Clean `build.py` rebuild reports **identical**.
- [x] Document reproducible clean-checkout build.
- [x] Headless Mupen64Plus debugger boot smoke test passes (`tools/mupen64plus-debug/mupen_smoke.py`: boot entry/init breakpoints + boot-state memory marker).
- [x] Tag baseline and archive local backup (`matching-baseline-2026-12-27`).
- [ ] Visual/title/gameplay smoke test with a display-capable video plugin.

### M1 — Mod Loop Proof

- [ ] Build with one trivial C change (e.g. message/UI tweak or harmless flag).
- [ ] Build with one simple asset swap (single SFX or texture replacement).
- [ ] Verify boot and gameplay; generate patch.
- [ ] Confirm rollback to vanilla build is trivial.

### M2 — Audit Complete

- [ ] Audio inventory and comparison report.
- [ ] Texture/asset inventory and comparison report.
- [ ] ROM-space budget and expansion strategy chosen.
- [ ] Baseline profiling report (CPU vs RSP/RDP).
- [ ] Prioritized backlog of restorable/optimizable items.

### M3 — Performance Pass 1

- [ ] Optimize top measured CPU hotspot(s).
- [ ] Evaluate low-risk microcode/settings improvements.
- [ ] Measure scene-by-scene deltas vs vanilla.
- [ ] Regression test gameplay/audio/graphics.

### M4 — Content Restoration Pack 1

- [ ] Restore first batch of missing SFX/music.
- [ ] Restore first batch of textures.
- [ ] Add feature flags/options for restored content.
- [ ] Verify on target emulator(s)/hardware.

### M5 — Shadowman Plus v1.0

- [ ] Integrated feature menu/options as practical.
- [ ] Performance and content changes documented.
- [ ] Patch release + asset pack instructions.
- [ ] Full playthrough smoke test and known-issues list.

### M6 — Optional PC Port

Deferred until after M5 unless priorities change.

---

## 6. Risks and Mitigations

| Risk | Mitigation |
| :--- | :--- |
| ROM too full for new assets | audit free space; compress; prioritize; consider 64 MB expansion where supported |
| N64 texture/audio constraints block PC-remaster assets | build format-aware conversion/quantization pipeline; keep masters; accept downscaled approximations |
| Optimizations alter gameplay or timing | profile-driven changes; per-feature flags; regression scenes; keep vanilla baseline |
| Save compatibility breaks | preserve original save structures; version new data; document changes |
| Repository build/sync drifts | generated files only from app export; no manual edits to generated build files; verify identical after sync |
| Legal/distribution issues | never commit ROMs/extracted assets; distribute patches/tools; require user-owned assets |
| Flashcart/real hardware differences | test on real hardware early; avoid emulator-only assumptions |

---

## 7. Immediate Next Actions

1. Complete Workstream 0 (build/sync repair and verified vanilla rebuild).
2. Create the `Shadowman Plus` build flag and patch output workflow in `build.py`/tooling.
3. Run the audio and texture inventory from the verified decomp/ROM.
4. Capture baseline performance data in the most demanding scenes.
5. Choose first PoC: one low-risk QoL/bugfix change plus one small SFX or texture restoration.

---

## 8. Open Decisions

- Target hardware priority: emulator only vs real N64 + flashcart support.
- Acceptable cartridge size: stay within 32 MB vs support 64 MB expansion.
- Source of restored assets: N64 unused data vs other official versions you own vs newly created assets.
- Performance target: stable frame pacing vs fixed 30/60 FPS goal.
- How much cut content is in scope for v1.0.

---

## Appendix A — Useful Repository Paths

- `src/` — matched C source (one file per function)
- `asm/` — generated assembly/data from splat (ignored by Git)
- `include/` — shared headers and `common.h`
- `progress/` — decompdecomp project progress and manifests
- `build.py`, `build.json`, `splat.yaml`, `symbol_addrs.txt`, `reloc_addrs.txt` — build/split configuration
- `assets/`, `build/` — generated/local artifacts (not for commit)
- `progress/best/` — saved best candidates for open/assembly functions when available

## Appendix B — Change Intake Checklist

Before merging any Shadowman Plus change:

- [ ] Vanilla matching build still reports identical.
- [ ] Enhanced build boots and reaches gameplay.
- [ ] Change is behind a feature flag or documented as core fix.
- [ ] Audio/visual/gameplay regression test performed on affected scenes.
- [ ] ROM size delta and memory impact recorded.
- [ ] No copyrighted assets committed; patch workflow updated if needed.
