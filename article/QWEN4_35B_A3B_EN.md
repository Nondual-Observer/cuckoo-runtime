# Qwen4-35B-A3B in Cuckoo 4-8-8 (4.6 bpw): Accuracy, Memory to 1M Context, and Speed

## 1. Introduction

Qwen4-35B-A3B combines 35B backbone and Mixture-of-Experts parameters (roughly 3B active per token) with a 20B-parameter n-gram lookup table (PLE) and a 2B-parameter multi-token prediction layer. In native 16-bit precision the complete model occupies 113.7 GB and requires server-class accelerators.

We built a data-free Cuckoo 4-8-8 (4.6 bpw) package using the Unified E8 container format, an SSD-resident 4-bit PLE table, and a 4-bit spherical KV cache (KV 4-bit). This report presents verified disk sizes, direct probability-distribution fidelity checks, memory scaling up to 1M tokens, all five completed independent benchmarks, and live throughput numbers measured on Cuckoo Engine v3.0.0.

Four builds of the same base model appear in the comparisons:

- **16-bit**: unmodified Qwen4-35B-A3B reference weights (113.7 GB).
- **Unsloth UD-Q4**: dynamic GGUF build across two shards (36.2 GB total).
- **Basalt NVFP4**: public 4-bit build with 8-bit dense layers and 8-bit KV cache (34.4 GB).
- **Cuckoo 4-8-8**: our data-free E8 package with structural loop correction and 4-bit KV cache (31.5 GB total on disk, 20.1 GB Core weights).

## 2. File Footprint and Companion Split

Rather than mixing every component into one monolithic file, the Cuckoo package splits cleanly into three cryptographically linked `.sph` files:

| Component | 16-bit | Unsloth UD-Q4 | Basalt NVFP4 | Cuckoo 4-8-8 |
| :--- | ---: | ---: | ---: | ---: |
| Total disk size, GB | 113.7 | 36.2 | 34.4 | **31.5** |
| Core weights (GPU), GB | ~74.0 | ~24.7 | ~23.0 | **20.1** |
| PLE n-gram table (SSD), GB | ~40.0 | ~11.5 | ~11.4 | **10.9** |
| Compression vs. 16-bit, x | 1.00 | 3.14 | 3.31 | **3.61** |

*Decimal gigabytes from on-disk file sizes. Cuckoo total sums Core (20,127,326,208 B), PLE (10,880,258,048 B), and MTP 1-layer draft (485,019,648 B).*

At 31.5 GB total, Cuckoo 4-8-8 saves 2.9 GB over Basalt NVFP4 and 4.7 GB over Unsloth UD-Q4. The Core weights and working buffers fit inside a single 24 GB GPU such as RTX 4090 or RTX 3090 while the 10.9 GB PLE table stays on SSD.

## 3. Fidelity Against 16-Bit Reference

Quantization fidelity was evaluated on the open `basalt-quality-v2` corpus (417 multi-turn conversations, 205,459 scored tokens) against exact 16-bit reference logits.

| Domain (205,459 tokens) | Basalt MXFP8 | Basalt NVFP4 | Cuckoo 4-8-8 |
| :--- | ---: | ---: | ---: |
| Overall KLD (lower is better) | 0.0390 | 0.0711 | **0.0672** |
| Top-1 agreement, % | 95.37 | 93.67 | **93.81** |
| Perplexity ratio vs. 16-bit | 1.012 | 1.047 | **1.044** |
| Code KLD (59,558 tokens) | 0.0080 | 0.0144 | **0.0140** |
| Reasoning KLD (10,732 tokens) | 0.0113 | 0.0187 | **0.0177** |
| Multilingual KLD (33,823 tokens) | 0.0656 | 0.1236 | **0.1126** |
| Long context KLD (4,011 tokens) | 0.0320 | 0.0558 | **0.0494** |

*Basalt figures come from the published model card on the same 205,459-token corpus (8-bit KV cache, RAM-resident PLE). Cuckoo 4-8-8 uses a smaller 4-bit KV cache and SSD-resident PLE.*

Cuckoo 4-8-8 lowers overall KLD by 5.5% relative to Basalt NVFP4 and leads in five of six domains, including an 8.9% reduction on multilingual text and an 11.4% reduction on long-context samples.

## 4. Memory Scaling up to 1 Million Tokens

