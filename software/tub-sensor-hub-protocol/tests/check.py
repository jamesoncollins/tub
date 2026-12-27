"""Compare both native builds with every register in the published directory."""
import os
from pathlib import Path
import re
import subprocess
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]


def directory():
    spec = (ROOT / "register-map.md").read_text(encoding="utf-8")
    table = spec.split("## Block directory", 1)[1].split("## Status", 1)[0]
    rows = {}
    for line in table.splitlines():
        if not re.match(r"^\| [0-9A-F]{2}", line):
            continue
        ids, _, access, size = (s.strip() for s in line.strip("|").split("|"))
        bounds = [int(n, 16) for n in ids.split("–")]
        for reg in range(bounds[0], bounds[-1] + 1):
            if reg in rows:
                raise ValueError(f"Overlapping register {reg:02X}")
            rows[reg] = f"{reg:02X} {access} {size}"
    return [rows[r] for r in sorted(rows)]


def main():
    expected = directory()
    with tempfile.TemporaryDirectory() as tmp:
        for compiler, standard in [(os.getenv("CC", "gcc"), "c11"),
                                   (os.getenv("CXX", "g++"), "c++11")]:
            binary = Path(tmp) / "protocol.exe"
            lang = "c++" if standard == "c++11" else "c"
            subprocess.run([compiler, "-x", lang, "-std=" + standard, "-Wall",
                            "-Wextra", "-Werror", "-pedantic", "-I", ROOT / "include",
                            ROOT / "tests/protocol.c", "-o", binary], check=True)
            actual = subprocess.check_output([binary], text=True).splitlines()
            # Windows may briefly retain the executable after the process exits.
            for delay in (0.05, 0.1, 0.25, 0.5, 0):
                try:
                    binary.unlink()
                    break
                except PermissionError:
                    if not delay:
                        raise
                    time.sleep(delay)
            if actual != expected:
                raise ValueError(f"Header and spec differ: {set(actual) ^ set(expected)}")
            print(f"{standard}: wire vectors passed, {len(actual)} blocks match")


if __name__ == "__main__":
    main()
