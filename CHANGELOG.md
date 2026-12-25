# Changelog

All notable releases of the public **Cuckoo Runtime** binary SDK are documented here.
This project follows Semantic Versioning starting from `v0.1.0` (Public Beta).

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
