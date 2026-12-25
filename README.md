# Cuckoo Runtime

[![Release](https://img.shields.io/badge/Release-v0.2.0-blue.svg)](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.2.0) [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25509811.svg)](https://doi.org/10.5281/zenodo.25509811) [![C11 ABI](https://img.shields.io/badge/C11%20ABI-v1.6%20(210%20symbols)-brightgreen.svg)](include/sph/sph_runtime.h) [![Platforms](https://img.shields.io/badge/Platforms-CUDA%2013.0%20%7C%20Apple%20Metal%20%7C%20Linux%20CPU-informational.svg)](#release-downloads-v020) [![License](https://img.shields.io/badge/License-Non--Commercial%20Research%20v1.0-orange.svg)](LICENSE)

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
- **Continuous batching for LLMs and packed ASR:** C11 ABI v1.6 adds a multi-slot continuous-batching GPU pool for LLMs, packed variable-length multi-clip speech recognition, and 10-ms Cohere forced alignment (exported function names are listed in `include/sph/sph_runtime.h`).
- **Stable C11 ABI and sanitizer certification:** 210 exported C11 symbols checked offline against headers across all platforms; CUDA 13.0 builds pass ctest (4 of 4 targets) and NVIDIA compute-sanitizer with 0 errors in memcheck and synccheck, plus 6 of 6 test groups passed and 0 kernel race warnings in racecheck alongside 1 internal sanitizer launch-tracking error ([`benchmarks/cuda130_certification_v020.json`](benchmarks/cuda130_certification_v020.json)).

## Runtime Specifications and Stack Comparison

| Property | Cuckoo Runtime v0.2.0 Specification |
| :--- | :--- |
| Model Container | Single-file `.sph` (v3/v4) with embedded header, tokenizer/metadata (ASR), and SHA-256 TOC; data-free quantization |
| Weight and Gate Precision | 4-bit spherical weight blocks paired with 8-bit critical projections and 32-bit recurrent gates (GatedDeltaNet) |
| Long-Context KV Cache | Built-in 4-bit spherical KV up to 262,144 tokens (8.59 -> 3.09 GB on 4B/9B, saving 5.50 GB VRAM) or dense FP16 |
| Compute and Speculation | Default `compute="turbo"` kernels (exact greedy parity verified against strict FP32) plus integrated MTP draft |
| Hardware Backends | NVIDIA CUDA 13.0 (sm_75 to sm_90: T4, RTX 30/40, L4, A100, H100, H200), Apple Metal (M1 to M4), CPU (AVX-512 VNNI / AVX2 / NEON) |
| Developer Interfaces | C11 ABI v1.6 (210 symbols), `ctypes` Python SDK, CLI tools (`cuckoo_asr`, `cuckoo_llm`, `cuckoo_bench`), OpenAI HTTP server |
| Runtime Dependencies and Footprint | Zero PyTorch, cuDNN, or runtime compiler dependencies; prebuilt archive size 1.42 – 18.47 MB |

| Capability | Typical Local GGUF Runtime | Heavy Server Stack (PyTorch / CUDA) | **Cuckoo Runtime (SPH v0.2.0)** |
| :--- | :--- | :--- | :--- |
| Inference dependencies | C++ / GGML, backend-specific build | PyTorch, cuDNN, CUDA Toolkit | Prebuilt SDK, zero PyTorch/cuDNN |
| 262K KV cache compression | Usually FP16 or per-request Q8 | External plugins, heavy footprint | Built-in 4-bit spherical KV (3.09 GB) |
| Quantization calibration | Often requires imatrix corpora | External datasets or QAT | Zero external datasets, zero QAT |
| Serving & agent tool calls | Separate server wrappers | Separate Python serving stack | Built-in `serve_cuckoo.py` (`tool_calls`) |

## Supported Model Families

| Family | Model | Container Size (GB) | Embedded Tokenizer | Backends | Public Weights |
| :--- | :--- | :---: | :---: | :--- | :--- |
| ASR (FastConformer) | Cohere Transcribe 2.0 (2.15B) | 1.15 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) |
| ASR (FastConformer) | Cohere Transcribe 2.0 Nano (456M) | 0.29 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) |
| ASR (Encoder-Decoder) | Whisper Large v3 (1.55B) | 0.90 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) |
| ASR (Conformer-RNNT) | GigaAM-v4 Zapformer-RNNT | 0.25 | Yes | Metal, CUDA, CPU | Planned |
| LLM (Hybrid Reasoning) | Qwen3.5-4B | 2.55 | External JSON | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) |
| LLM (Hybrid Reasoning) | Qwen3.5-9B SGNE-S4 | 5.61 (v2.1) / 6.97 (v4) | External JSON | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) |

