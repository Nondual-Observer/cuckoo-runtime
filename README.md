# Cuckoo Runtime

[![Release](https://img.shields.io/badge/Release-v0.1.1%20Public%20Beta-blue.svg)](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.1.1) [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25509811.svg)](https://doi.org/10.5281/zenodo.25509811) [![C11 ABI](https://img.shields.io/badge/C11%20ABI-v1.5%20(200%20symbols)-brightgreen.svg)](include/sph/sph_runtime.h) [![Platforms](https://img.shields.io/badge/Platforms-CUDA%2012.6%20%7C%20Apple%20Metal%20%7C%20Linux%20CPU-informational.svg)](#release-downloads-v011-public-beta) [![License](https://img.shields.io/badge/License-Non--Commercial%20Research%20v1.0-orange.svg)](LICENSE)

**[Russian README](README_RU.md)** · **[Changelog](CHANGELOG.md)** · **[C11 Headers](include/sph/sph_runtime.h)** · **[Python SDK](python/cuckoo_engine.py)** · **[Examples](examples/)** · **[Benchmarks](benchmarks/)** · **[License](LICENSE)**

> **Author:** Igor M. Zhuk ([ORCID 0009-0003-1670-8388](https://orcid.org/0009-0003-1670-8388))  
> **Software Archive (Zenodo):** [Concept DOI: 10.5281/zenodo.25509811](https://doi.org/10.5281/zenodo.25509811) · [v0.1.1 DOI: 10.5281/zenodo.25532210](https://doi.org/10.5281/zenodo.25532210)  
> **Companion Weights (Hugging Face):** [Cohere Transcribe 2.0 (2.15B)](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) · [Cohere Transcribe 2.0 Nano (456M)](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) · [Whisper Large v3](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) · [Qwen3.5-9B](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) · [Qwen3.8-27B](https://huggingface.co/Nondual-Observer/Qwen3.8-27B-DOT-Cuckoo-v2)  
> **Research Preprints (Zenodo):** [Weight & KV Compression: 10.5281/zenodo.24959653](https://doi.org/10.5281/zenodo.24959653) · [CAT(0) Index & Prefill: 10.5281/zenodo.24959721](https://doi.org/10.5281/zenodo.24959721)  
> **Theory (DOT):** [Part I: 2612.00140v1](https://hexagonmath.org/2612.00140v1) · [Part II: 2612.00141v1](https://hexagonmath.org/2612.00141v1) · [DOI: 10.5281/zenodo.23481643](https://doi.org/10.5281/zenodo.23481643)  
> **License:** Cuckoo Non-Commercial Research License v1.0 ([`LICENSE`](LICENSE)). **No patent license is granted for commercial use.**  
> **Patent Pending (FIPS, RU):** No. 2026137954, No. 2026137952, No. 2026138012, No. 2026138010, No. 2026138007, No. 2026138397.

**Cuckoo Runtime** is a standalone native inference engine and closed-binary SDK for `.sph` spherical-compressed speech recognition (ASR) and hybrid reasoning language models (LLM). It ships the prebuilt native library (`libsph_shared`), CLI tools (cuckoo_asr, cuckoo_llm, cuckoo_bench), frozen C11 ABI headers, and a lightweight Python wrapper requiring only NumPy.

## Key Capabilities

- **Standalone deployment without heavy ML frameworks:** no PyTorch, no cuDNN, and no compiler toolchain at runtime. Linux GPU archives statically link the CUDA 12.6 runtime and depend only on the NVIDIA driver and standard system libraries (`libc`, `libm`, `libstdc++`).
- **On-the-fly spherical execution:** 4-bit spherical weights stay packed in GPU VRAM or unified memory and decode directly inside compute registers without materializing 16-bit weight matrices.
- **Batched GPU speech recognition:** packed variable-length multi-clip encoder and decoder batching (`sph_runtime_asr_transcribe_batch_v14`) with optional per-token top-k logprobs (up to 8 candidates) and frame timestamps.
- **Hybrid reasoning LLMs:** native support for hybrid linear-attention and full-attention architectures (Qwen3.5) with FP16 or spherical 4-bit KV cache, built-in speculative drafting (MTP), and adaptive loop control.
- **Stable C11 ABI and sanitizer certification:** 200 exported C11 symbols checked offline against headers; CUDA 12.6 builds pass NVIDIA `compute-sanitizer` (`memcheck`, `synccheck`, `racecheck`) with 0 errors and 0 hazards.

## Supported Model Families

| Family | Model | Container Size (GB) | Embedded Tokenizer | Backends | Public Weights |
| :--- | :--- | :---: | :---: | :--- | :--- |
| ASR (FastConformer) | Cohere Transcribe 2.0 (2.15B) | 1.15 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) |
| ASR (FastConformer) | Cohere Transcribe 2.0 Nano (456M) | 0.29 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) |
| ASR (Encoder-Decoder) | Whisper Large v3 (1.55B) | 0.90 | Yes | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) |
| ASR (Conformer-RNNT) | GigaAM-v4 Zapformer-RNNT | 0.25 | Yes | Metal, CUDA, CPU | Planned in v0.2.0 |
| LLM (Hybrid Reasoning) | Qwen3.5-4B | 2.55 | External JSON | CUDA, Metal, CPU | Planned in v0.1.x |
| LLM (Hybrid Reasoning) | Qwen3.5-9B SGNE-S4 | 5.05 (v2) / 6.97 (v4) | External JSON | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) |

*All ASR `.sph` containers embed their tokenizer and model metadata in a single file. Qwen3.5 LLM `.sph` containers pair with the standard Hugging Face `tokenizer.json`.*

## Release Downloads (v0.1.1 Public Beta)

Prebuilt archives are attached to [GitHub Release v0.1.1](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.1.1) (archived on Zenodo as [10.5281/zenodo.25532210](https://doi.org/10.5281/zenodo.25532210), built from certified engine snapshot `b117772`, frozen C11 ABI v1.5). No compiled binaries are committed to git history.

| Archive | Platform and Target | Exact Size | SHA-256 |
| :--- | :--- | ---: | :--- |
| [cuckoo-engine-bin-linux-x86_64-cuda.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.1.1/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz) | Linux x86_64, CUDA 12.6 (sm_75, sm_80, sm_86, sm_89, sm_90: T4, A100, RTX 30/40, L4, H100, H200) | 18.39 MB (18,394,509 B) | `60e749d98e40d4e92323285586f89a0823211655cdfc4cdbb1ab53be9bbc0fc1` |
| [cuckoo-engine-bin-macos-arm64-metal.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.1.1/cuckoo-engine-bin-macos-arm64-metal.tar.gz) | macOS arm64, Apple Silicon Metal (M1 to M4) and NEON CPU | 1.37 MB (1,372,369 B) | `78a7e72b8d37ddac41078cfe3a314a00eec023cc141a7704e8ea644afe332558` |
| [cuckoo-engine-bin-linux-x86_64-cpu.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.1.1/cuckoo-engine-bin-linux-x86_64-cpu.tar.gz) | Linux x86_64 CPU (AVX-512 VNNI, AVX2, scalar fallback) | 1.35 MB (1,350,162 B) | `2000924d120a38738a20602e871e93fa3cb6c035db985e88f5169578b28c722f` |

Each release archive unpacks into a self-contained SDK prefix:

```text
cuckoo_sdk/
  bin/                  # cuckoo_asr, cuckoo_llm, cuckoo_bench
  lib/                  # libsph_shared.so (or .dylib) and pkgconfig/libsph.pc
  include/sph/          # 6 frozen C11 ABI headers
  python/               # cuckoo_engine.py (ctypes + NumPy wrapper)
  LICENSE
  SHA256SUMS.txt
```

## Quickstart

### 1. Download, Verify, and Unpack

```bash
# Example: Linux x86_64 CUDA 12.6 (replace filename for macOS Metal or Linux CPU)
curl -fsSL -O https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.1.1/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz
echo "60e749d98e40d4e92323285586f89a0823211655cdfc4cdbb1ab53be9bbc0fc1  cuckoo-engine-bin-linux-x86_64-cuda.tar.gz" | sha256sum -c -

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

### 3. Hybrid Reasoning LLM (CLI)

```bash
huggingface-cli download Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo \
  qwen35-9b-cuckoo-v4-sgne-s4.sph tokenizer.json --local-dir ./weights_9b

./cuckoo_sdk/bin/cuckoo_llm \
  --model ./weights_9b/qwen35-9b-cuckoo-v4-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --backend auto --kv-codec fp16 --mode thinking \
  --prompt "Compute 17 * 23 and explain briefly."
```

### 4. Link Directly from C11 or Docker

```bash
# Compile and run the minimal C11 smoke test against libsph_shared
SDK="$PWD/cuckoo_sdk"
cc -std=c11 -I"$SDK/include" examples/c11_abi_smoke.c \
  -L"$SDK/lib" -Wl,-rpath,"$SDK/lib" -lsph_shared -o c11_abi_smoke
./c11_abi_smoke

# Minimal CUDA 12.6 runtime container (builds in ~15 seconds, no nvcc or PyTorch)
docker build -f examples/Dockerfile.cuda126 -t cuckoo-runtime:v0.1.0 .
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
| **Aggregate (17.0 h)** | **4.40** | **95.0** | **5.14** | **177.6** |

*Measured on a single 16 GB NVIDIA Tesla T4 across all 4,371 clips (17.0 hours total audio) using packed GPU batching with 0 truncated outputs. On Golden-28 parity checks, batched output matches single-clip mode on 28/28 clips with 0.06% CER vs. the 16-bit reference for Cohere 2.0. Full raw JSON: [`benchmarks/cohere_open_asr_t4_batched.json`](benchmarks/cohere_open_asr_t4_batched.json).*

### Speech Recognition Summary (Tesla T4 and Apple M1 Max)

| Model | Size (GB) | Mode | Tesla T4 (x RT) | Apple M1 Max (x RT) |
| :--- | :---: | :--- | :---: | :---: |
| Cohere Transcribe 2.0 (2.15B) | 1.15 | Batched GPU | 95.0 | 46.7 |
| Cohere Transcribe 2.0 Nano (456M) | 0.29 | Batched GPU | 177.6 | 143.5 |
| Whisper Large v3 (1.55B) | 0.90 | Single-clip | 10.5 | 8.0 |
| GigaAM-v4 Zapformer-RNNT | 0.25 | Batched Metal | N/A | 151.1 |

*T4 Cohere figures are 5-split batched aggregates; Whisper T4 is a 4.17 s clip (7.9x faster than strict FP32; [`benchmarks/t4_5model_turbo_report.json`](benchmarks/t4_5model_turbo_report.json)). Apple M1 Max figures are measured on a 32 GB MacBook Pro using the prebuilt Metal archive (`cuckoo-engine-bin-macos-arm64-metal.tar.gz`).*

### Hybrid Reasoning LLM Throughput (Tesla T4 and Apple M1 Max)

| Model | Size (GB) | Mode | T4 Prefill (tok/s) | T4 Decode (tok/s) | M1 Max Prefill (tok/s) | M1 Max Decode (tok/s) |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| Qwen3.5-4B | 2.55 | Single-step | 913.5 | 41.3 | 339.4 | 53.0 |
| Qwen3.5-4B | 2.55 | With MTP K=1 | 840.0 | 49.5 | 318.1 | 62.4 |
| Qwen3.5-9B SGNE-S4 | 5.05 | Single-step | 648.9 | 25.8 | 198.0 | 34.3 |
| Qwen3.5-9B SGNE-S4 | 5.05 | With MTP K=1 | 600.9 | 28.1 | 185.5 | 38.3 |

*512-token prompt prefill and 128-token greedy decode with 128/128 exact token parity against strict FP32. Runtime GPU memory is 2.7 – 2.8 GB for Qwen3.5-4B and 5.2 – 5.3 GB for Qwen3.5-9B. Raw JSON: [`benchmarks/t4_5model_turbo_report.json`](benchmarks/t4_5model_turbo_report.json) and [`benchmarks/mac_metal_llm_report.json`](benchmarks/mac_metal_llm_report.json).*

## Verification and Sanitizer Certification

- **NVIDIA CUDA 12.6 sanitizers (`b117772`):** `compute-sanitizer` passed on Tesla T4 with 0 errors in memcheck, 0 errors in synccheck, and 0 hazards (0 errors, 0 warnings) in racecheck ([`benchmarks/cuda126_certification_b117772.json`](benchmarks/cuda126_certification_b117772.json)).
- **Offline SDK repository check:** run `python3 -O verification/verify_repo_integrity.py` to validate every SHA-256 entry in `SHA256SUMS.txt`, verify C11 header constants against `python/cuckoo_engine.py`, confirm zero leaked binaries or private source files, and check the license terms.

## Roadmap

- **`v0.1.0` (Current, Public Beta):** Linux CUDA 12.6, macOS Apple Metal, and Linux CPU binary archives; Cohere Transcribe 2.0 (2.15B and Nano), Whisper Large v3, GigaAM-v4, and Qwen3.5 (4B and 9B); frozen C11 ABI `v1.5` and batched ASR with top-k logprobs.
- **`v0.2.0`:** native speaker diarization (Sortformer v2.1), Windows x86_64 (CUDA and CPU) and Linux arm64 builds, expanded public `.sph` model zoo.
- **`v0.3.0`:** in-process continuous batching for LLMs, OpenAI-compatible HTTP server binary, and mobile runtime packages (iOS and Android).
- **`v1.0.0` (GA):** long-term stable C11 ABI commitment, automated multi-platform CI certification, and public conformance test suite.

## Limitations

- **Closed-binary distribution:** this repository publishes the public C11 headers, Python wrapper, runnable examples, and benchmark JSON reports, while the core C++/CUDA/Metal implementation stays proprietary.
- **GPU architecture floor:** Linux CUDA binaries target NVIDIA compute capabilities 7.5 through 9.0 (Turing to Hopper) and require a driver compatible with CUDA 12.6; Pascal and older GPUs are not supported.
- **Platform coverage in Public Beta:** Windows, Linux arm64, and mobile builds are not included in `v0.1.0` and are planned for `v0.2.0` to `v0.3.0`.
- **LLM batching:** packed multi-item GPU batching in `v0.1.0` covers ASR models; multi-request continuous batching for LLMs is planned for `v0.3.0`.
- **Long-form audio chunking:** Cohere Transcribe encoders accept windows up to 35 s; longer audio files must be split at silence or VAD boundaries before calling batched transcription.
- **Non-commercial license:** use is restricted to personal, academic, educational, and non-commercial research under [`LICENSE`](LICENSE).

## Repository Contents

- `include/sph/`: frozen C11 ABI headers (`sph_format.h`, `sph_reader.h`, `sph_simd.h`, `sph_gpu.h`, `sph_runtime.h`, `sph_moe_kv.h`).
- `python/`: zero-PyTorch `ctypes` SDK (`cuckoo_engine.py`) with built-in ABI header verification.
- `examples/`: runnable batched ASR script, LLM CLI launcher, C11 link smoke test, and minimal CUDA 12.6 `Dockerfile.cuda126`.
- `benchmarks/`: raw verified JSON benchmark and sanitizer certification reports.
- `verification/`: offline repository, header, and SHA-256 integrity verifier (`verify_repo_integrity.py`).
- `THIRD_PARTY_LICENSES/` and `NOTICE`: verbatim upstream license attribution texts.

## Citation

```bibtex
@software{zhuk2026cuckooruntime,
  author       = {Zhuk, Igor M.},
  title        = {Cuckoo Runtime: Native C11/CUDA/Metal/CPU Inference Runtime for Spherical-Compressed ASR and Reasoning Models},
  version      = {0.1.1},
  year         = {2026},
  publisher    = {Zenodo},
  doi          = {10.5281/zenodo.25532210},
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
