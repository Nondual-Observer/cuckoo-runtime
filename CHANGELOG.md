# Changelog

All notable releases of the public **Cuckoo Runtime** binary SDK are documented here.
This project follows Semantic Versioning; `v3.0.0` unifies all previous v1/v2/v3/v4 LLM, MoE, VLM, and ASR `.sph` containers under a single engine release.

## v3.0.0 (2027-01-01)

Unified Cuckoo Engine v3.0.0 release with Unified E8 container support (`SPHUNIF`), three-tier MoE memory residency (`FULL` / `GPU_RAM` / `SSD`), SSD-resident PLE n-gram tables, Windows x64 MSVC 2022 support, and five-platform hardware verification across 47 of 47 automated CTest targets.

### Highlights
- **Unified `.sph` E8 Support and Companion Linkage:** reads all four container generations (`SPH3V30`, `SPH4CPU`, `SPH4F64`, and `SPHUNIF`) natively without reconversion. Adds `SPH_REQ_FEAT_D36_E8_MATH`, unsigned E4M4 scales with explicit exponent bias streams, `I8_SYM_AMAX`, and materialized symmetric Hadamard transforms in `include/sph/sph_format.h`. Companion PLE and MTP shards verify cryptographically against the Core `base_content_digest` before GPU allocation.
- **Qwen4-35B-A3B (Cuckoo 4-8-8, 4.6 bpw) Ready on Consumer and Workstation Silicon:**
  - Disk footprint 31.5 GB total (20.1 GB Core + 10.9 GB PLE on SSD + 0.49 GB MTP draft), 3.61x smaller than 16-bit (113.7 GB).
  - Cross-silicon parity: identical 33-step token and logit checksums across Tesla T4 16 GB (GPU+RAM tier, 5.01 tok/s, 6,787 VRAM slots, 0 disk reads), NVIDIA A40 48 GB (FULL tier, 17.19 tok/s), and RTX 4090 24 GB (FULL tier, 31.31 tok/s, 20.4 GB peak VRAM).
  - Apple M1 Max 32 GB Metal (FULL auto): 42.18 tok/s prefill (512 tokens), 8.41 tok/s M1 decode, and 13.71 tok/s with MTP K=3 (70.83% acceptance, exact greedy parity). Direct SSD tier verified at 3.56 tok/s.
- **Four Prebuilt Release Platforms (Frozen C11 ABI, 213 Exported Symbols, 0 C++ Leaks):**
  - Linux x86-64 CUDA 12.4 static (`sm_75;80;86;89;90`, glibc 2.35).
  - Linux x86-64 CPU (glibc 2.35, safe runtime dispatch for AVX-512 VNNI / AVX2 / scalar).
  - macOS arm64 Apple Metal (Apple Silicon M1 – M4, zero third-party runtime deps).
  - Windows x64 CPU (MSVC 2022, runtime AVX-512 VNNI / AVX2 dispatch, `dumpbin` 213 of 213 exact C11 symbols).
- **Verified Extensibility and Regression Gates:**
  - Added standalone `examples/consumer_hermes_c11.c` consumer verifying zero-core-edit plugin architecture across CUDA (0-ULP T4 = A40 = RTX 4090), Metal, and CPU.
  - RTX 4090 verified speeds: Dense Q4 Graph 523.06 tok/s, Qwen3.5-4B 4,983.13 prefill / 195.24 M1 / 276.28 MTP K=3, Qwen3.5-9B 3,431.57 prefill / 122.93 M1 / 153.73 MTP K=3.
  - A40 Xeon AVX-512 VNNI verified 32 of 34 CUDA `compute-sanitizer` probes exit 0 (2 probes timed out without benchmark-skip flag; follow-up scheduled on standalone RTX 3060 12 GB + 32 GB RAM workstation).
- **New Public Documentation Suite (`docs/` and `article/`):**
  - `docs/SPH_UNIFIED_FORMAT.md`, `docs/MEMORY_TIERS_AND_MOE.md`, `docs/ENGINE_V3_ARCHITECTURE.md`, `docs/MIGRATION_V1_V2_TO_V3.md`, plus `article/QWEN4_35B_A3B_EN.md` and `article/QWEN4_35B_A3B_RU.md`.

## v0.2.3 (2026-12-27)

CUDA Roofline Recovery, DeltaNet WY shared-memory optimization, Apple Metal / ARM64 CPU kernel upgrades, and additive C11 ABI `v1.7` (213 exported symbols).

### Highlights
- Replaced legacy cuBLAS GEMM paths in hot decode/prefill loops with register-resident swizzled spherical kernels (0 B ptxas spills, 27 of 27 `cuckoo_bench` PASS).
- Compacted GatedDeltaNet WY prefill shared memory to 32,768 B or less (2.50x faster 4K prefill on Tesla T4).
- Single-step Tesla T4 decode without MTP outpaced `llama.cpp Q4_K_M` on both Qwen3.5-4B (58.29 tok/s; 91.56 tok/s K=2) and Qwen3.5-9B (33.31 tok/s; 53.38 tok/s K=2).
- Added 3 Observer Loop Guard v2.5 escalation symbols plus SentencePiece byte-fallback fix for Cohere ASR.
- Linux x86-64 portability refresh eliminated pre-CPUID EVEX/VEX emission in AVX dispatch initialization (glibc 2.35).

## v0.2.0 (2026-12-25)

Continuous-batching multi-slot GPU LLM pool, zero-framework OpenAI-compatible HTTP server (`python/serve_cuckoo.py`) with tool calling up to 262,144 tokens and 4-bit spherical KV cache, and additive Cohere 10-ms alignment C11 ABI (210 symbols).

## v0.1.1 (2026-12-22, Public Beta)

Zenodo archival metadata release (`CITATION.cff`, `.zenodo.json`) carrying forward certified `v0.1.0` binaries.

## v0.1.0 (2026-12-22, Public Beta)

First public closed-binary SDK release with Linux CUDA 12.6, macOS Apple Metal, Linux CPU archives, batched GPU ASR, and offline verification script.
