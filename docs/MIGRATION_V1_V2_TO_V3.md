# Migrating from v0.1 / v0.2 to Cuckoo Engine v3.0.0

**No model reconversion is required.** Cuckoo Engine v3.0.0 (`libsph_shared`) reads all previously published v1, v2, v3, and v4 `.sph` model containers natively alongside the new Unified E8 containers.

## 1. Existing Models That Work Out of the Box

Drop your existing `.sph` downloads directly into the v3.0.0 binaries (cuckoo_llm, cuckoo_asr, cuckoo_bench, or `serve_cuckoo.py`):

| Previous Repo / Release | Model | Container Generation | Status on v3.0.0 |
| :--- | :--- | :--- | :--- |
| `cuckoo-v1` | Qwen3.5-9B | Legacy v4 (`SPH4F64`) | Native, faster decode/prefill |
| `cuckoo-cpu` | Qwen3.5-4B | Legacy v4 (`SPH4CPU`) | Native, AVX-512 / AVX2 / NEON |
| `cuckoo-v2` | Qwen3.8-27B | Legacy v4 (`SPH4F64`) | Native |
| `whisper-large-v3-cuckoo` | Whisper Large v3 | Legacy v3 (SPH3V30) | Native, single-file tokenizer |
| `cohere-transcribe-2-cuckoo` | Cohere Transcribe 2.0 & Nano | Legacy v3 (SPH3V30) | Native, batched GPU + 10-ms align |

## 2. Drop-In Upgrade Steps

1. Download the `v3.0.0` binary archive for your OS and backend from [GitHub Releases](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v3.0.0).
2. Verify the archive checksum against `SHA256SUMS.txt` and unpack into your SDK folder (`./cuckoo_sdk`).
3. Replace your old SDK folder or point `CUCKOO_LIB_PATH` to the new shared library (`libsph_shared.so`, `libsph_shared.dylib`, or `sph_shared.dll`).

Your existing CLI commands keep working:

```bash
# Existing Cohere Transcribe 2.0 / Nano model
./cuckoo_sdk/bin/cuckoo_asr \
  --model ./weights/cohere_transcribe_2_nano_cuckoo.sph \
  --audio sample_16k.wav --backend auto

# Existing Qwen3.5-9B model via OpenAI-compatible HTTP server
python3 ./cuckoo_sdk/python/serve_cuckoo.py \
  --model ./weights_9b/qwen35-9b-cuckoo-v2_1-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --lib ./cuckoo_sdk/lib/libsph_shared.so \
  --kv-codec turbo --max-seq 262144 --port 8080
```

## 3. What Changed Between v0.2.3 and v3.0.0

- **Frozen C11 ABI unchanged:** still **213 exported symbols**, zero breaking changes to existing C11 callers or `python/cuckoo_engine.py`.
- **New platforms:** Windows x64 (MSVC 2022 with AVX-512 VNNI runtime dispatch) is now included in the prebuilt release alongside Linux x64 CUDA 12.4 (static runtime), Linux x64 CPU (glibc 2.35), and macOS arm64 Apple Metal.
- **New container feature flag:** `include/sph/sph_format.h` adds the required feature flag for Unified E8 containers (`SPH_REQ_FEAT_D36_E8_MATH`), `UE4M4` unsigned scales, `I8_SYM_AMAX`, and materialized symmetric Hadamard transforms. Older v0.2.x binaries cannot open E8 Qwen4-35B-A3B files; upgrade to v3.0.0.
- **MoE memory tiers:** Qwen4-35B-A3B runs across full GPU, GPU+RAM, and direct NVMe SSD tiers with SSD-resident PLE n-gram tables.

## 4. Launcher Script Update

If you use `scripts/serve_cuckoo.sh`, note that its default runtime tag now targets `v3.0.0`. To pin an older release explicitly for reproduction, pass `CUCKOO_RUNTIME_VERSION=v0.2.3` in your environment.
