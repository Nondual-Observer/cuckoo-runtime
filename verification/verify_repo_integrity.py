#!/usr/bin/env python3
"""Offline repository integrity, ABI header, and closed-source hygiene verifier.

Runs cleanly under `python3 -O` with zero external dependencies and zero model downloads.
"""
from __future__ import annotations

import hashlib
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FORBIDDEN_SRC_SUFFIXES = {".cpp", ".cc", ".cxx", ".cu", ".cuh", ".mm", ".metal", ".so", ".dylib", ".dll"}


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        while True:
            chunk = f.read(1024 * 1024)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def verify_no_private_sources() -> None:
    leaks = []
    for p in ROOT.rglob("*"):
        if not p.is_file() or ".git" in p.parts:
            continue
        if p.suffix.lower() in FORBIDDEN_SRC_SUFFIXES:
            leaks.append(str(p.relative_to(ROOT)))
    if leaks:
        raise RuntimeError(f"Disallowed engine source or native binary committed in SDK repo: {leaks}")


def verify_sha256sums() -> int:
    manifest = ROOT / "SHA256SUMS.txt"
    if not manifest.is_file():
        raise FileNotFoundError("Missing SHA256SUMS.txt")
    checked = 0
    for line in manifest.read_text(encoding="utf-8").splitlines():
        s = line.strip()
        if not s or s.startswith("#"):
            continue
        parts = s.split(None, 1)
        if len(parts) != 2:
            raise ValueError(f"Malformed SHA256SUMS.txt line: {s!r}")
        expected, rel = parts[0].lower(), parts[1].strip()
        target = ROOT / rel
        if not target.is_file():
            raise FileNotFoundError(f"Missing file listed in SHA256SUMS.txt: {rel}")
        actual = sha256_file(target)
        if actual != expected:
            raise RuntimeError(f"SHA-256 mismatch for {rel}: got {actual}, expected {expected}")
        checked += 1
    if checked == 0:
        raise RuntimeError("SHA256SUMS.txt contains 0 entries")
    return checked


def verify_abi_headers() -> None:
    py_sdk = ROOT / "python/cuckoo_engine.py"
    hdr = ROOT / "include/sph/sph_format.h"
    proc = subprocess.run(
        [sys.executable, "-B", "-O", str(py_sdk), "--verify-abi-headers", str(hdr)],
        capture_output=True,
        text=True,
        check=False,
    )
    if proc.returncode != 0:
        raise RuntimeError(f"ABI header verification failed:\n{proc.stdout}\n{proc.stderr}")


def verify_license() -> None:
    lic = (ROOT / "LICENSE").read_text(encoding="utf-8")
    if "No patent license is granted for commercial use." not in lic:
        raise RuntimeError("LICENSE missing mandatory non-commercial patent reservation clause")


def main() -> int:
    verify_no_private_sources()
    verify_license()
    verify_abi_headers()
    n_files = verify_sha256sums()
    print(f"CUCKOO_RUNTIME_REPO_INTEGRITY_OK: {n_files} files verified, C11 ABI OK, 0 private sources.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
