# Cuckoo Engine v3.0.0 (`libsph`)

[![Release](https://img.shields.io/badge/Release-v3.0.0-blue.svg)](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v3.0.0) [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25509811.svg)](https://doi.org/10.5281/zenodo.25509811) [![C11 ABI](https://img.shields.io/badge/C11%20ABI-213%20symbols-brightgreen.svg)](include/sph/sph_runtime.h) [![Platforms](https://img.shields.io/badge/Platforms-CUDA%2012.4%20%7C%20Metal%20%7C%20Linux%20CPU%20%7C%20Windows%20x64-informational.svg)](#release-downloads-v300) [![License](https://img.shields.io/badge/License-Non--Commercial%20Research%20v1.0-orange.svg)](LICENSE)

**[Russian README](README_RU.md)** · **[Qwen4-35B-A3B Report (EN)](article/QWEN4_35B_A3B_EN.md)** · **[Отчёт Qwen4 (RU)](article/QWEN4_35B_A3B_RU.md)** · **[SPH Format](docs/SPH_UNIFIED_FORMAT.md)** · **[MoE Memory Guide](docs/MEMORY_TIERS_AND_MOE.md)** · **[Architecture](docs/ENGINE_V3_ARCHITECTURE.md)** · **[Migration v1/v2 → v3](docs/MIGRATION_V1_V2_TO_V3.md)** · **[Changelog](CHANGELOG.md)**

> **Author:** Igor M. Zhuk ([ORCID 0009-0003-1670-8388](https://orcid.org/0009-0003-1670-8388))  
> **Software Archive (Zenodo):** [Concept DOI: 10.5281/zenodo.25509811](https://doi.org/10.5281/zenodo.25509811)  
> **Companion Models (Hugging Face):** [Qwen3.5-9B](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) · [Qwen3.5-4B](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) · [Qwen3.8-27B](https://huggingface.co/Nondual-Observer/Qwen3.8-27B-DOT-Cuckoo-v2) · [Whisper Large v3](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) · [Cohere Transcribe 2.0](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) · [Cohere Nano](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) · [Collection](https://huggingface.co/collections/Nondual-Observer/dot-cuckoo-data-free-4-bit-models-6b1d06c171bfb89b06c3bdc4)  
> **License:** Cuckoo Non-Commercial Research License v1.0 (`LICENSE`). **No patent license is granted for commercial use.**  
> **Patent Pending (FIPS, RU):** No. 2026137954, No. 2026137952, No. 2026138012, No. 2026138010, No. 2026138007, No. 2026138397.

**Cuckoo Engine v3.0.0** (unrelated to Cuckoo Sandbox) is a standalone native C11/C++17 inference runtime and closed-binary SDK for `.sph` models: hardware-neutral single-file containers built with data-free spherical and E8 lattice quantization. One prebuilt library (`libsph_shared`) runs language models, hybrid Mixture-of-Experts (MoE), vision-language models, and speech recognition with zero PyTorch, zero cuDNN, and zero runtime compiler dependencies.

## Flagship Showcase: Qwen4-35B-A3B (Cuckoo 4-8-8, 4.6 bpw)

Qwen4-35B-A3B combines 35B backbone/expert weights (about 3B active per token), a 20B n-gram table (PLE), and a 2B draft layer. Keeping the 4-bit PLE table on SSD and using a 4-bit spherical KV cache (KV 4-bit) fits the full model on a single 24 GB GPU or 32 GB Apple Silicon Mac:

| Metric | 16-bit | Unsloth UD-Q4 | Basalt NVFP4 | Cuckoo 4-8-8 (4.6 bpw) |
| :--- | ---: | ---: | ---: | ---: |
| Disk size, GB | 113.7 | 36.2 | 34.4 | **31.5** |
| Core weights (GPU), GB | ~74.0 | ~24.7 | ~23.0 | **20.1** |
| `basalt-quality-v2` KLD | 0.0000 | N/A | 0.0711 | **0.0672** |
| AIME 2026 | N/A | N/A | 93.3% | **96.7%** |

*Additional completed Qwen4-35B-A3B results (temperature 1.0, zero repetition penalty): GPQA Diamond 86.4% (0 loops), LiveCodeBench v6 73.7% (Hard 61.2%), AllenAI IFBench 42.7% Strict / 52.3% Loose. Live v3.0.0 strict decode: 31.31 tok/s on RTX 4090 (20.4 GB peak VRAM), 17.19 tok/s on A40, 5.01 tok/s on Tesla T4 16 GB (GPU+RAM tier, 0 disk reads); Apple M1 Max Metal production auto reaches 42.18 tok/s prefill, 8.41 tok/s M1 decode, and 13.71 tok/s with MTP K=3 (70.83% accept). Full report: [article/QWEN4_35B_A3B_EN.md](article/QWEN4_35B_A3B_EN.md).*

## 60-Second Quickstart

### Python (`from_pretrained`, auto-downloads verified v3.0.0 runtime)

```bash
pip install git+https://github.com/Nondual-Observer/cuckoo-runtime.git
python3 -c 'from cuckoo_engine import CuckooModel; m = CuckooModel.from_pretrained("Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo"); print(m.transcribe("sample_16k.wav").text)'
```

### 1. Download and Unpack the SDK

```bash
# Example: Linux x86-64 CUDA 12.4 static (or pick macOS Metal / Linux CPU / Windows x64 below)
curl -fsSL -O https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz
mkdir -p ./cuckoo_sdk
tar -xzf cuckoo-engine-bin-linux-x86_64-cuda.tar.gz --strip-components=1 -C ./cuckoo_sdk

# Verify C11 ABI constants offline (zero GPU required)
python3 -B -O ./cuckoo_sdk/python/cuckoo_engine.py \
  --verify-abi-headers ./cuckoo_sdk/include/sph/sph_format.h
```

### 2. Run a Reasoning LLM or OpenAI-Compatible HTTP Server

```bash
huggingface-cli download Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo \
  qwen35-9b-cuckoo-v2_1-sgne-s4.sph tokenizer.json --local-dir ./weights_9b

# Interactive CLI
./cuckoo_sdk/bin/cuckoo_llm \
  --model ./weights_9b/qwen35-9b-cuckoo-v2_1-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --backend auto --kv-codec turbo --mode thinking \
  --prompt "Compute 17 * 23 and explain briefly."

# OpenAI-compatible HTTP server (works with Open WebUI, Continue, and coding agents)
python3 ./cuckoo_sdk/python/serve_cuckoo.py \
  --model ./weights_9b/qwen35-9b-cuckoo-v2_1-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --lib ./cuckoo_sdk/lib/libsph_shared.so \
  --kv-codec turbo --max-seq 262144 --port 8080
```

### 3. Run Speech Recognition (Whisper or Cohere)

```bash
huggingface-cli download Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo \
  cohere_transcribe_2_nano_cuckoo.sph --local-dir ./weights_asr

./cuckoo_sdk/bin/cuckoo_asr \
  --model ./weights_asr/cohere_transcribe_2_nano_cuckoo.sph \
  --audio sample_16k.wav --backend auto
```

## Ways to Use and Integrate

| Interface | Artifact | Use Case |
| :--- | :--- | :--- |
| Ready CLI tools | `cuckoo_llm`, `cuckoo_asr`, `cuckoo_bench` | Local chat, batch transcription, reproducible JSON benchmarking |
| Python SDK and HTTP server | `python/cuckoo_engine.py`, `python/serve_cuckoo.py` | Zero-PyTorch scripting, OpenAI endpoints, tool calling, live `/v1/memory` |
| Native C11 SDK | `libsph_shared` + `include/sph/*.h` (213 symbols) | Embedding via CMake `find_package` or `pkg-config`; see `examples/consumer_hermes_c11.c` |
| Hardware backends | CUDA 12.4 static, Apple Metal, AVX-512/AVX2, NEON | Linux x86-64, macOS arm64, Windows x64 MSVC 2022 |

## Memory Tiers for Large MoE Models

The runtime assigns hot backbone layers, routed experts, and the 10.9 GB PLE n-gram table automatically (`--moe-tier auto`) or via explicit override. See [docs/MEMORY_TIERS_AND_MOE.md](docs/MEMORY_TIERS_AND_MOE.md) for full CLI recipes.

| Tier | CLI Flag | Weight Placement | Target Hardware |
| :--- | :--- | :--- | :--- |
| Full GPU | `--moe-tier full` | Core + all MoE experts in VRAM (PLE on SSD) | RTX 4090 / 3090, A40 / A100, Mac 32 – 48 GB |
| GPU + RAM | `--moe-tier gpu_ram` | Hot core + cached slots in VRAM; rest in pinned RAM | Mid-range GPUs (Tesla T4 verified; RTX 3060 pending) |
| Direct SSD | `--moe-tier ssd` | Core in VRAM; 4,096-byte capsules streamed from NVMe | Entry GPUs and laptops with fast NVMe SSD |

*Across all tiers, the Qwen4-35B-A3B PLE n-gram table stays on SSD (0 GB VRAM) backed by a 16.5 MB RAM hot-row cache.*

## Supported Model Families and Containers

All four container generations (SPH3V30, SPH4CPU, SPH4F64, and SPHUNIF) run natively without reconversion. See [docs/MIGRATION_V1_V2_TO_V3.md](docs/MIGRATION_V1_V2_TO_V3.md).

| Family | Model | Scheme (`B-C-H`) | Size (GB) | Weights |
| :--- | :--- | :--- | ---: | :--- |
| MoE Hybrid LLM | Qwen4-35B-A3B | Cuckoo 4-8-8 (4.6 bpw) | 31.5 (Core 20.1) | Report ready (`article/`) |
| Hybrid Reasoning LLM | Qwen3.8-27B | Cuckoo 4-8-4 (4.9 bpw) | 16.5 | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.8-27B-DOT-Cuckoo-v2) |
| Hybrid Reasoning LLM | Qwen3.5-9B | Cuckoo 4-8-6 (4.9 bpw) | 5.61 / 6.97 | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) |
| Hybrid Reasoning LLM | Qwen3.5-4B | Cuckoo 4-8-4 (4.7 bpw) | 2.55 | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) |
| ASR (FastConformer) | Cohere Transcribe 2.0 (2.15B) | Cuckoo 4-8s-4 (4.6 bpw) | 1.15 | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) |
| ASR (FastConformer) | Cohere Transcribe 2.0 Nano (456M) | Cuckoo 4-8-8 (5.1 bpw) | 0.29 | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) |
| ASR (Encoder-Decoder) | Whisper Large v3 (1.55B) | Cuckoo 4-8-8 (5.0 bpw) | 0.90 | [Hugging Face](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) |

*ASR containers embed their tokenizer directly in the `.sph` file. LLM containers pair with standard `tokenizer.json`. All scheme labels follow the B-C-H (body-critical-head) plus total bpw convention; KV cache precision (KV 4-bit or KV FP16) is tracked separately.*

## Why a Custom `.sph` Format and Native Core

1. **100% data-free and single-file portable:** weights quantize directly from 16-bit checkpoints with no calibration datasets, and one `.sph` file runs identically across CUDA, Metal, Linux, and Windows (optional `.sphcache` sidecars hold repacks). See [docs/SPH_UNIFIED_FORMAT.md](docs/SPH_UNIFIED_FORMAT.md).
2. **Numerical protection for long contexts:** norms, routers, and GatedDeltaNet decay gates stay in raw 32-bit precision, paired with split 4-bit attention and 64-bit rotary phase reduction.
3. **Exact checkpoint-replay speculation:** Multi-Token Prediction snapshots compact linear-recurrent state before draft bursts and replays only accepted prefixes for bit-exact greedy parity (70.83% accept on Qwen4 M1 Max, 75.00% on Qwen3.5-4B RTX 4090).
4. **Built-in execution passport and loop damping:** Observer Loop Guard v2.5 reads passport defaults directly from the container and damps repetitive loops without external wordlists.
5. **Verified extensibility and cross-silicon parity:** the reference Hermes plugin adds a new architecture in 490 lines with zero core edits (`examples/consumer_hermes_c11.c`), and Qwen4-35B-A3B matches bit-for-bit across T4, A40, and RTX 4090 (33 steps, `fnv64 = f3aa265d25326926`). See [docs/ENGINE_V3_ARCHITECTURE.md](docs/ENGINE_V3_ARCHITECTURE.md).

## Verified v3.0.0 Benchmarks (Summary)

Full machine-readable report: [`benchmarks/v3_0_0_5platform_verification.json`](benchmarks/v3_0_0_5platform_verification.json). Previous ASR leaderboard reports remain under `benchmarks/cohere_open_asr_t4_batched.json`.

| Model | Hardware | Prefill (tok/s) | Decode M1 / MTP K=3 (tok/s) |
| :--- | :--- | ---: | ---: |
| Qwen3.5-4B | NVIDIA RTX 4090 | 4,983.13 (4K) | 195.24 / **276.28** |
| Qwen3.5-9B | NVIDIA RTX 4090 | 3,431.57 (4K) | 122.93 / **153.73** |
| Qwen3.5-4B | NVIDIA A40 | 1,982.43 (4K) | 139.43 / **189.55** |
| Qwen3.5-9B | NVIDIA A40 | 1,422.92 (4K) | 89.10 / **99.97** |
| Qwen3.5-4B | Xeon AVX-512 VNNI CPU | 11.80 (512) | 2.50 / 2.48 |
| Qwen4-35B-A3B E8 | Apple M1 Max Metal | 42.18 (512) | 8.41 / **13.71** |

*ASR highlights on Tesla T4 16 GB (17.0 hours across 5 Open ASR splits): Cohere Transcribe 2.0 reaches 4.40% macro WER at 95.0x real time; Cohere Nano reaches 5.14% macro WER at 177.6x real time.*

## Release Downloads (v3.0.0)

Prebuilt archives are hosted in [GitHub Release v3.0.0](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v3.0.0). No binaries are committed to git history.

| Archive | Platform | Size | SHA-256 |
| :--- | :--- | ---: | :--- |
| [cuckoo-engine-bin-linux-x86_64-cuda.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz) | Linux x86-64 CUDA 12.4 static (sm_75 – sm_90, glibc 2.35) | 35.74 MB (35,743,054 B) | `42d12995ab98c6ebf3b78e02f247dda2386c6881ca440717ee227ea8eb740c47` |
| [cuckoo-engine-bin-macos-arm64-metal.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-macos-arm64-metal.tar.gz) | macOS arm64 Apple Metal (M1 – M4) + NEON CPU | 2.02 MB (2,024,167 B) | `ecfb2774e95eaca3aab43766aff48bb1925e96308e28fee505344bae8c9cefeb` |
| [cuckoo-engine-bin-linux-x86_64-cpu.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-linux-x86_64-cpu.tar.gz) | Linux x86-64 CPU (glibc 2.35, AVX-512 / AVX2 / scalar) | 1.84 MB (1,838,786 B) | `7480b5479ee7aa64618ec50bc67885cad35d9745a4064e638d5003dc6c4830ec` |
| [cuckoo-engine-bin-windows-x86_64.zip](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-windows-x86_64.zip) | Windows x64 MSVC 2022 CPU (AVX-512 / AVX2 / scalar) | 2.75 MB (2,745,953 B) | `239cc886d2ca1c31e8c40a4ab68e831ecfa5192d7b8fb2cdf597d470533828c9` |

Each archive unpacks into bin/, lib/ (with pkgconfig/libsph.pc), include/sph/ (6 C11 headers), python/ (cuckoo_engine.py and serve_cuckoo.py), LICENSE, and `SHA256SUMS.txt`.

## Limitations, Verification, and Licensing

- **Closed-binary SDK:** this repository publishes C11 headers, Python SDK, HTTP server, examples, docs, and verified benchmark JSONs; C++/CUDA/Metal engine sources stay private. Run `python3 -O verification/verify_repo_integrity.py` to check `SHA256SUMS.txt`, ABI headers, and zero leaked binaries offline. Zero network telemetry is built into the runtime.
- **Public converter status:** the standalone `.sph` quantization converter is not bundled in this release; pre-converted weights ship on Hugging Face.
- **Consumer 12 GB GPU follow-up:** the `gpu_ram` tier is verified on Tesla T4 16 GB, while standalone verification on an RTX 3060 12 GB + 32 GB RAM PC (plus 2 sanitizer sub-probes that timed out on A40 without benchmark-skip) is scheduled right after v3.0.0.
- **Single-model server process:** `serve_cuckoo.py` hosts one loaded `.sph` container per HTTP process.
- **Non-commercial license:** personal, academic, educational, and non-commercial research use only under **Cuckoo Non-Commercial Research License v1.0** (`LICENSE`). **No patent license is granted for commercial use.** Pending RU Patent Applications (FIPS): 2026137954, 2026137952, 2026138012, 2026138010, 2026138007, 2026138397. For commercial licensing inquiries, open an issue or contact the author via ORCID.

## Citation

```bibtex
@software{zhuk2027cuckooengine,
  author       = {Zhuk, Igor M.},
  title        = {Cuckoo Engine v3.0.0 (libsph): Native C11/CUDA/Metal/CPU Inference Runtime for Spherical and E8 Lattice Quantized Models},
  version      = {3.0.0},
  year         = {2027},
  publisher    = {Zenodo},
  url          = {https://doi.org/10.5281/zenodo.25509811}
}
```