*All ASR `.sph` containers embed their tokenizer and model metadata in a single file. Qwen3.5 LLM `.sph` containers pair with the standard Hugging Face `tokenizer.json`.*

## Release Downloads (v0.2.0)

Prebuilt archives are prepared for [GitHub Release v0.2.0](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.2.0) (frozen C11 ABI v1.6, 210 exported symbols). No compiled binaries are committed to git history.

| Archive | Platform and Target | Exact Size | SHA-256 |
| :--- | :--- | ---: | :--- |
| [cuckoo-engine-bin-linux-x86_64-cuda.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.0/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz) | Linux x86_64, CUDA 13.0 static (sm_75, sm_80, sm_86, sm_89, sm_90: T4, A100, RTX 30/40, L4, H100, H200) | 18.47 MB (18,471,570 B) | `eccbecb4ff6ff6548b0d71b520a37685b1f129a9adb75b4091cd9a2125bb72f1` |
| [cuckoo-engine-bin-macos-arm64-metal.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.0/cuckoo-engine-bin-macos-arm64-metal.tar.gz) | macOS arm64, Apple Silicon Metal (M1 to M4) and NEON CPU | 1.44 MB (1,435,129 B) | `1c1c7377cf56f50592127aeb9a134c388b0772a2a8d71a531320404109aa7a72` |
| [cuckoo-engine-bin-linux-x86_64-cpu.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.0/cuckoo-engine-bin-linux-x86_64-cpu.tar.gz) | Linux x86_64 CPU (AVX-512 VNNI, AVX2, scalar fallback) | 1.42 MB (1,424,351 B) | `dc050ce16d0e6fd337d892189531891cdc4d9ccea11b1007874d6d9e2e8f2ad1` |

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
# Example: Linux x86_64 CUDA (replace filename for macOS Metal or Linux CPU)
curl -fsSL -O https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.0/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz
echo "eccbecb4ff6ff6548b0d71b520a37685b1f129a9adb75b4091cd9a2125bb72f1  cuckoo-engine-bin-linux-x86_64-cuda.tar.gz" | sha256sum -c -

mkdir -p ./cuckoo_sdk
tar -xzf cuckoo-engine-bin-linux-x86_64-cuda.tar.gz --strip-components=1 -C ./cuckoo_sdk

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
docker build -f examples/Dockerfile.cuda130 -t cuckoo-runtime:v0.2.0 .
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

### Hybrid Reasoning LLM Throughput (Tesla T4 and Apple M1 Max)

| Model | Size (GB) | Mode | T4 Prefill (tok/s) | T4 Decode (tok/s) | M1 Max Prefill (tok/s) | M1 Max Decode (tok/s) |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| Qwen3.5-4B | 2.55 | Single-step | 913.5 | 41.3 | 339.4 | 53.0 |
| Qwen3.5-4B | 2.55 | With MTP K=1 | 840.0 | 49.5 | 318.1 | 62.4 |
| Qwen3.5-9B SGNE-S4 | 5.61 | Single-step | 648.9 | 25.8 | 198.0 | 34.3 |
| Qwen3.5-9B SGNE-S4 | 5.61 | With MTP K=1 | 600.9 | 28.1 | 185.5 | 38.3 |

