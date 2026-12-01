"""Recompute the Q9 bound, equality property, and census with no third-party modules."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise RuntimeError("Run this checker with assertions enabled.")
    subprocess.run([sys.executable, str(HERE / "equality9.py")], check=True)
    data = subprocess.check_output([sys.executable, str(HERE / "make_input.py"), str(HERE)])
    with tempfile.TemporaryDirectory() as scratch:
        binary = Path(scratch) / "q9-audit"
        subprocess.run([os.environ.get("CXX", "c++"), "-std=c++17", "-O3", "-Wall",
                        "-Wextra", "-pedantic", str(HERE / "replay.cpp"), "-o", str(binary)],
                       check=True)
        results = subprocess.check_output([str(binary)], input=data)
    sys.stdout.buffer.write(results)
    sys.stdout.buffer.flush()
    assert results.decode().splitlines() == (HERE / "replay.log").read_text().splitlines()
    print("Recomputed census matches every line of the archived output.")


if __name__ == "__main__":
    main()
