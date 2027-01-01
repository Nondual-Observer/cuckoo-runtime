# Cuckoo Engine v3.0.0 Architecture Overview

This document describes the engineering design of Cuckoo Engine v3.0.0 (`libsph_shared`), a standalone native inference runtime built in C11 and C++17 (`-fno-exceptions -fno-rtti`) for spherical-compressed language, vision-language, Mixture-of-Experts (MoE), and speech models.

## 1. Execution Core and Frozen C11 ABI

Every consumer, whether CLI tool, Python wrapper, OpenAI HTTP server, or custom C application, calls into a single shared library exposing **213 frozen C11 symbols** (`include/sph/*.h`).

- **Zero C++ ABI leakage:** public headers are strict C11. Internal C++17 objects stay hidden behind opaque handles and symbol export maps (`libsph_exports_darwin.txt`, `libsph_exports_linux.map`, `libsph_exports_win.def`), verified offline and via `dumpbin /EXPORTS` on Windows MSVC 2022 builds (213 of 213 exact matches, zero mangled symbols).
- **Zero-allocation hot paths:** workspace memory, KV cache slabs, and recurrent state buffers are pre-allocated during model/session creation. The decode loop executes without heap allocations.
- **Explicit route telemetry:** an integrated telemetry tracker records which optimized backend executes every single operator call. Release verification runs fail automatically if any operator silently drops to a legacy or scalar fallback (zero unexpected fallbacks across verified models).

## 2. Backend Dispatch and Hardware Targets

Hardware dispatch is resolved safely at runtime after CPUID/device capability checks, preventing illegal-instruction crashes on older processors.

| Backend | Target Hardware | Highlights |
| :--- | :--- | :--- |
| CUDA v3 | NVIDIA sm_75, sm_80, sm_86, sm_89, sm_90 | Static CUDA 12.4 runtime on Linux, register-resident spherical and E8 GEMV/GEMM kernels, CUDA Graph decode capture, DeltaNet WY prefill <= 32,768 B shared memory, zero cuBLAS hot-path calls |
| Metal v3 | Apple Silicon M1 – M4 | Unified memory residency, fused Metal pipeline state catalog, dynamic working-set budgeting, zero external runtime dependencies |
| CPU x86-64 | Intel and AMD x86-64 (Linux, Windows MSVC 2022) | Safe pre-CPUID scalar init, runtime dispatch to AVX-512 VNNI (`e8`, `i8`, `rq` kernels) or AVX2, zero EVEX/VEX instructions in dispatch prologues |
| CPU ARM64 | Apple Silicon, Linux arm64, mobile targets | Runtime dispatch for NEON, DotProd, and i8mm kernels |

## 3. Numerical Hygiene and Mixed-Precision Rules

Data-free 4-bit quantization stays accurate on deep reasoning and long contexts by keeping fragile operations in high precision:

- **Raw 32-bit control parameters:** RMSNorm weights, MoE routers, and GatedDeltaNet decay gates remain in unmodified 32-bit floating point.
- **Split-Q4 attention and phase precision:** attention keys and values use split 4-bit spherical compression with 64-bit range reduction (`rem2pi`) for rotary phases on ultra-long contexts, avoiding drift out to 1M tokens.
- **Fast symmetric 8-bit activations:** activation dot products use symmetric int8 scaling (`fast_q8_act`) matched to each backend's native integer multiply-accumulate instructions.
- **Exact cross-silicon parity:** on frozen Qwen4-35B-A3B E8 checkpoints, Tesla T4 (GPU+RAM tier), NVIDIA A40 (full tier), and RTX 4090 (full tier) produce identical token IDs and identical logit checksums (`fnv64 = f3aa265d25326926`) across all 33 evaluated steps.

## 4. Speculative Decoding with Exact State Rollback

Hybrid architectures combining GatedDeltaNet (linear recurrence) and full softmax attention complicate speculative decoding: when a draft token is rejected, a naive linear state cannot simply truncate a KV cache index.

Cuckoo Engine solves this with **exact checkpoint-replay rollback**: before verifying a Multi-Token Prediction (MTP) draft burst, the engine snapshots the compact recurrent state buffer. On partial acceptance, the state replays only the accepted prefix so the output matches single-step greedy decoding bit-for-bit.

On Apple M1 Max with Qwen4-35B-A3B E8, MTP K=3 achieves 70.83% draft acceptance and boosts decode throughput from 8.41 tok/s to 13.71 tok/s with exact greedy token parity. On RTX 4090, MTP K=3 boosts Qwen3.5-4B from 195.24 tok/s to 276.28 tok/s (75.00% acceptance) and Qwen3.5-9B from 122.93 tok/s to 153.73 tok/s (68.09% acceptance).

## 5. Observer Loop Guard v2.5 and Execution Passport

Every `.sph` container embeds an execution passport describing default sampling rules, thinking delimiters, and optional damping thresholds. At runtime, Observer Loop Guard v2.5 detects repetitive n-gram or phase loops directly from token and state dynamics without external wordlists or regex hacks, escalating cleanly through bounded damping interventions via the additive C11 API hooks (`sph_loop_guard_escalation_v17_*`).

## 6. Clean Extensibility: The Hermes Plugin Example

To verify that new model architectures can plug into Cuckoo Engine without modifying core dispatch tables or runtime loops, the SDK ships a standalone reference consumer (`examples/consumer_hermes_c11.c`). The corresponding Hermes grouped-query-attention plugin inside the engine registers itself in 490 lines of code with zero edits to the core runtime, executes across CUDA, Metal, and CPU with zero unexpected fallbacks, and matches outputs across T4, A40, and RTX 4090 bit-for-bit (and within relative L2 error 2.34e-7 between Apple Metal and CPU).

## 7. Verification Scope

Release v3.0.0 passed 47 of 47 automated CTest targets with zero compiler warnings across Apple M1 Max (Metal + ASan/UBSan + TSan), Windows x64 MSVC 2022 (`dumpbin` 213 of 213 symbols, 6 of 6 installed consumers), NVIDIA Tesla T4, NVIDIA A40 + Intel Xeon AVX-512 VNNI, and NVIDIA RTX 4090. On A40, 32 of 34 CUDA `compute-sanitizer` sub-probes passed with exit code 0; two long-running sanitizer sub-probes hit time limits without a benchmark-skip flag and are scheduled for follow-up inspection on a dedicated RTX 3060 12 GB workstation.
