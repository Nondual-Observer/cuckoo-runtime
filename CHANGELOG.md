# Changelog

All notable releases of the public **Cuckoo Runtime** binary SDK are documented here.
This project follows Semantic Versioning starting from `v0.1.0` (Public Beta).

## v0.2.3 (2026-12-27)

CUDA Roofline Recovery, DeltaNet WY shared-memory optimization, Apple Metal / ARM64 CPU kernel upgrades, and additive C11 ABI `v1.7` (213 exported symbols, frozen snapshot `6ccfdc6`).

### Highlights
- **CUDA Roofline Recovery and Zero-Spill Kernels (NVIDIA Tesla T4, CUDA 13.0):**
  - Replaced legacy cuBLAS GEMM paths in hot decode/prefill loops with register-resident swizzled spherical kernels (`0 B` ptxas spills, `32` registers on `k_v20_dn_m1_state_256blk_f32`, `lm_head` up to 249.9 GB/s in `cuckoo_bench` 27/27 PASS with 0 hot-path allocations).
  - Compacted GatedDeltaNet WY prefill shared memory to 32,768 B or less (31,280 / 28,592 / 32,336 B), delivering 2.50x faster 4,195-token prefill on Tesla T4 (1,053.9 tok/s on Qwen3.5-4B, 717.2 tok/s on Qwen3.5-9B) with 128/128 bit-exact turbo vs. WY FP32 parity.
  - Single-step Tesla T4 decode without MTP now beats `llama.cpp Q4_K_M` on both models: Qwen3.5-4B (`Cuckoo 4-8-4`, 4.7 bpw, 2.55 GB) reaches **58.29 tok/s** (148.6 GB/s effective; 83.94 tok/s K=1, 91.56 tok/s K=2) vs. 55.50 tok/s; Qwen3.5-9B (`Cuckoo 4-8-6`, 4.9 bpw, 5.61 GB) reaches **33.31 tok/s** (186.9 GB/s effective; 52.09 tok/s K=1, 53.38 tok/s K=2) vs. 28.62 tok/s (+16.4%).
- **Apple Silicon Metal and ARM64 CPU 8T Speedups (carried from P8 / v0.2.2 into v0.2.3):**
  - Qwen3.5-4B Metal reaches 59.4 tok/s (prose, K=1) and 64.0 tok/s (code, K=2) with 430.8 tok/s 512-tok prefill and 181.1 tok/s 16K prefill (3.30x vs. strict); ARM64 CPU 8T reaches 24.08 tok/s (K=0) and 29.10 tok/s (K=2) with 150.8 tok/s prefill (5.29x vs. strict).
  - Qwen3.5-9B Metal reaches 41.1 tok/s (prose, K=1), 46.7 tok/s (thinking default), and 47.6 tok/s (code, K=1) with 143.5 tok/s 16K prefill (3.01x vs. strict).
- **Additive C11 ABI `v1.7` (213 exported symbols, 0 C++ leaks):** added 3 Observer Loop Guard v2.5 escalation symbols (`sph_loop_guard_escalation_v17_init`, `sph_loop_guard_get_escalation_v17`, `sph_runtime_llm_batch_damp_gdn_v17`) plus SentencePiece byte-fallback fix for Cohere ASR.
- **Full 4/4 CUDA Compute Sanitizer and Cross-Platform Certification:** 33/33 ctest PASS on both NVIDIA Tesla T4 (CUDA 13.0) and Apple M1 Max (Metal + CPU), 8/8 D-30 gates PASS, 0 compiler warnings, and clean `compute-sanitizer` across all 4 checkers (`memcheck=0`, `synccheck=0`, `initcheck=0`, `racecheck=13/13 clean with 0 errors and 0 warnings`).
- **Linux x86_64 Portability Hotfix (D-31h, in-place v0.2.3 Linux archive refresh):** eliminated pre-CPUID EVEX/VEX emission in AVX dispatch initialization so both Linux archives run cleanly on all x86_64 CPUs without AVX-512 (verified on AMD EPYC 7402P with 0 SIGILL), rebuilt against Ubuntu 22.04 (`glibc 2.35`) for Ubuntu 22.04 and 24.04 compatibility.

## v0.2.0 (2026-12-25)

Major runtime, serving, and ABI expansion bringing native continuous-batching GPU execution, OpenAI-compatible HTTP serving with agentic tool calling, 262K-token 4-bit spherical KV cache, and additive C11 ABI `v1.6` (210 exported symbols).

