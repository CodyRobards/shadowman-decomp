#!/usr/bin/env python3
"""Headless Mupen64Plus debugger smoke test for a Shadowman N64 ROM.

Runs the debugger-enabled Mupen64Plus build in tools/mupen64plus-debug with
dummy video/audio/input and the HLE RSP plugin, then breaks at the game's boot
entry and early initialization functions to prove the ROM loads and executes.

Example:
    python3 tools/mupen64plus-debug/mupen_smoke.py
    python3 tools/mupen64plus-debug/mupen_smoke.py --rom build/shadowman-plus.z64
"""
from __future__ import annotations

import argparse
import hashlib
import os
import pty
import re
import select
import shutil
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

BASE = Path(__file__).resolve().parent
REPO = BASE.parents[1]
FRONTEND = BASE / "mupen64plus"
CORE = BASE / "lib" / "libmupen64plus.so.2.0.0"
RSP = BASE / "plugins" / "mupen64plus-rsp-hle.so"
DATA = BASE / "data"
DEFAULT_ROM = REPO / "build" / "game.z64"

# Physical addresses (KSEG0 masked) of the Shadowman boot path.
BOOT_POINTS = [
    (0x00103060, "func_80103060 (game boot entry)"),
    (0x001030A0, "func_80103060 post-clear path"),
    (0x001034E0, "func_801034E0 (boot setup call)"),
    (0x001069C0, "func_801069C0 (boot data init call)"),
]


class DebuggerError(RuntimeError):
    pass


