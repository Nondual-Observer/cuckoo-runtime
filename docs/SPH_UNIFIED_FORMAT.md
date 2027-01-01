# SPH Unified Container Format (Overview)

A `.sph` file is a single, hardware-neutral container for quantized language, multimodal, and speech models. Instead of storing weights in generic blocks that require temporary unpacking into 16-bit matrices before computing, `.sph` aligns every block, scale stream, and transform metadata directly with the register-resident kernels in Cuckoo Engine.

## 1. Three Core Contracts

Every `.sph` container guarantees three independent properties:

1. **Single-file reproducibility:** one file works identically across NVIDIA GPUs, Apple Silicon, Linux CPU, and Windows CPU. Platform-specific weight repacks live in optional `.sphcache` sidecar files, so the primary `.sph` file never changes.
2. **Integrity before execution:** a 128-byte header is followed by a section directory authenticated with BLAKE3-256 digests and deterministic CBOR metadata (RFC 8949). Truncated files, tampered headers, or mismatched companion shards fail cleanly at load time with zero crashes.
3. **Explicit mathematics with zero hidden state:** every orthogonal transform stores its exact sign diagonal or materialized transform metadata inside the container. No secret PRNG seeds or external calibration scripts are needed at runtime.

## 2. Container Generations

Cuckoo Engine v3.0.0 reads all four container generations natively without reconversion:

| Generation | Typical Models | Key Features |
| :--- | :--- | :--- |
| Legacy v3 (SPH3V30) | Early Whisper and Conformer checkpoints | Split nibbles/int8 with group-64 16-bit scales |
| Legacy CPU v4 (`SPH4CPU`) | Qwen3.5-4B CPU builds | Packed CPU-ready layout with explicit transform tags |
| Legacy Hybrid v4 (`SPH4F64`) | Qwen3.5-9B v2.1 / v4, Qwen3.8-27B | 32-bit recurrent gates, embedded passport |
| Unified (`SPHUNIF`) | Qwen4-35B-A3B (Core, PLE, MTP), new models | 128-byte header, deterministic CBOR, BLAKE3-256, streaming capsules |

## 3. Section Layout and Feature Gates

A Unified `.sph` container stores typed sections referenced by a fixed 80-byte directory entry table:

- Model manifest and architecture configuration (deterministic CBOR).
- Tensor index with explicit shape, logical dtype, physical layout, codec ID, and byte offsets.
- Tensor payload aligned to 64 bytes (or 4,096 bytes for direct NVMe streaming capsules).
- Execution passport (sampling defaults, thinking boundaries, repetition damping metadata) embedded directly inside the file.
- Optional tokenizer and metadata payloads (used by ASR models so Cohere and Whisper ship as a single self-contained file).

Required and optional feature bitmasks in the 128-byte header prevent silent misinterpretation: if a container requires a newer codec such as the E8 lattice format (`Hyper-LUT-E8` with unsigned E4M4 scales and explicit exponent bias streams), older readers reject it explicitly instead of producing garbage tokens.

## 4. Clean Seams and Data-Free Quantization

All weights in `.sph` are quantized directly from the original 16-bit checkpoint with zero calibration datasets and zero fine-tuning:

- **Fused matrix seams:** when QKV or Gate/Up projections are concatenated, Hadamard rotations never cross logical sub-matrix boundaries.
- **Protected high-sensitivity weights:** RMSNorm scales, router weights, and GatedDeltaNet decay parameters remain in raw 32-bit precision.
- **Critical projections at 8-bit:** attention projections, embeddings, and language model heads can be stored in 8-bit (`I8_SYM` or `I8_SYM_AMAX`) while bulk MLP and MoE expert blocks stay in 4-bit spherical or E8 lattice codebooks.

## 5. Multi-File Companion Linkage

Large sparse architectures such as Qwen4-35B-A3B split cleanly into three linked `.sph` files:

- **Core:** transformer backbone, dense layers, and routed MoE experts (20.13 GB).
- **PLE companion:** n-gram lookup table designed to stay on SSD (10.88 GB).
- **MTP companion:** lightweight draft layer for speculative decoding (0.49 GB).

Each companion embeds the Core file's content digest (`base_content_digest`) inside its manifest. At startup, the engine verifies the cryptographic match before allocating GPU memory, making accidental cross-version file mixing impossible.

## 6. Robustness and Negative Testing

An offline suite of malformed container test cases (bad magic bytes, truncated sections, overflowing offsets, invalid UTF-8/CBOR keys, invalid exponent biases, mismatched companion digests) and three coverage-guided libFuzzer targets test the reader, runtime guardrails, and sparse KV/MoE streaming layers.

## License

The `.sph` format specification and reader are distributed under the **Cuckoo Non-Commercial Research License v1.0** (`LICENSE`). **No patent license is granted for commercial use.** Pending RU Patent Applications (FIPS): 2026137954, 2026137952, 2026138012, 2026138010, 2026138007, 2026138397.