*512-token prompt prefill and 128-token greedy decode with 128/128 exact token parity against strict FP32 inside .sph on T4 and base Metal execution on M1 Max. Runtime GPU memory is 2.7 – 2.8 GB for Qwen3.5-4B and 5.2 – 5.3 GB for Qwen3.5-9B. Raw JSON: [`benchmarks/t4_5model_turbo_report.json`](benchmarks/t4_5model_turbo_report.json) and [`benchmarks/mac_metal_llm_report.json`](benchmarks/mac_metal_llm_report.json).*

### OpenAI HTTP Server, Tool Calling, and 262K Spherical KV Cache

| Model | Backend | Context Capacity | 4-Bit KV Cache (GB) | Min. VRAM (GB) | Agent Suite Result |
| :--- | :--- | :---: | :---: | :---: | :---: |
| Qwen3.5-4B (2.55 GB) | Apple Metal (4-bit KV) | 262,144 | 3.09 | 6.05 | 12/12 Pi scenarios pass |
| Qwen3.5-9B v2.1 (5.61 GB) | Apple Metal (4-bit KV) | 262,144 | 3.09 | 8.51 | 12/12 Pi scenarios pass |
| Qwen3.5-9B v4 (6.97 GB) | Tesla T4 CUDA (4-bit KV) | 262,144 | 3.09 | 9.54 – 9.60 | 12/12 Pi + 258,575-tok NIAH pass |

*Measured directly via /v1/memory and multi-turn tool calls (read, edit, bash, grep, parallel calls, error retry, tool choice, and client disconnect recovery) at the 262,144-token ceiling (8.59 GB 16-bit KV reference compressed to 3.09 GB, saving 5.50 GB). The 9.54 – 9.60 GB Tesla T4 range reflects per-workload scratch buffers (0.031 GB in the 260K NIAH run vs. 0.116 GB in the 12-scenario Pi suite). Raw reports live under [live_4b_metal_pi12_report.json](benchmarks/live_4b_metal_pi12_report.json), [live_9b_metal_pi12_report.json](benchmarks/live_9b_metal_pi12_report.json), [live_9b_cuda_t4_pi12_report.json](benchmarks/live_9b_cuda_t4_pi12_report.json), and [live_9b_cuda_t4_260k_report.json](benchmarks/live_9b_cuda_t4_260k_report.json).*

## Verification and Sanitizer Certification

- **NVIDIA CUDA 13.0 verification:** ctest (4 of 4 targets) and `compute-sanitizer` on Tesla T4 finished with 0 errors in memcheck, 0 errors in synccheck, and 6 of 6 gate groups passed with 0 kernel race warnings in racecheck alongside 1 internal sanitizer launch-tracking error ([`benchmarks/cuda130_certification_v020.json`](benchmarks/cuda130_certification_v020.json)).
- **Offline SDK repository check:** run `python3 -O verification/verify_repo_integrity.py` to validate every SHA-256 entry in `SHA256SUMS.txt`, verify C11 header constants against `python/cuckoo_engine.py`, confirm zero leaked binaries or private source files, and check the license terms.

## Roadmap

- **v0.1.0 and v0.1.1 (Public Beta):** Linux CUDA 12.6, macOS Apple Metal, and Linux CPU binary archives; Cohere Transcribe 2.0 (2.15B and Nano), Whisper Large v3, GigaAM-v4, and Qwen3.5; frozen C11 ABI v1.5, Zenodo DOI integration, and batched ASR.
- **v0.2.0 (Current):** in-process continuous batching for LLMs (C11 ABI v1.6, 210 symbols), zero-framework OpenAI-compatible HTTP server (`serve_cuckoo.py` and `scripts/serve_cuckoo.sh`) with tool calling up to 262,144 tokens and 4-bit spherical KV compression, Cohere 10-ms alignment ABI, and updated Qwen3.5-4B / 9B support.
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
  version      = {0.2.0},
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