### Highlights
- **Continuous-Batching Multi-Slot GPU LLM Pool (C11 ABI `v1.6`):** added `sph_runtime_llm_batch_pool_create_v16`, `sph_runtime_llm_batch_prefill_slot_v16`, and `sph_runtime_llm_batch_decode_step_v16` alongside Roofline CUDA 13.0 kernels (`Swz4Q4` WMMA, small-N FP32, `qtile8` GQA prefill, bulk H2D).
- **Zero-Framework OpenAI-Compatible HTTP Server (`python/serve_cuckoo.py`) and Harbor Launcher (`scripts/serve_cuckoo.sh`):**
  - Endpoints: `/health`, `/v1/models`, `/v1/memory`, `/metrics`, `/apply-template`, `/v1/chat/completions` (JSON + SSE streaming), `/v1/completions`.
  - Full `tools`, `tool_choice`, and multi-turn `tool_calls` support for coding agents (`Pi 1.10.0`), SSE client-disconnect abort handling, and live `min_vram_gb` memory passports.
  - Verified 12/12 Pi scenarios up to 262,144-token context capacity on Apple Metal (Qwen3.5-4B 6.05 GB min VRAM, Qwen3.5-9B 8.51 GB min VRAM) and NVIDIA Tesla T4 CUDA (Qwen3.5-9B 9.60 GB min VRAM, plus 258,575-token NIAH tool call at 9.54 GB min VRAM).
- **Sampling and Guard Precision Fixes (`v2.1-turbo` / `v1.6.2`):** one-shot `pp_reset_on_think` after `</think>`, closed-thinking state tracking, and clean guard phase transitions.
- **Additive Cohere 10-ms Alignment C11 ABI (`v16-align`):** added `sph_runtime_asr_get_align_info_v16`, `sph_runtime_asr_align_words_v16`, and `sph_runtime_asr_align_cached_v16` (210/210 synchronized exports across Darwin, Linux, and Windows).

## v0.1.1 (2026-12-22, Public Beta — Zenodo Archival Release)

Archival metadata release enabling automated Zenodo Concept + Version DOI minting for `Nondual-Observer/cuckoo-runtime`, carrying forward the exact certified `b117772` three-platform binary SDK archives from `v0.1.0`.

### Changes
- Added `.zenodo.json` with canonical authorship (`Igor M. Zhuk`, ORCID `0009-0003-1670-8388`), related publication DOIs, and explicit `Cuckoo Non-Commercial Research License v1.0` / patent reservation metadata.
- Updated `CITATION.cff` to `v0.1.1` and refreshed `SHA256SUMS.txt` (`verification/verify_repo_integrity.py` PASS, 0 private sources).
- Preserved byte-identical certified `b117772` binary archives (`linux-x86_64-cuda`, `macos-arm64-metal`, `linux-x86_64-cpu`) and frozen C11 ABI `v1.5`.

## v0.1.0 (2026-12-22, Public Beta)

First public closed-binary SDK preview (internal engine snapshot `b117772`, frozen C11 ABI `v1.5`, 200 exported symbols).

### Highlights
- **Unified Prebuilt Native SDK:** single `libsph_shared` dynamic library plus CLI tools (cuckoo_llm, cuckoo_asr, cuckoo_bench), frozen C11 headers (`include/sph/*.h`), and zero-PyTorch Python wrapper (`python/cuckoo_engine.py`).
- **Three Certified Release Targets:**
  - Linux x86_64 CUDA 12.6 (static CUDA runtime linked, multi-arch sm_75, sm_80, sm_86, sm_89, sm_90: T4, A100, RTX 30/40, L4, H100, H200).
  - macOS arm64 Apple Metal (Apple Silicon M1 to M4, embedded Metal shaders).
  - Linux x86_64 CPU (runtime SIMD dispatch: AVX-512 VNNI, AVX2, scalar fallback).
- **Batched GPU ASR Engine:** packed variable-length multi-clip encoder and decoder batching (`sph_runtime_asr_transcribe_batch_v14`) with per-token top-k logprobs (k up to 8) and frame-level alignment timestamps.
- **Supported Model Families:**
  - ASR: Cohere Transcribe 2.0 (2.15B and Nano 456M), Whisper Large v3, GigaAM-v4 Zapformer-RNNT.
  - LLM: Qwen3.5 hybrid reasoning models (4B and 9B) with FP16 or spherical 4-bit KV cache, MTP speculative decoding, and adaptive loop damping.
- **Verification and Sanitizers:** CUDA 12.6 `compute-sanitizer` (memcheck, synccheck, racecheck: 0 errors, 0 hazards), exact single-clip vs. batched ASR parity (28/28 clips), offline C11 ABI and SHA-256 verification script (`verification/verify_repo_integrity.py`).