class Debugger:
    def __init__(self, rom: Path, log_path: Path, timeout: float):
        self.rom = rom
        self.log_path = log_path
        self.timeout = timeout
        self.tmp = Path(tempfile.mkdtemp(prefix="shadowman-mupen-"))
        self.home = self.tmp / "home"
        self.conf = self.tmp / "conf"
        self.home.mkdir()
        self.conf.mkdir()
        # Reuse the user's config as a template when present (avoid first-run warnings).
        user_cfg = Path.home() / ".config" / "mupen64plus" / "mupen64plus.cfg"
        if user_cfg.is_file():
            shutil.copyfile(user_cfg, self.conf / "mupen64plus.cfg")
        self.master = self.slave = None
        self.proc = None
        self.buffer = ""
        self.log = None

    def start(self) -> str:
        for path in (FRONTEND, CORE, RSP):
            if not path.is_file():
                raise DebuggerError(f"missing debugger asset: {path}")
        args = [
            str(FRONTEND),
            "--corelib", str(CORE),
            "--configdir", str(self.conf),
            "--datadir", str(DATA),
            "--plugindir", str(BASE / "plugins"),
            "--rsp", str(RSP),
            "--gfx", "dummy",
            "--audio", "dummy",
            "--input", "dummy",
            "--debug",
            "--emumode", "0",
            "--nosaveoptions",
            str(self.rom),
        ]
        self.log = self.log_path.open("w", encoding="utf-8")
        self.log.write("COMMAND: " + repr(args) + "\n")
        self.log.flush()
        self.master, self.slave = pty.openpty()
        env = os.environ.copy()
        env["HOME"] = str(self.home)
        env["TERM"] = "dumb"
        self.proc = subprocess.Popen(
            args,
            stdin=self.slave,
            stdout=self.slave,
            stderr=self.slave,
            cwd=str(BASE),
            env=env,
            close_fds=True,
            start_new_session=True,
        )
        os.close(self.slave)
        self.slave = None
        return self.read_until(r"\(dbg\) ", self.timeout)

    def read_until(self, pattern: str, timeout: float | None = None) -> str:
        deadline = time.monotonic() + (self.timeout if timeout is None else timeout)
        regex = re.compile(pattern, re.I | re.S)
        while True:
            match = regex.search(self.buffer)
            if match:
                out, self.buffer = self.buffer[:match.end()], self.buffer[match.end():]
                if self.log:
                    self.log.write(out)
                    self.log.flush()
                return out
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                tail = self.buffer[-1500:]
                raise DebuggerError(f"timed out waiting for {pattern!r}; output tail: {tail!r}")
            ready, _, _ = select.select([self.master], [], [], min(remaining, 0.25))
            if not ready:
                if self.proc.poll() is not None:
                    raise DebuggerError(f"debugger exited ({self.proc.returncode}); output tail: {self.buffer[-1500:]!r}")
                continue
            try:
                chunk = os.read(self.master, 65536).decode("utf-8", "replace")
            except OSError as exc:
                raise DebuggerError(f"debugger PTY closed: {exc}; output tail: {self.buffer[-1500:]!r}") from exc
            if not chunk:
                raise DebuggerError(f"debugger PTY EOF; output tail: {self.buffer[-1500:]!r}")
            self.buffer += chunk

    def command(self, text: str, timeout: float | None = None) -> str:
        os.write(self.master, (text + "\n").encode())
        return self.read_until(r"\(dbg\) ", timeout)

    def break_at(self, address: int, timeout: float | None = None) -> str:
        add = self.command(f"bp add 0x{address:08X} 0 8")
        if f"Added breakpoint at 0x{address:08X}" not in add:
            raise DebuggerError(f"breakpoint add failed: {add!r}")
        self.command("run")
        hit = self.read_until(rf"PC at 0x{address:08X}\.", timeout)
        trig = self.command("bp trig")
        if not re.search(rf"Breakpoint @ PC 0x{address:08X} triggered on 0x[0-9A-Fa-f]+ \[  X\]", trig, re.I):
            raise DebuggerError(f"breakpoint trigger mismatch at 0x{address:08X}: {trig!r}")
        pc = self.command("pc")
        if f"PC: {address:08X}" not in pc:
            raise DebuggerError(f"PC mismatch at 0x{address:08X}: {pc!r}")
        rm = self.command(f"bp rm 0x{address:08X}")
        if "removed" not in rm:
            raise DebuggerError(f"breakpoint remove failed: {rm!r}")
        return hit

    def stop(self) -> None:
        if self.proc is not None and self.proc.poll() is None:
            try:
                if self.master is not None:
                    os.write(self.master, b"exit\n")
                self.proc.wait(timeout=10)
            except Exception:
                try:
                    os.killpg(self.proc.pid, signal.SIGTERM)
                    self.proc.wait(timeout=3)
                except Exception:
                    try:
                        os.killpg(self.proc.pid, signal.SIGKILL)
                    except Exception:
                        pass
        for fd in (self.slave, self.master):
            if fd is not None:
                try:
                    os.close(fd)
                except OSError:
                    pass
        self.slave = self.master = None
        if self.log:
            self.log.close()
            self.log = None
        shutil.rmtree(self.tmp, ignore_errors=True)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, default=DEFAULT_ROM)
    parser.add_argument("--timeout", type=float, default=45.0)
    parser.add_argument("--log", type=Path, default=None)
    args = parser.parse_args()
    rom = args.rom.expanduser().resolve()
    if not rom.is_file():
        print(f"ROM not found: {rom}", file=sys.stderr)
        return 2
    log_path = args.log or (BASE / "logs" / f"smoke-{time.strftime('%Y%m%d-%H%M%S')}.log")
    log_path.parent.mkdir(parents=True, exist_ok=True)
    digest = hashlib.sha1(rom.read_bytes()).hexdigest()
    print(f"ROM: {rom} ({rom.stat().st_size} bytes, sha1 {digest})")
    dbg = Debugger(rom, log_path, args.timeout)
    try:
        init = dbg.start()
        if "Debugger initialized" not in init:
            raise DebuggerError("debugger did not initialize")
        for address, label in BOOT_POINTS:
            dbg.break_at(address)
            print(f"HIT 0x{address:08X}: {label}")
            if address == 0x001069C0:
                mem = dbg.command("mem /1w 0x80075B10")
                if not re.search(r"\b000000ff\b", mem):
                    raise DebuggerError(f"expected boot-state marker 0x000000FF at 0x80075B10, got: {mem!r}")
                print("MEM 0x80075B10 = 000000FF (boot state initialized)")
        os.write(dbg.master, b"exit\n")
        dbg.proc.wait(timeout=10)
        if dbg.log:
            dbg.log.write("\r\n(boot smoke exit)\r\n")
        print(f"SMOKE TEST PASS (log: {log_path})")
        return 0
    except Exception as exc:
        print(f"SMOKE TEST FAIL: {exc}", file=sys.stderr)
        print(f"log: {log_path}", file=sys.stderr)
        return 1
    finally:
        dbg.stop()


if __name__ == "__main__":
    raise SystemExit(main())
