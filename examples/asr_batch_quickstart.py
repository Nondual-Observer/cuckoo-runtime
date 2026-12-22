#!/usr/bin/env python3
"""Minimal batched ASR quickstart using Cuckoo Runtime (zero PyTorch required).

Usage:
  export CUCKOO_LIB_PATH=/path/to/cuckoo-engine-bin-.../lib/libsph_shared.so
  PYTHONPATH=./python python3 examples/asr_batch_quickstart.py \
      --model cohere-transcribe-2-nano-cuckoo.sph \
      --audio clip1.wav clip2.wav --backend auto --topk 4
"""
from __future__ import annotations

import argparse
import os
import sys
import wave
from pathlib import Path

import numpy as np

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "python"))
import cuckoo_engine as sdk  # noqa: E402


def load_wav_16k_mono(path: Path) -> np.ndarray:
    with wave.open(str(path), "rb") as wf:
        if wf.getframerate() != 16000 or wf.getnchannels() != 1 or wf.getsampwidth() != 2:
            raise ValueError(f"{path}: expected 16 kHz mono 16-bit PCM WAV")
        raw = wf.readframes(wf.getnframes())
    return np.frombuffer(raw, dtype=np.int16).astype(np.float32) / 32768.0


def main() -> int:
    ap = argparse.ArgumentParser(description="Cuckoo Runtime batched ASR example")
    ap.add_argument("--model", type=Path, required=True, help="Path to Cohere, Whisper, or GigaAM .sph file")
    ap.add_argument("--audio", type=Path, nargs="+", required=True, help="One or more 16 kHz mono WAV files")
    ap.add_argument("--backend", default="auto", choices=["auto", "cuda", "metal", "cpu"])
    ap.add_argument("--lib", default=os.environ.get("CUCKOO_LIB_PATH", ""), help="Path to libsph_shared.{so,dylib}")
    ap.add_argument("--language", default="en", help="Language code for Cohere/Whisper (e.g. en, de, fr, ru)")
    ap.add_argument("--topk", type=int, default=0, help="Return top-k token IDs and logprobs (0..8)")
    args = ap.parse_args()

    clips = [load_wav_16k_mono(p) for p in args.audio]
    lib_arg = args.lib if args.lib else None

    with sdk.CuckooModel(str(args.model), lib_path=lib_arg) as model:
        with model.create_session(backend=args.backend, audio_dither=0.0, compute="turbo") as sess:
            results = sess.transcribe_batch_pcm(
                clips,
                language=args.language,
                max_tokens=512,
                compute="turbo",
                topk_per_token=args.topk,
            )

    for wav_path, res in zip(args.audio, results):
        print(f"[{wav_path.name}] tokens={res.num_tokens} gpu_enc={res.gpu_encoder_active} text={res.text}")
        if args.topk > 0 and res.token_topk_logprobs:
            first_k = res.token_topk_logprobs[0]
            print(f"  first-token top-{len(first_k)} logprobs: {[round(x, 4) for x in first_k]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
