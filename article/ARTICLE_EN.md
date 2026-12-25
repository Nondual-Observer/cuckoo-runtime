# Spherical Compression and Native Inference in Cuckoo Runtime

**Author:** Igor M. Zhuk ([ORCID 0009-0003-1670-8388](https://orcid.org/0009-0003-1670-8388))  
**Release Version:** Cuckoo Runtime v0.2.0 (December 25, 2026)  
**Russian version:** [ARTICLE_RU.md](ARTICLE_RU.md) · **Repository:** [Nondual-Observer/cuckoo-runtime](../README.md) · **Software Archive:** [DOI: 10.5281/zenodo.25509811](https://doi.org/10.5281/zenodo.25509811)  
**Research Preprints (Zenodo):** [Weight & KV Compression: 10.5281/zenodo.24959653](https://doi.org/10.5281/zenodo.24959653) · [CAT(0) Index & Prefill: 10.5281/zenodo.24959721](https://doi.org/10.5281/zenodo.24959721)  
**License:** Cuckoo Non-Commercial Research License v1.0 ([LICENSE](../LICENSE)). **No patent license is granted for commercial use.**  
**Patent Pending (FIPS, RU):** No. 2026137954, No. 2026137952, No. 2026138012, No. 2026138010, No. 2026138007, No. 2026138397.

---

## 1. Introduction and Bottlenecks of Conventional 4-Bit Quantization

Conventional 4-bit quantization for speech and reasoning models faces three bottlenecks. First, coordinate outliers in weight matrices skew uniform per-block scaling: a single large value stretches the scale of its entire block, collapsing smaller coefficients into a handful of discrete levels and shifting next-token probabilities. Second, at 64K to 262,144 tokens, leaving the context KV cache in 16 bits consumes tens of gigabytes of VRAM and turns every autoregressive step into a memory-bandwidth bottleneck even after weight compression. Third, engines that unpack 4-bit tensors into 16-bit scratch buffers before matrix multiplication waste both memory capacity and bus bandwidth.

Many quantization pipelines compensate for these losses using external calibration corpora or quantization-aware training (QAT). Cuckoo Runtime takes a different path: its `.sph` spherical container aligns weights with zero external datasets and zero fine-tuning, compresses long-context KV caches down to 4 bits, and runs inference directly over packed representations in a standalone native library without PyTorch or cuDNN.

---

## 2. Architecture of Spherical Compression

The `.sph` container replaces standard block quantization with four design principles. This article presents the public conceptual architecture; proprietary packing heuristics and low-level kernel implementations stay closed inside the prebuilt binary SDK.

1. **Data-free orthogonal alignment on the hypersphere.** Before quantization, weight matrices undergo fast orthogonal rotation into a balanced coordinate basis. Rare outlier energy spreads evenly across the block, suppressing extreme dynamic ranges without relying on external calibration texts such as WikiText or C4.
2. **Direction-norm separation and mixed-precision protection.** Each block stores a floating magnitude scale separately from symmetric directional quantization levels on the unit hypersphere. Sensitive components in hybrid models, including layer norms, recurrent state gates (GatedDeltaNet), and critical output projections, stay in 8-bit or full 32-bit precision so rounding noise cannot accumulate over long reasoning traces.
3. **On-the-fly execution without intermediate unpacking.** Across NVIDIA CUDA, Apple Silicon Metal, and x86_64/ARM64 CPUs, packed 4-bit weights stay compressed in device or unified memory and decode inside compute registers during matrix multiplication. Because the runtime never materializes 16-bit weight copies, memory traffic drops by roughly 3.5x to 4x.
4. **Compressed 4-bit spherical KV cache up to 262K and built-in speculative draft.** In full-attention layers, positional key coordinates are handled separately from semantic channels so rotary phase never contaminates value quantization. At 262,144 tokens, an 8.59 GB 16-bit KV cache shrinks to 3.09 GB (a 2.78x reduction saving 5.50 GB VRAM). For LLMs, the same `.sph` container bundles an integrated multi-token prediction (MTP) draft module compatible with continuous batching.

---

## 3. Fidelity Against 16-Bit Models and Internal Kernel Parity

Accuracy holds near the 16-bit baseline because orthogonal rotation removes axis-aligned outlier spikes prior to rounding, while 32-bit protection of recurrent gates prevents state drift on long sequences. External fidelity against uncompressed 16-bit models is paired with internal numerical parity: in greedy verification runs inside the `.sph` container, the fast default compute path matches the strict 32-bit floating-point reference path token-for-token.

On five full Open ASR Leaderboard splits evaluated on a single NVIDIA Tesla T4, batched Cohere Transcribe 2.0 (1.15 GB) records 4.40% macro WER (4.36% word-weighted) across 17.0 hours of audio with zero truncated outputs, while Cohere Nano records 5.14% macro WER and 4.96% word-weighted WER; Monsoon EN-IN triggers 4 repetition-guard detections without truncating outputs. On the Golden-28 parity suite, character error relative to the 16-bit NVIDIA NeMo reference is 0.06% while batched execution matches single-clip output on all 28 clips (`benchmarks/cohere_open_asr_t4_batched.json`).

| Model and Evaluation | Mode | Container Size, GB | External 16-Bit Fidelity / Internal Kernel Parity | Tesla T4 Throughput |
| :--- | :--- | ---: | :--- | :--- |
| Cohere Transcribe 2.0 (Open ASR, 17 h) | Batched CUDA GPU | 1.15 | 4.40% macro WER; 0.06% CER vs. 16-bit NeMo | 95.0x real-time |
| Cohere Transcribe 2.0 Nano (Open ASR) | Batched CUDA GPU | 0.29 | 5.14% macro WER; 0.24% CER vs. 16-bit NeMo | 177.6x real-time |
| Whisper Large v3 (25.05 s clip, full 30 s) | Fast FP16 compute path | 0.90 | 256/256 tokens vs. FP32 inside .sph | 4.61x real-time |
| Qwen3.5-4B (128-tok greedy check) | Fast path + MTP draft | 2.55 | 128/128 vs. FP32 inside .sph (0.0274 KLD vs. 16-bit BF16) | 49.5 tok/s |
| Qwen3.5-9B SGNE-S4 (128-tok greedy check) | Fast path + MTP draft | 5.61 | 128/128 vs. FP32 inside .sph (12/12 Pi at 262K) | 28.1 tok/s |

*Sources: full 4,371-clip Open ASR batched run (`benchmarks/cohere_open_asr_t4_batched.json`), internal FP32 kernel parity audits inside the `.sph` container (`benchmarks/t4_5model_turbo_report.json`), and Qwen3.5-4B logit audit against 16-bit BF16 (`benchmarks/c4_beacon56_v2_s63_verified.json` in the 4B release).*

Long-context fidelity up to 262,144 tokens is verified live through the OpenAI-compatible HTTP server (`serve_cuckoo.py`) using multi-turn Pi 1.10.0 coding agent suites. All 12 out of 12 scenarios (file reads, edits, shell commands, parallel tool calls, error recovery, and prefix caching) pass on Apple Metal for Qwen3.5-4B and Qwen3.5-9B v2.1 as well as on Tesla T4 CUDA for Qwen3.5-9B v4. At 258,575 input tokens on a single 16 GB Tesla T4, needle retrieval completes cleanly via structured tool calls (`benchmarks/live_4b_metal_pi12_report.json`, `benchmarks/live_9b_cuda_t4_260k_report.json`).

---

## 4. Throughput and Memory Footprint

Inference speed improves because autoregressive decoding is memory-bandwidth bound rather than compute bound. Moving packed 4-bit weights transfers 3.5x to 4x fewer bytes per layer, the 4-bit spherical KV cache trims 262K attention traffic by 2.78x, and register-level decoding eliminates extra global memory writes before tensor-core, Apple Metal, or CPU SIMD execution. CUDA Graphs, integrated MTP drafting, variable-length packed ASR batching, and v1.6 continuous LLM batching further keep hardware units saturated. Within the Qwen3.5-9B family, v2.1 (5.61 GB) is the compact 4-bit profile, while v4 (6.97 GB) keeps expanded 8-bit protection on sensitive projections tuned for 262K CUDA runs on Tesla T4.

| Model and Target | Backend | Prompt Prefill, tok/s | Base Decode, tok/s | Decode + MTP, tok/s | Min. VRAM at 262K, GB |
| :--- | :--- | ---: | ---: | ---: | ---: |
| Qwen3.5-4B | Tesla T4 CUDA | 913.5 | 41.3 | 49.5 | N/A |
| Qwen3.5-4B | Apple M1 Max Metal | 339.4 | 53.0 | 62.4 | 6.05 |
| Qwen3.5-9B v2.1 | Tesla T4 CUDA | 648.9 | 25.8 | 28.1 | N/A |
| Qwen3.5-9B v2.1 | Apple M1 Max Metal | 198.0 | 34.3 | 38.3 | 8.51 |
| Qwen3.5-9B v4 | Tesla T4 CUDA | N/A | N/A | N/A | 9.54 – 9.60 |

*Prefill and decode throughput measured on 512-token prompts and 128-token generation; minimum 262K VRAM is read from the HTTP server memory endpoint with 4-bit spherical KV cache active, including weights, recurrent state, and runtime buffers (9.54 GB on the 260K NIAH run with 0.031 GB scratch vs. 9.60 GB on the 12-scenario Pi suite with 0.116 GB scratch; reports `benchmarks/mac_metal_llm_report.json`, `benchmarks/live_9b_metal_pi12_report.json`, `benchmarks/live_9b_cuda_t4_pi12_report.json`, `benchmarks/live_9b_cuda_t4_260k_report.json`).*

On Tesla T4 for Qwen3.5-4B, enabling swizzled register kernels and CUDA Graphs over the container's strict 32-bit baseline lifts 512-token prefill from 63.8 to 913.5 tok/s (14.3x faster) and decode from 15.9 to 49.5 tok/s with MTP (3.1x faster, peaking at 54.9 tok/s in CLI generation). At 258,697 tokens, a prefix-cache hit lowers Turn-2 time-to-first-token from 2,068 s to 2.2 s on Tesla T4.

For ASR on Tesla T4, packed batching hits 95.0x real-time on Cohere Transcribe 2.0 (processing 17 hours of audio in about 10.7 minutes) and 177.6x on Cohere Nano. On Whisper Large v3, full 30-second execution rises from 1.32x to 1.59x on the 4.17 s clip and 4.61x on the 25.05 s clip with exact token parity, while trimming 30-s silence padding on the short 4.17 s clip reaches 10.45x (7.9x over strict FP32).

---

## 5. Limitations

1. **Closed-binary compute kernels:** this repository publishes C11 headers, Python bindings, HTTP server, launcher scripts, and benchmark logs, while core C++, CUDA, and Metal kernels remain proprietary.
2. **GPU architecture floor:** Linux CUDA builds target NVIDIA Turing through Hopper (compute capability 7.5 to 9.0); Pascal and older GPUs are unsupported.
3. **Custom container format:** standard PyTorch, vLLM, or llama.cpp loaders do not read `.sph` files directly; execution requires `cuckoo-runtime`.
4. **Audio chunk limit:** Cohere Transcribe encoders process windows up to 35 s, requiring VAD or silence segmentation for longer recordings.
5. **Non-commercial license:** use is restricted to research and evaluation under the [Cuckoo Non-Commercial Research License v1.0](../LICENSE).

---

## 6. References

1. Zhuk, I. M. (2026). *Theory of Observed Distinction (DOT), Volumes I and II*. [Hexagon Vol. I: 2612.00140v1](https://hexagonmath.org/2612.00140v1) · [Vol. II: 2612.00141v1](https://hexagonmath.org/2612.00141v1) · [DOI: 10.5281/zenodo.23481643](https://doi.org/10.5281/zenodo.23481643).
2. Zhuk, I. M. (2026). *Data-Free 4-Bit Spherical Weight and KV Compression for Long-Context Reasoning Models*. [DOI: 10.5281/zenodo.24959653](https://doi.org/10.5281/zenodo.24959653).
3. Zhuk, I. M. (2026). *Sublinear Hyperbolic Prefix Indexing for Long-Context Inference*. [DOI: 10.5281/zenodo.24959721](https://doi.org/10.5281/zenodo.24959721).
4. Tseng, A. et al. (2024). *QuIP#: Even Better LLM Quantization with Hadamard Incoherence and Lattice Codebooks*. ICML 2024. [arXiv:2402.04396](https://arxiv.org/abs/2402.04396).
5. Ashkboos, S. et al. (2024). *QuaRot: Outlier-Free 4-Bit Inference in Rotated LLMs*. NeurIPS 2024. [arXiv:2404.00456](https://arxiv.org/abs/2404.00456).
6. Yang, S., Kautz, J., Hatamizadeh, A. (2024). *Gated Delta Networks: Improving Mamba2 with Delta Rule*. [arXiv:2412.06464](https://arxiv.org/abs/2412.06464).
7. Srivastav, V. et al. (2026). *Open ASR Leaderboard: Towards Reproducible and Transparent Multilingual and Long-Form Speech Recognition Evaluation*. [arXiv:2510.06961](https://arxiv.org/abs/2510.06961).
