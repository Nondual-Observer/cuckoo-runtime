# Cuckoo Runtime

[![Release](https://img.shields.io/badge/Release-v0.2.3-blue.svg)](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.2.3) [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25509811.svg)](https://doi.org/10.5281/zenodo.25509811) [![C11 ABI](https://img.shields.io/badge/C11%20ABI-v1.7%20(213%20symbols)-brightgreen.svg)](include/sph/sph_runtime.h) [![Platforms](https://img.shields.io/badge/Platforms-CUDA%2013.0%20%7C%20Apple%20Metal%20%7C%20Linux%20CPU-informational.svg)](#release-downloads-v023) [![License](https://img.shields.io/badge/License-Non--Commercial%20Research%20v1.0-orange.svg)](LICENSE)

**[Russian README](README_RU.md)** · **[Technology Article (EN)](article/ARTICLE_EN.md)** · **[Статья (RU)](article/ARTICLE_RU.md)** · **[Changelog](CHANGELOG.md)** · **[C11 Headers](include/sph/sph_runtime.h)** · **[Python SDK](python/cuckoo_engine.py)** · **[OpenAI HTTP Server](python/serve_cuckoo.py)** · **[Benchmarks](benchmarks/)** · **[License](LICENSE)**

> **Author:** Igor M. Zhuk ([ORCID 0009-0003-1670-8388](https://orcid.org/0009-0003-1670-8388))  
> **Software Archive (Zenodo):** [Concept DOI: 10.5281/zenodo.25509811](https://doi.org/10.5281/zenodo.25509811)  
> **Companion Weights (Hugging Face):** [Cohere Transcribe 2.0 (2.15B)](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) · [Cohere Transcribe 2.0 Nano (456M)](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) · [Whisper Large v3](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) · [Qwen3.5-4B](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) · [Qwen3.5-9B](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) · [Qwen3.8-27B](https://huggingface.co/Nondual-Observer/Qwen3.8-27B-DOT-Cuckoo-v2)  
> **Research Preprints (Zenodo):** [Weight & KV Compression: 10.5281/zenodo.24959653](https://doi.org/10.5281/zenodo.24959653) · [CAT(0) Index & Prefill: 10.5281/zenodo.24959721](https://doi.org/10.5281/zenodo.24959721)  
> **Theory (DOT):** [Part I: 2612.00140v1](https://hexagonmath.org/2612.00140v1) · [Part II: 2612.00141v1](https://hexagonmath.org/2612.00141v1) · [DOI: 10.5281/zenodo.23481643](https://doi.org/10.5281/zenodo.23481643)  
> **License:** Cuckoo Non-Commercial Research License v1.0 ([`LICENSE`](LICENSE)). **No patent license is granted for commercial use.**  
> **Patent Pending (FIPS, RU):** No. 2026137954, No. 2026137952, No. 2026138012, No. 2026138010, No. 2026138007, No. 2026138397.

**Cuckoo Runtime** is a standalone native inference engine and closed-binary SDK for `.sph` spherical-compressed speech recognition (ASR) and hybrid reasoning language models (LLM). It ships the prebuilt native library (`libsph_shared`), CLI tools (cuckoo_asr, cuckoo_llm, cuckoo_bench), frozen C11 ABI headers, a lightweight Python wrapper (`python/cuckoo_engine.py`), and an OpenAI-compatible HTTP server (`python/serve_cuckoo.py`) with tool calling up to 262,144 tokens.

## Key Capabilities

- **Standalone deployment without heavy ML frameworks:** no PyTorch, no cuDNN, and no compiler toolchain at runtime. Linux x86_64 GPU archives statically link the CUDA 13.0 runtime and depend only on the NVIDIA driver and standard system libraries (`libc`, `libm`, `libstdc++`).
- **On-the-fly spherical execution:** 4-bit spherical weights stay packed in GPU VRAM or unified memory and decode directly inside compute registers without materializing 16-bit weight matrices. See the [technology whitepaper](article/ARTICLE_EN.md) for how spherical compression works, why fidelity holds vs. 16-bit, and speed profiles.
- **OpenAI-compatible HTTP server with 262K 4-bit KV cache:** zero-framework server (`python/serve_cuckoo.py`) and Harbor launcher (`scripts/serve_cuckoo.sh`) with OpenAI chat and completions, tool calling (`tool_calls`) for coding agents (Pi 1.10.0), live prefix caching, SSE cancellation, and live memory passports (`/v1/memory`).
- **Continuous batching for LLMs and packed ASR:** C11 ABI v1.7 (213 exported symbols, frozen snapshot `6ccfdc6`) combines a multi-slot continuous-batching GPU pool for LLMs, additive Observer Loop Guard v2.5 escalation hooks, packed variable-length multi-clip speech recognition, 10-ms Cohere forced alignment, and SentencePiece byte-fallback fixes (exported function names are listed in `include/sph/sph_runtime.h`).
- **Stable C11 ABI and 4/4 sanitizer certification:** 213 exported C11 symbols (0 C++ leaks) are checked offline against headers across all platforms; CUDA 13.0 and Apple Metal builds pass 33 of 33 ctest targets with 0 compiler warnings, 0 B register spills, 27 of 27 `cuckoo_bench` micro-benchmarks (0 hot-path allocations), and clean NVIDIA `compute-sanitizer` runs across all 4 checkers: 0 errors in memcheck, synccheck, and initcheck, plus 13 of 13 clean groups (0 errors, 0 warnings) in racecheck ([`benchmarks/cuda130_certification_v023.json`](benchmarks/cuda130_certification_v023.json)).

## Runtime Specifications and Stack Comparison

| Property | Cuckoo Runtime v0.2.3 Specification |
| :--- | :--- |
| Model Container | Single-file `.sph` (v3/v4) with embedded header, tokenizer/metadata (ASR), and SHA-256 TOC; data-free quantization |
| Weight and Gate Precision | Mixed-precision spherical profiles (`B-C-H`, 4.6 – 5.1 bpw total): 4-bit spherical base weights, 8-bit critical projections, 4/6/8-bit head/embeddings, and 32-bit recurrent gates (GatedDeltaNet) |
| Long-Context KV Cache | Built-in 4-bit spherical KV up to 262,144 tokens (8.59 -> 3.09 GB on 4B/9B, saving 5.50 GB VRAM) or dense FP16 |
| Compute and Speculation | Register-resident CUDA Roofline Recovery kernels (DeltaNet WY <= 32,768 B SMEM, 0 B spills), Apple Metal and ARM64/x86_64 SIMD kernels, plus integrated MTP K=1/K=2 draft |
| Hardware Backends | NVIDIA CUDA 13.0 (sm_75 to sm_90: T4, RTX 30/40, L4, A100, H100, H200), Apple Metal (M1 to M4), CPU (AVX-512 VNNI / AVX2 / NEON) |
| Developer Interfaces | C11 ABI v1.7 (213 symbols), `ctypes` Python SDK, CLI tools (`cuckoo_asr`, `cuckoo_llm`, `cuckoo_bench`), OpenAI HTTP server |
| Runtime Dependencies and Footprint | Zero PyTorch, cuDNN, cuBLAS hot-path calls, or runtime compiler dependencies; prebuilt archive size ~1.6 – 19 MB |

| Capability | Typical Local GGUF Runtime | Heavy Server Stack (PyTorch / CUDA) | **Cuckoo Runtime (SPH v0.2.3)** |
| :--- | :--- | :--- | :--- |
| Inference dependencies | C++ / GGML, backend-specific build | PyTorch, cuDNN, CUDA Toolkit | Prebuilt SDK, zero PyTorch/cuDNN |
| 262K KV cache compression | Usually FP16 or per-request Q8 | External plugins, heavy footprint | Built-in 4-bit spherical KV (3.09 GB) |
| Quantization calibration | Often requires imatrix corpora | External datasets or QAT | Zero external datasets, zero QAT |
| Serving & agent tool calls | Separate server wrappers | Separate Python serving stack | Built-in `serve_cuckoo.py` (`tool_calls`) |

## Supported Model Families

| Family | Model | Precision Scheme (`B-C-H`) | Size (GB) | Embedded Tokenizer | Backends | Public Weights |
| :--- | :--- | :--- | :---: | :---: | :--- | :--- |
| ASR (FastConformer) | Cohere Transcribe 2.0 (2.15B) | Cuckoo 4-8s-4 (4.6 bpw) | 1.15 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) |
| ASR (FastConformer) | Cohere Transcribe 2.0 Nano (456M) | Cuckoo 4-8-8 (5.1 bpw) | 0.29 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) |
| ASR (Encoder-Decoder) | Whisper Large v3 (1.55B) | Cuckoo 4-8-8 (5.0 bpw) | 0.90 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) |
| ASR (Conformer-RNNT) | GigaAM-v4 Zapformer-RNNT | Spherical profile (planned) | 0.25 | Yes | Metal, CUDA, CPU | Planned |
| LLM (Hybrid Reasoning) | Qwen3.5-4B | Cuckoo 4-8-4 (4.7 bpw) | 2.55 | External JSON | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) |
| LLM (Hybrid Reasoning) | Qwen3.5-9B SGNE-S4 | Cuckoo 4-8-6 (4.9 bpw) | 5.61 (v2.1) / 6.97 (v4) | External JSON | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) |

*All ASR `.sph` containers embed their tokenizer and model metadata in a single file. Qwen3.5 LLM containers pair with the standard Hugging Face `tokenizer.json`. Scheme tags follow the B-C-H (X.X bpw) convention: base blocks (B), critical projections (C), and embeddings/head (H) plus honest total bits per weight (exact values: 4.59 / 5.06 / 5.02 / 4.71 / 4.88 bpw).*

## Release Downloads (v0.2.3)

Prebuilt archives are published in [GitHub Release v0.2.3](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.2.3) (frozen snapshot `6ccfdc6`, C11 ABI v1.7, 213 exported symbols). No compiled binaries are committed to git history.

| Archive | Platform and Target | Exact Size | SHA-256 |
| :--- | :--- | ---: | :--- |
| [cuckoo-engine-bin-linux-x86_64-cuda.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.3/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz) | Linux x86_64, CUDA 13.0 static (sm_75, sm_80, sm_86, sm_89, sm_90: T4, A100, RTX 30/40, L4, H100, H200) | 33.09 MB (33,091,219 B) | `ff58e1546edfa3caf9c5599f3046673142eeca9ff9d5a326a7296403d05a10fb` |
| [cuckoo-engine-bin-macos-arm64-metal.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.3/cuckoo-engine-bin-macos-arm64-metal.tar.gz) | macOS arm64, Apple Silicon Metal (M1 to M4) and NEON CPU | 1.62 MB (1,615,090 B) | `5cfd204e72467f1a56599830b8bb758d53396dd0e04da5797a17b9f1b1df5400` |
| [cuckoo-engine-bin-linux-x86_64-cpu.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.3/cuckoo-engine-bin-linux-x86_64-cpu.tar.gz) | Linux x86_64 CPU (AVX-512 VNNI, AVX2, scalar fallback) | 1.56 MB (1,555,174 B) | `219daf3da5f44d9e38ea21aa5b32717ea51c15d3e05191677ba797feb3582c7d` |

Each release archive unpacks into a self-contained SDK prefix:

```text
cuckoo_sdk/
  bin/                  # cuckoo_asr, cuckoo_llm, cuckoo_bench
  lib/                  # libsph_shared.so (or .dylib) and pkgconfig/libsph.pc
  include/sph/          # 6 frozen C11 ABI headers
  python/               # cuckoo_engine.py + serve_cuckoo.py (OpenAI HTTP server)
  LICENSE
  SHA256SUMS.txt
```

## Quickstart

### 1. Download, Verify, and Unpack

```bash
# Example: macOS arm64 Apple Silicon Metal (replace filename for Linux CUDA or Linux CPU)
curl -fsSL -O https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.3/cuckoo-engine-bin-macos-arm64-metal.tar.gz
echo "5cfd204e72467f1a56599830b8bb758d53396dd0e04da5797a17b9f1b1df5400  cuckoo-engine-bin-macos-arm64-metal.tar.gz" | shasum -a 256 -c -

mkdir -p ./cuckoo_sdk
tar -xzf cuckoo-engine-bin-macos-arm64-metal.tar.gz --strip-components=1 -C ./cuckoo_sdk

# Verify frozen C11 ABI constants offline (zero GPU required)
python3 -B -O ./cuckoo_sdk/python/cuckoo_engine.py \
  --verify-abi-headers ./cuckoo_sdk/include/sph/sph_format.h
```

### 2. Batched Speech Recognition (CLI and Python)

```bash
# Download Cohere Transcribe 2.0 Nano (288 MB)
huggingface-cli download Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo \
  cohere_transcribe_2_nano_cuckoo.sph --local-dir ./weights

# Single-file CLI transcription
./cuckoo_sdk/bin/cuckoo_asr \
  --model ./weights/cohere_transcribe_2_nano_cuckoo.sph \
  --audio sample_16k.wav --backend auto

# Batched multi-clip Python inference with top-4 token logprobs
export CUCKOO_LIB_PATH="$PWD/cuckoo_sdk/lib/libsph_shared.so"
python3 examples/asr_batch_quickstart.py \
  --model ./weights/cohere_transcribe_2_nano_cuckoo.sph \
  --audio clip1.wav clip2.wav --backend auto --language en --topk 4
```

### 3. Hybrid Reasoning LLM and OpenAI HTTP Server

```bash
huggingface-cli download Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo \
  qwen35-9b-cuckoo-v4-sgne-s4.sph tokenizer.json --local-dir ./weights_9b

# Direct CLI inference
./cuckoo_sdk/bin/cuckoo_llm \
  --model ./weights_9b/qwen35-9b-cuckoo-v4-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --backend auto --kv-codec fp16 --mode thinking \
  --prompt "Compute 17 * 23 and explain briefly."

# OpenAI-compatible HTTP server at 262,144-token context with 4-bit spherical KV cache
python3 ./cuckoo_sdk/python/serve_cuckoo.py \
  --model ./weights_9b/qwen35-9b-cuckoo-v4-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --lib ./cuckoo_sdk/lib/libsph_shared.so \
  --kv-codec turbo --max-seq 262144 --port 8080

# Or via Harbor-compatible launcher script (downloads SDK + model, verifies SHA-256)
CUCKOO_MODEL=Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo \
CUCKOO_SERVE_ONLY=1 bash scripts/serve_cuckoo.sh
```

### 4. Link Directly from C11 or Docker

```bash
# Compile and run the minimal C11 smoke test against libsph_shared
SDK="$PWD/cuckoo_sdk"
cc -std=c11 -I"$SDK/include" examples/c11_abi_smoke.c \
  -L"$SDK/lib" -Wl,-rpath,"$SDK/lib" -lsph_shared -o c11_abi_smoke
./c11_abi_smoke

# Minimal CUDA 13.0 runtime container (builds in ~15 seconds, no nvcc or PyTorch)
docker build -f examples/Dockerfile.cuda130 -t cuckoo-runtime:v0.2.3 .
```

## Verified Benchmarks

### Batched ASR on NVIDIA Tesla T4 (5 Full Open ASR Leaderboard Splits)

| Dataset | Cohere 2.0 WER (%) | Cohere 2.0 Speed (x RT) | Cohere Nano WER (%) | Cohere Nano Speed (x RT) |
| :--- | :---: | :---: | :---: | :---: |
| Earnings22 Chunked | 4.26 | 91.6 | 5.08 | 175.4 |
| VoxPopuli | 1.34 | 93.8 | 1.60 | 176.2 |
| VoiceCodeBench | 6.71 | 93.7 | 7.38 | 177.5 |
| URGENT 2024 | 6.95 | 95.1 | 8.80 | 177.6 |
| Monsoon EN-IN | 2.73 | 98.1 | 2.86 | 179.1 |
| **Macro Avg (5 splits, 17.0 h)** | **4.40** | **95.0** | **5.14** | **177.6** |

*Measured on a single 16 GB NVIDIA Tesla T4 across all 4,371 clips (17.0 hours total audio) using packed GPU batching with 0 truncated outputs (Monsoon EN-IN triggers 4 repetition-guard detections without truncating outputs). The 5-split figures show unweighted macro averages (word-weighted WER is 4.36% for Cohere 2.0 and 4.96% for Nano). On Golden-28 parity checks, batched output matches single-clip mode on 28/28 clips with 0.06% CER vs. the 16-bit reference for Cohere 2.0. Full raw JSON: [`benchmarks/cohere_open_asr_t4_batched.json`](benchmarks/cohere_open_asr_t4_batched.json).*

### Speech Recognition Summary on NVIDIA Tesla T4

| Model | Size (GB) | Mode | Tesla T4 (x RT) | Measurement Scope |
| :--- | :---: | :--- | :---: | :--- |
| Cohere Transcribe 2.0 (2.15B) | 1.15 | Batched GPU | 95.0 | 5 full Open ASR splits (17.0 h) |
| Cohere Transcribe 2.0 Nano (456M) | 0.29 | Batched GPU | 177.6 | 5 full Open ASR splits (17.0 h) |
| Whisper Large v3 (1.55B) | 0.90 | Single-clip (full 30 s) | 4.61 | 25.05 s clip, EXACT_IDS vs. FP32 |
| Whisper Large v3 (1.55B) | 0.90 | Short clip with Pi_0 silence trim | 10.45 | 4.17 s clip (full 30 s without trim = 1.59x) |

*All T4 speech figures match the raw logs in [cohere_open_asr_t4_batched.json](benchmarks/cohere_open_asr_t4_batched.json) and [t4_5model_turbo_report.json](benchmarks/t4_5model_turbo_report.json). On the short 4.17 s Whisper clip, 10.45x reflects trimming 30-s silence padding (Pi_0 FULL, DIFF(18 vs 18)) relative to full-30s strict FP32 (1.32x), whereas full-30s compute gives 1.59x (4.17 s) and 4.61x (25.05 s) with exact token parity.*

### Hybrid Reasoning LLM Throughput (v0.2.3: Tesla T4, Apple M1 Max Metal, and ARM64 CPU 8T)

#### NVIDIA Tesla T4 (16 GB VRAM, CUDA 13.0, 320 GB/s DRAM)

| Model and Scheme (`B-C-H`) | Size (GB) | Mode | Prefill 512 (tok/s) | Prefill 4K WY (tok/s) | Decode (tok/s) | Eff. BW (GB/s) |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2.55 | Single-step (M=1) | 1,296.7 | 1,053.9 | **58.29** | 148.6 |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2.55 | MTP K=1 (tau=1.88) | 1,132.3 | 1,053.0 | **83.94** | 214.0 |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2.55 | MTP K=2 (tau=2.76) | 1,123.4 | 1,053.0 | **91.56** | 233.5 |
| Qwen3.5-4B · `llama.cpp Q4_K_M` | 2.73 | Single-step (no MTP) | 1,608.1 | 1,729.3 | 55.50 | 151.5 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5.61 | Single-step (M=1) | 699.9 | 717.2 | **33.31** | 186.9 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5.61 | MTP K=1 (tau=1.84) | 560.9 | 719.3 | **52.09** | 292.2 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5.61 | MTP K=2 (tau=2.54) | 547.5 | 719.3 | **53.38** | 299.5 |
| Qwen3.5-9B · `llama.cpp Q4_K_M` | 5.67 | Single-step (no MTP) | 1,055.1 | 1,021.2 | 28.62 | 162.3 |

*Measured on NVIDIA Tesla T4 (CUDA 13.0, commit `6ccfdc6`) over 475-token prompts (Prefill 512), 4,195-token prompts with compacted DeltaNet WY prefill (<= 32,768 B SMEM, 2.50x speedup), and 128-token greedy decode. Effective bandwidth (`Eff. BW`) reports container size times decode speed. Parity details: on Qwen3.5-4B, M=1 auto1sl, K=1, K=2, K=3, and 4,195-token WY are all 128/128 bit-exact to strict FP32 inside `.sph`; on Qwen3.5-9B, M=1 B1 (29.91 tok/s) is 128/128 bit-exact to strict FP32, K=1/K=2/K=3 are 128/128 bit-exact to M=1 auto1sl, and 4,195-token WY turbo is 128/128 bit-exact to WY FP32 (M=1 auto1sl diverges from strict FP32 at token position 32 due to FP16 accumulation order). Raw JSON: [`benchmarks/t4_v023_roofline_report.json`](benchmarks/t4_v023_roofline_report.json).*

#### Apple M1 Max (32 GB Unified Memory: Metal and ARM64 CPU 8T)

| Model and Scheme (`B-C-H`) | Size (GB) | Backend & Mode | Prefill 512 / 16K (tok/s) | Decode (tok/s) | Eff. BW (GB/s) |
| :--- | :---: | :--- | :---: | :---: | :---: |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2.55 | Metal prose (strict -> K=1) | 430.8 / 181.1 | 56.2 -> **59.4** | 151.5 |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2.55 | Metal code (strict -> K=2) | 430.8 / 181.1 | 55.1 -> **64.0** | 163.2 |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2.55 | ARM64 CPU 8T (K=0 -> K=2) | 150.8 / N/A | 24.08 -> **29.10** | 74.2 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5.61 | Metal prose (K=0 -> K=1) | N/A / 143.5 | 38.8 -> **41.1** | 230.6 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5.61 | Metal thinking / code (K=1) | N/A / 143.5 | **46.7** / **47.6** | 267.0 |

*Apple M1 Max Metal and ARM64 CPU 8T measurements carried into v0.2.3 (`6ccfdc6`, 33/33 ctest PASS): 4B Metal code (64.0 tok/s) matches `llama.cpp Q4_K_M` (65.4 +/- 5.2 tok/s); 4B 16K prefill speeds up 3.30x vs. strict (54.9 -> 181.1 tok/s) and 9B 16K prefill speeds up 3.01x vs. strict (47.6 -> 143.5 tok/s); 4B CPU 8T decode speeds up 2.78x vs. strict (10.48 -> 29.10 tok/s) and prefill speeds up 5.29x (28.5 -> 150.8 tok/s). Raw JSON: [`benchmarks/mac_v023_metal_cpu_report.json`](benchmarks/mac_v023_metal_cpu_report.json).*

### OpenAI HTTP Server, Tool Calling, and 262K Spherical KV Cache

| Model | Backend | Context Capacity | 4-Bit KV Cache (GB) | Min. VRAM (GB) | Agent Suite Result |
| :--- | :--- | :---: | :---: | :---: | :---: |
| Qwen3.5-4B (2.55 GB) | Apple Metal (4-bit KV) | 262,144 | 3.09 | 6.05 | 12/12 Pi scenarios pass |
| Qwen3.5-9B v2.1 (5.61 GB) | Apple Metal (4-bit KV) | 262,144 | 3.09 | 8.51 | 12/12 Pi scenarios pass |
| Qwen3.5-9B v4 (6.97 GB) | Tesla T4 CUDA (4-bit KV) | 262,144 | 3.09 | 9.54 – 9.60 | 12/12 Pi + 258,575-tok NIAH pass |

*Measured directly via /v1/memory and multi-turn tool calls (read, edit, bash, grep, parallel calls, error retry, tool choice, and client disconnect recovery) at the 262,144-token ceiling (8.59 GB 16-bit KV reference compressed to 3.09 GB, saving 5.50 GB). The 9.54 – 9.60 GB Tesla T4 range reflects per-workload scratch buffers (0.031 GB in the 260K NIAH run vs. 0.116 GB in the 12-scenario Pi suite). Raw reports live under [live_4b_metal_pi12_report.json](benchmarks/live_4b_metal_pi12_report.json), [live_9b_metal_pi12_report.json](benchmarks/live_9b_metal_pi12_report.json), [live_9b_cuda_t4_pi12_report.json](benchmarks/live_9b_cuda_t4_pi12_report.json), and [live_9b_cuda_t4_260k_report.json](benchmarks/live_9b_cuda_t4_260k_report.json).*

## Verification and Sanitizer Certification

- **NVIDIA CUDA 13.0 and Apple Metal verification (v0.2.3):** ctest passes 33 of 33 targets on NVIDIA Tesla T4 and 33 of 33 targets on Apple M1 Max with 0 compiler warnings, 0 B ptxas register spills, 8 of 8 D-30 roofline gates, 27 of 27 `cuckoo_bench` tests (0 hot-path allocations), and 4 of 4 clean NVIDIA `compute-sanitizer` checkers: 0 errors in memcheck, synccheck, and initcheck, plus 13 of 13 clean groups (0 errors, 0 warnings) in racecheck ([`benchmarks/cuda130_certification_v023.json`](benchmarks/cuda130_certification_v023.json)).
- **Offline SDK repository check:** run `python3 -O verification/verify_repo_integrity.py` to validate every SHA-256 entry in `SHA256SUMS.txt`, verify C11 header constants against `python/cuckoo_engine.py`, confirm zero leaked binaries or private source files, and check the license terms.

## Roadmap

- **v0.1.0 and v0.1.1 (Public Beta):** Linux CUDA 12.6, macOS Apple Metal, and Linux CPU binary archives; Cohere Transcribe 2.0 (2.15B and Nano), Whisper Large v3, GigaAM-v4, and Qwen3.5; frozen C11 ABI v1.5, Zenodo DOI integration, and batched ASR.
- **v0.2.0:** in-process continuous batching for LLMs (C11 ABI v1.6, 210 symbols), zero-framework OpenAI-compatible HTTP server (`serve_cuckoo.py` and `scripts/serve_cuckoo.sh`) with tool calling up to 262,144 tokens and 4-bit spherical KV compression, and Cohere 10-ms alignment ABI.
- **v0.2.3 (Current):** CUDA Roofline Recovery (cuBLAS strip, 0 B spills, DeltaNet WY <= 32,768 B SMEM), single-step T4 decode outpacing `llama.cpp Q4_K_M` on both Qwen3.5-4B (58.29 tok/s; 91.56 tok/s K=2) and Qwen3.5-9B (33.31 tok/s; 53.38 tok/s K=2), Apple Metal / ARM64 CPU 8T acceleration, additive C11 ABI v1.7 (213 symbols) with Loop Guard v2.5 escalation hooks, SentencePiece byte-fallback fix, and 4/4 clean `compute-sanitizer` certification.
- **v0.3.0:** native speaker diarization (Sortformer v2.1), Windows x86_64 (CUDA and CPU), Linux arm64, and mobile packages (iOS and Android).
- **v1.0.0 (GA):** long-term stable C11 ABI commitment, automated multi-platform CI certification, and public conformance test suite.

## Limitations

- **Closed-binary distribution:** this repository publishes the public C11 headers, Python wrapper, HTTP server, launcher scripts, runnable examples, and benchmark JSON reports, while the core C++/CUDA/Metal implementation stays proprietary.
- **GPU architecture floor:** Linux CUDA 13.0 binaries target NVIDIA compute capabilities 7.5 through 9.0 (Turing to Hopper) with a compatible NVIDIA driver (verified on driver 580.82.07); Pascal and older GPUs are not supported.
- **Platform coverage:** Windows, Linux arm64, and mobile packages are planned for v0.3.0.
- **Single-model server process:** `serve_cuckoo.py` serves one loaded `.sph` container per HTTP process and uses continuous batching v1.6 or prefix-cached sequential execution depending on backend and KV capacity.
- **Long-form audio chunking:** Cohere Transcribe encoders accept windows up to 35 s; longer audio files must be split at silence or VAD boundaries before calling batched transcription.
- **Non-commercial license:** use is restricted to personal, academic, educational, and non-commercial research under [`LICENSE`](LICENSE).

## Repository Contents

- `article/`: whitepaper on spherical compression principles, accuracy retention, and throughput ([ARTICLE_EN.md](article/ARTICLE_EN.md), [ARTICLE_RU.md](article/ARTICLE_RU.md)).
- `include/sph/`: frozen C11 ABI headers (`sph_format.h`, `sph_reader.h`, `sph_simd.h`, `sph_gpu.h`, `sph_runtime.h`, `sph_moe_kv.h`).
- `python/`: zero-PyTorch `ctypes` SDK (`cuckoo_engine.py`) and zero-framework OpenAI-compatible HTTP server (`serve_cuckoo.py`).
- `scripts/`: Harbor-compatible launcher script (`serve_cuckoo.sh`) with SHA-256 verification and memory passport export.
- `examples/`: runnable batched ASR script, LLM CLI launcher, C11 link smoke test, and minimal CUDA 13.0 `Dockerfile.cuda130`.
- `benchmarks/`: raw verified JSON benchmark and sanitizer certification reports.
- `verification/`: offline repository, header, and SHA-256 integrity verifier (`verify_repo_integrity.py`).
- `THIRD_PARTY_LICENSES/` and `NOTICE`: verbatim upstream license attribution texts.

## Citation

```bibtex
@software{zhuk2026cuckooruntime,
  author       = {Zhuk, Igor M.},
  title        = {Cuckoo Runtime: Native C11/CUDA/Metal/CPU Inference Runtime for Spherical-Compressed ASR and Reasoning Models},
  version      = {0.2.3},
  year         = {2026},
  publisher    = {Zenodo},
  url          = {https://doi.org/10.5281/zenodo.25509811}
}
```

## Supporting the Research

This is an independent open research project. Support goes toward compute and ongoing work on spherical compression, native inference runtimes, and open benchmarks.

| Currency | Network | Address |
| :--- | :--- | :--- |
| Bitcoin | BTC | `bc1qlaxsrum7fxpml57nsrtkjfkkxl5v3xtj4d0uxe` |
| USDT | TRC20 | `TM8U2EqVaT3tjvG6NyuKTqY4F5qc2A69Sy` |
| Ethereum | ETH | `0x4fFc68f0d55d19Fa5EBd5f6570a41E100aFe4a98` |

## License and Patent Notice

Cuckoo Runtime binaries, C11 ABI headers, Python wrapper, `.sph` container format, and spherical codecs are released under the **Cuckoo Non-Commercial Research License v1.0** ([`LICENSE`](LICENSE)) for personal, academic, educational, and non-commercial research evaluation only. **No patent license is granted for commercial use.** Covered by pending Russian Patent Applications No. 2026137954, No. 2026137952, No. 2026138012, No. 2026138010, No. 2026138007, and No. 2026138397 (FIPS). Upstream open-weights models originally distributed under Apache-2.0 are attributed in [`NOTICE`](NOTICE) and [`THIRD_PARTY_LICENSES/APACHE-2.0-UPSTREAM.txt`](THIRD_PARTY_LICENSES/APACHE-2.0-UPSTREAM.txt).
