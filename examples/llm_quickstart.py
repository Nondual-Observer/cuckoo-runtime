#!/usr/bin/env python3
"""Minimal LLM quickstart invoking the prebuilt cuckoo_llm CLI.

Usage:
  python3 examples/llm_quickstart.py \
      --bin /path/to/cuckoo-engine-bin-.../bin/cuckoo_llm \
      --model qwen35-4b-cuckoo-v2-s63.sph \
      --tokenizer tokenizer.json \
      --prompt "Compute 17 * 23 and show the steps briefly."
"""
from __future__ import annotations

import argparse
import subprocess
from pathlib import Path


def main() -> int:
    ap = argparse.ArgumentParser(description="Cuckoo Runtime LLM CLI quickstart")
    ap.add_argument("--bin", type=Path, required=True, help="Path to prebuilt cuckoo_llm executable")
    ap.add_argument("--model", type=Path, required=True, help="Path to Qwen3.5 .sph file")
    ap.add_argument("--tokenizer", type=Path, required=True, help="Path to tokenizer.json")
    ap.add_argument("--backend", default="auto", choices=["auto", "cuda", "metal", "cpu"])
    ap.add_argument("--mode", default="thinking", choices=["thinking", "no_think", "raw"])
    ap.add_argument("--prompt", default="Compute 17 * 23 and show the steps briefly.")
    args = ap.parse_args()

    cmd = [
        str(args.bin),
        "--model", str(args.model),
        "--tokenizer", str(args.tokenizer),
        "--backend", args.backend,
        "--kv-codec", "fp16",
        "--mode", args.mode,
        "--prompt", args.prompt,
    ]
    proc = subprocess.run(cmd, check=False)
    return int(proc.returncode)


if __name__ == "__main__":
    raise SystemExit(main())