Only one quarter of Qwen4-35B-A3B layers use classic attention KV caches; the remaining three quarters run linear recurrence with fixed state size. Combined with 4-bit spherical KV compression, long contexts stay remarkably compact.

| Context Length | 16-bit KV, GB | Cuckoo 4-bit KV, GB | Total Memory (Cuckoo), GB |
| :--- | ---: | ---: | ---: |
| 65K (2 streams) | ~2.7 | **~0.9** | **21.9** |
| 131K | ~2.8 | **~0.9** | **21.8** |
| 256K | ~5.5 | **~1.8** | **22.6** |
| 1M tokens | 22.1 | **7.0** | **~28.3** |

*Measured directly on NVIDIA L4 (65K and 131K) and Apple M1 Max (256K; 22.0 GB without MTP). The 1M KV buffer was measured in a standalone test (7.0 GB vs. 22.1 GB FP16, a 3.16x reduction). The 10.9 GB PLE table stays on SSD with a 16.5 MB RAM hot-row cache.*

## 5. Independent Benchmarks (5 of 5 Completed)

All five benchmarks were run in standard reasoning mode (temperature 1.0, zero repetition penalty, zero output truncation):

| Benchmark | Split / Limit | Basalt NVFP4 | Cuckoo 4-8-8 |
| :--- | ---: | ---: | ---: |
| AIME 2026 | 30 / 30 (131K) | 93.3% | **96.7%** (29 / 30) |
| GPQA Diamond | 198 / 198 (131K) | N/A | **86.4%** (171 / 198) |
| LiveCodeBench v6 | 175 / 175 (131K) | N/A | **73.7%** (129 / 175, Hard 61.2%) |
| AllenAI IFBench Strict | 300 / 300 (65K) | N/A | **42.7%** |
| AllenAI IFBench Loose | 300 / 300 (65K) | N/A | **52.3%** |

*Health diagnostics: AIME 2026 recorded 0 loops, 1 healthy length cutoff, and 0 CJK leaks. GPQA Diamond recorded 0 loops, 5 healthy cutoffs, and 0 CJK leaks. LiveCodeBench v6 recorded 5 loops, 10 healthy cutoffs, and 0 CJK leaks. IFBench recorded 5 loops, 6 healthy cutoffs, and 4 CJK leaks.*

## 6. Live Throughput on Cuckoo Engine v3.0.0

Measured directly on frozen Cuckoo Engine v3.0.0 with exact cross-silicon verification (zero unexpected fallbacks, identical 33-step token and logit checksums across T4, A40, and RTX 4090):

| Hardware | Tier Resolved | Mode | Throughput (tok/s) |
| :--- | :--- | :--- | ---: |
| NVIDIA RTX 4090 24 GB | Full GPU | Strict decode (32 steps, 20.4 GB peak) | **31.31** |
| NVIDIA A40 48 GB | Full GPU | Strict decode (32 steps) | **17.19** |
| NVIDIA Tesla T4 16 GB | GPU + RAM | Strict decode (6,787 VRAM slots, 0 disk reads) | **5.01** |
| Apple M1 Max 32 GB Metal | Full GPU | Prefill 512 / Decode M1 / MTP K=3 (70.83% accept) | **42.18 / 8.41 / 13.71** |
| Apple M1 Max 32 GB Metal | Direct SSD | Strict decode (32 steps) | **3.56** |

*RTX 4090, A40, and T4 rows report strict-mode verification probes without speculative drafting; Apple M1 Max production row reports MTP K=3 speedup with exact greedy parity against single-step decode.*

## 7. Limitations and License

1. **Consumer 12 GB GPU test pending:** the GPU+RAM tier is verified on Tesla T4 16 GB; standalone testing on an RTX 3060 12 GB + 32 GB RAM workstation is scheduled as a post-release update.
2. **Non-zero loop tail on coding/instruction sets:** while AIME 2026 and GPQA Diamond had zero loops, LiveCodeBench v6 and IFBench each logged 5 loops across 175 and 300 tasks respectively.
3. **License:** weights, format, and runtime are released under the **Cuckoo Non-Commercial Research License v1.0** (`LICENSE`). **No patent license is granted for commercial use.** Pending RU FIPS applications: 2026137954, 2026137952, 2026138012, 2026138010, 2026138007, 2026138397.
