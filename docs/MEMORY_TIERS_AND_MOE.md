# Memory Tiers and MoE Streaming Guide

Large Mixture-of-Experts (MoE) models activate only a small fraction of their weights on each token. Cuckoo Engine v3.0.0 separates hot backbone layers, routed expert capsules, and huge n-gram lookup tables across three hardware memory tiers so you can run a 35B+20B+2B model on everyday workstations and consumer GPUs.

## 1. Three MemoryPlan Tiers

The engine resolves a `MemoryPlan` automatically from live free VRAM, system RAM, and Apple Silicon unified memory budget (`--moe-tier auto`), or you can override it explicitly:

| Tier | CLI Flag | Where Weights Live | Best Hardware |
| :--- | :--- | :--- | :--- |
| Full GPU | `--moe-tier full` | Core + all MoE experts in VRAM (PLE stays on SSD) | RTX 4090 / 3090, A40 / L40 / A100, Mac 32 – 48 GB |
| GPU + RAM | `--moe-tier gpu_ram` | Hot core and active expert slots in VRAM; remaining experts in pinned RAM | Mid-range GPUs (Tesla T4, RTX 3060 + 32 GB RAM) |
| Direct SSD | `--moe-tier ssd` | Hot core in VRAM; routed experts streamed directly from NVMe capsules | Entry GPUs and laptops with fast NVMe SSD |

Note that on Apple Silicon Macs, the engine measures the live unified memory budget (`recommendedMaxWorkingSetSize`) dynamically instead of hardcoding fixed limits.

## 2. How Capsule Streaming Works

Each MoE expert shard inside a Unified `.sph` container is stored as a 4,096-byte page-aligned streaming capsule.

- **Unbuffered direct I/O:** the streaming pool (CapsuleStreamPool) bypasses OS page cache pollution using `O_DIRECT` on Linux, `F_NOCACHE` on macOS, and `FILE_FLAG_NO_BUFFERING` (extended Windows path support) on Windows.
- **Zero-bounce transfers:** expert capsules transfer directly into reserved GPU staging slots without redundant CPU-side copies.
- **Lock-free prefetch:** the scheduler tracks hot experts in LRU/LFU slots while prefetching misses asynchronously during preceding layers.

## 3. SSD-Resident PLE (N-Gram Table)

In Qwen4-35B-A3B, the 20B-parameter Per-Layer Embedding (PLE) table takes 10.88 GB on disk in 4-bit format (`qwen4-35b-a3b-cuckoo-e8-ple-4b-v1.sph`), yet each token reads only a tiny slice of rows.

- Keeping PLE on SSD consumes **0 GB of VRAM** for the table itself.
- A compact hot-row cache in RAM takes just **16.5 MB** to accelerate repeated n-grams.
- Optional scale pinning (`--ple-pin-scales`) keeps only the compact scale metadata resident for lower random-read latency when spare RAM is available.

## 4. Recommended Recipes by Hardware

Below are tested configurations for Qwen4-35B-A3B (Cuckoo 4-8-8, 4.6 bpw Core + 4-bit PLE + MTP companion):

- **RTX 4090 / RTX 3090 (24 GB VRAM):** pass `--moe-tier auto` (resolves to full GPU residency at about 20.4 GB peak VRAM for Core + workspace, PLE on SSD). Fits up to 256K context with 4-bit spherical KV cache.
- **NVIDIA A40 / L40 / A100 (48 – 80 GB VRAM):** pass `--moe-tier full` for maximum speed and multi-slot context capacity (1M tokens fits in roughly 28.3 GB with 4-bit KV cache).
- **Apple Silicon Mac (32 – 48 GB Unified Memory):** pass `--moe-tier auto` with Metal enabled. Measured on Apple M1 Max 32 GB: full auto mode reaches 42.18 tok/s prefill (512 tokens), 8.41 tok/s single-step decode, and 13.71 tok/s decode with MTP K=3 (70.83% draft acceptance).
- **16 GB GPU (e.g., Tesla T4 + system RAM):** pass `--moe-tier gpu_ram`. Verified on Tesla T4 16 GB with 6,787 VRAM expert slots and zero disk reads during decode, matching full-GPU A40 and RTX 4090 outputs bit-for-bit across all 33 evaluated steps.
- **12 GB GPU + 32 GB RAM (e.g., RTX 3060 12 GB):** pass `--moe-tier gpu_ram`. Live verification on standalone RTX 3060 12 GB consumer hardware is scheduled as a follow-up update after v3.0.0.
- **8 GB GPU or disk-first testing:** pass `--moe-tier ssd` on a fast NVMe drive. Functional parity is verified against full GPU execution on Apple Silicon Metal.

## 5. Companion CLI Flags

| Flag | Purpose |
| :--- | :--- |
| `--moe-tier auto\|full\|gpu_ram\|ssd` | Select or override the resolved MoE residency tier |
| `--ple <path.sph>` | Attach the SSD-resident PLE n-gram companion container |
| `--ple-pin-scales` | Pin compact PLE scale metadata in RAM to reduce NVMe lookups |
| `--kv-codec fp16\|turbo` | Choose 16-bit KV cache or 4-bit spherical KV cache for long context |
| `--mtp auto\|0\|1\|2\|3` | Control Multi-Token Prediction speculative drafting depth |

*Exact flag support depends on model architecture; run `cuckoo_llm --help` to inspect the full flag list for your release archive.*
