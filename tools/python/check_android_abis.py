#!/usr/bin/env python3
"""Check that the Android Gradle configuration declares all supported ABIs."""

from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
GRADLE_FILE = ROOT / "android-app" / "app" / "build.gradle"
EXPECTED = {"armeabi-v7a", "arm64-v8a", "x86", "x86_64"}

def main() -> int:
    text = GRADLE_FILE.read_text(encoding="utf-8")
    match = re.search(r"abiFilters\s+([^\n]+)", text)
    if not match:
        print("ERROR: abiFilters declaration not found", file=sys.stderr)
        return 1
    declared = set(re.findall(r"'([^']+)'", match.group(1)))
    missing = EXPECTED - declared
    extra = declared - EXPECTED
    if missing or extra:
        print(f"ERROR: missing={sorted(missing)}, extra={sorted(extra)}", file=sys.stderr)
        return 1
    print("Android ABI configuration OK:", ", ".join(sorted(declared)))
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
