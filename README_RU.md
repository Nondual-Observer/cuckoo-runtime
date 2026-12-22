# Cuckoo Runtime

[![Релиз](https://img.shields.io/badge/Release-v0.1.1%20Public%20Beta-blue.svg)](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.1.1) [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25509811.svg)](https://doi.org/10.5281/zenodo.25509811) [![C11 ABI](https://img.shields.io/badge/C11%20ABI-v1.5%20(200%20symbols)-brightgreen.svg)](include/sph/sph_runtime.h) [![Платформы](https://img.shields.io/badge/Platforms-CUDA%2012.6%20%7C%20Apple%20Metal%20%7C%20Linux%20CPU-informational.svg)](#загрузки-релиза-v011-public-beta) [![Лицензия](https://img.shields.io/badge/License-Non--Commercial%20Research%20v1.0-orange.svg)](LICENSE)

**[English README](README.md)** · **[История изменений](CHANGELOG.md)** · **[Заголовки C11](include/sph/sph_runtime.h)** · **[Python SDK](python/cuckoo_engine.py)** · **[Примеры](examples/)** · **[Бенчмарки](benchmarks/)** · **[Лицензия](LICENSE)**

> **Автор:** И. М. Жук ([ORCID 0009-0003-1670-8388](https://orcid.org/0009-0003-1670-8388))  
> **Архив релизов (Zenodo):** [Concept DOI: 10.5281/zenodo.25509811](https://doi.org/10.5281/zenodo.25509811) · [v0.1.1 DOI: 10.5281/zenodo.25532210](https://doi.org/10.5281/zenodo.25532210)  
> **Готовые веса (Hugging Face):** [Cohere Transcribe 2.0 (2,15B)](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) · [Cohere Transcribe 2.0 Nano (456M)](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) · [Whisper Large v3](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) · [Qwen3.5-9B](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) · [Qwen3.8-27B](https://huggingface.co/Nondual-Observer/Qwen3.8-27B-DOT-Cuckoo-v2)  
> **Препринты (Zenodo):** [Сжатие весов и KV: 10.5281/zenodo.24959653](https://doi.org/10.5281/zenodo.24959653) · [Индекс CAT(0) и префилл: 10.5281/zenodo.24959721](https://doi.org/10.5281/zenodo.24959721)  
> **Теория (ТНР):** [Том I: 2612.00140v1](https://hexagonmath.org/2612.00140v1) · [Том II: 2612.00141v1](https://hexagonmath.org/2612.00141v1) · [DOI: 10.5281/zenodo.23481643](https://doi.org/10.5281/zenodo.23481643)  
> **Лицензия:** Cuckoo Non-Commercial Research License v1.0 ([`LICENSE`](LICENSE)). **No patent license is granted for commercial use.**  
> **Патентные заявки РФ (ФИПС):** № 2026137954, № 2026137952, № 2026138012, № 2026138010, № 2026138007, № 2026138397.

**Cuckoo Runtime** предлагает автономный нативный движок и бинарный SDK для запуска моделей распознавания речи (ASR) и гибридных рассуждающих языковых моделей (LLM) в сферическом 4-битном контейнере `.sph`. В поставку входят готовая библиотека `libsph_shared`, консольные утилиты (cuckoo_asr, cuckoo_llm, cuckoo_bench), замороженные заголовочные файлы C11 и лёгкая обёртка на Python с единственной зависимостью от NumPy.

## Основные возможности

- **Запуск без тяжёлых ML-фреймворков:** не требуются PyTorch, cuDNN, компилятор `nvcc` или CMake. Архивы для Linux с CUDA 12.6 статически включают CUDA Runtime и зависят только от драйвера NVIDIA и базовых системных библиотек (`libc`, `libm`, `libstdc++`).
- **Расчёт на месте без распаковки:** 4-битные сферические веса остаются сжатыми в видеопамяти или общей памяти и декодируются прямо во время матричных операций без создания 16-битных копий.
- **Пакетное распознавание речи на GPU:** плотная упаковка аудиозаписей разной длины в общий батч энкодера и декодера (`sph_runtime_asr_transcribe_batch_v14`) с возвратом до 8 лучших кандидатов на токен (top-k logprobs) и кадровых меток времени.
- **Гибридные рассуждающие языковые модели:** нативная поддержка гибридных архитектур с линейным и полным вниманием (Qwen3.5), выбор 16-битного или сферического 4-битного KV-кэша, встроенное спекулятивное ускорение (MTP) и адаптивное подавление зацикливаний.
- **Стабильный C11 ABI и проверка санитайзерами:** 200 экспортируемых C11-символов проверяются автономно по заголовочным файлам; сборка CUDA 12.6 прошла NVIDIA `compute-sanitizer` (`memcheck`, `synccheck`, `racecheck`) с результатом 0 ошибок и 0 предупреждений.

## Поддерживаемые семейства моделей

| Семейство | Модель | Размер (ГБ) | Встроенный токенизатор | Бэкенды | Веса |
| :--- | :--- | :---: | :---: | :--- | :--- |
| ASR (FastConformer) | Cohere Transcribe 2.0 (2,15B) | 1,15 | Да | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) |
| ASR (FastConformer) | Cohere Transcribe 2.0 Nano (456M) | 0,29 | Да | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) |
| ASR (Encoder-Decoder) | Whisper Large v3 (1,55B) | 0,90 | Да | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) |
| ASR (Conformer-RNNT) | GigaAM-v4 Zapformer-RNNT | 0,25 | Да | Metal, CUDA, CPU | Планируется в v0.2.0 |
| LLM (гибридная) | Qwen3.5-4B | 2,55 | Внешний JSON | CUDA, Metal, CPU | Планируется в v0.1.x |
| LLM (гибридная) | Qwen3.5-9B SGNE-S4 | 5,05 (v2) / 6,97 (v4) | Внешний JSON | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) |

*Все речевые `.sph`-контейнеры содержат токенизатор и паспорт модели внутри одного файла. Для языковых моделей Qwen3.5 рядом передаётся стандартный `tokenizer.json`.*

## Загрузки релиза (v0.1.1 Public Beta)

Готовые архивы прикреплены к [GitHub Release v0.1.1](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.1.1) (зафиксировано в Zenodo под [10.5281/zenodo.25532210](https://doi.org/10.5281/zenodo.25532210), сертифицированный срез `b117772`, замороженный C11 ABI v1.5). Бинарные файлы не хранятся в истории git.

| Архив | Платформа и архитектура | Точный размер | SHA-256 |
| :--- | :--- | ---: | :--- |
| [cuckoo-engine-bin-linux-x86_64-cuda.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.1.1/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz) | Linux x86_64, CUDA 12.6 (sm_75, sm_80, sm_86, sm_89, sm_90: T4, A100, RTX 30/40, L4, H100, H200) | 18,39 МБ (18 394 509 Б) | `60e749d98e40d4e92323285586f89a0823211655cdfc4cdbb1ab53be9bbc0fc1` |
| [cuckoo-engine-bin-macos-arm64-metal.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.1.1/cuckoo-engine-bin-macos-arm64-metal.tar.gz) | macOS arm64, Apple Silicon Metal (M1, M2, M3, M4) и NEON CPU | 1,37 МБ (1 372 369 Б) | `78a7e72b8d37ddac41078cfe3a314a00eec023cc141a7704e8ea644afe332558` |
| [cuckoo-engine-bin-linux-x86_64-cpu.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.1.1/cuckoo-engine-bin-linux-x86_64-cpu.tar.gz) | Linux x86_64 CPU (AVX-512 VNNI, AVX2, базовый скалярный путь) | 1,35 МБ (1 350 162 Б) | `2000924d120a38738a20602e871e93fa3cb6c035db985e88f5169578b28c722f` |

Каждый архив распаковывается в автономную структуру SDK:

```text
cuckoo_sdk/
  bin/                  # cuckoo_asr, cuckoo_llm, cuckoo_bench
  lib/                  # libsph_shared.so (или .dylib) и pkgconfig/libsph.pc
  include/sph/          # 6 замороженных заголовков C11 ABI
  python/               # cuckoo_engine.py (обёртка на ctypes + NumPy)
  LICENSE
  SHA256SUMS.txt
```

## Быстрый старт

### 1. Скачивание, проверка хеша и распаковка

```bash
# Пример для Linux x86_64 CUDA 12.6 (для macOS Metal или Linux CPU подставьте свой архив)
curl -fsSL -O https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.1.1/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz
echo "60e749d98e40d4e92323285586f89a0823211655cdfc4cdbb1ab53be9bbc0fc1  cuckoo-engine-bin-linux-x86_64-cuda.tar.gz" | sha256sum -c -

mkdir -p ./cuckoo_sdk
tar -xzf cuckoo-engine-bin-linux-x86_64-cuda.tar.gz --strip-components=1 -C ./cuckoo_sdk

# Автономная проверка констант C11 ABI без GPU
python3 -B -O ./cuckoo_sdk/python/cuckoo_engine.py \
  --verify-abi-headers ./cuckoo_sdk/include/sph/sph_format.h
```

### 2. Пакетное распознавание речи (CLI и Python)

```bash
# Загрузка Cohere Transcribe 2.0 Nano (288 МБ)
huggingface-cli download Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo \
  cohere_transcribe_2_nano_cuckoo.sph --local-dir ./weights

# Расшифровка одного файла из консоли
./cuckoo_sdk/bin/cuckoo_asr \
  --model ./weights/cohere_transcribe_2_nano_cuckoo.sph \
  --audio sample_16k.wav --backend auto

# Пакетный запуск на нескольких записях из Python с возвратом top-4 лог-вероятностей
export CUCKOO_LIB_PATH="$PWD/cuckoo_sdk/lib/libsph_shared.so"
python3 examples/asr_batch_quickstart.py \
  --model ./weights/cohere_transcribe_2_nano_cuckoo.sph \
  --audio clip1.wav clip2.wav --backend auto --language en --topk 4
```

### 3. Гибридные рассуждающие LLM (CLI)

```bash
huggingface-cli download Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo \
  qwen35-9b-cuckoo-v4-sgne-s4.sph tokenizer.json --local-dir ./weights_9b

./cuckoo_sdk/bin/cuckoo_llm \
  --model ./weights_9b/qwen35-9b-cuckoo-v4-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --backend auto --kv-codec fp16 --mode thinking \
  --prompt "Вычисли 17 * 23 и кратко поясни шаги."
```

### 4. Подключение из C11 или Docker

```bash
# Сборка и запуск минимальной C11-проверки с библиотекой libsph_shared
SDK="$PWD/cuckoo_sdk"
cc -std=c11 -I"$SDK/include" examples/c11_abi_smoke.c \
  -L"$SDK/lib" -Wl,-rpath,"$SDK/lib" -lsph_shared -o c11_abi_smoke
./c11_abi_smoke

# Лёгкий контейнер CUDA 12.6 (собирается примерно за 15 секунд без nvcc и PyTorch)
docker build -f examples/Dockerfile.cuda126 -t cuckoo-runtime:v0.1.0 .
```

## Проверенные бенчмарки

### Пакетный ASR на NVIDIA Tesla T4 (5 полных наборов Open ASR Leaderboard)

| Набор | Cohere 2.0 WER (%) | Cohere 2.0 Скорость (x RT) | Cohere Nano WER (%) | Cohere Nano Скорость (x RT) |
| :--- | :---: | :---: | :---: | :---: |
| Earnings22 Chunked | 4,26 | 91,6 | 5,08 | 175,4 |
| VoxPopuli | 1,34 | 93,8 | 1,60 | 176,2 |
| VoiceCodeBench | 6,71 | 93,7 | 7,38 | 177,5 |
| URGENT 2024 | 6,95 | 95,1 | 8,80 | 177,6 |
| Monsoon EN-IN | 2,73 | 98,1 | 2,86 | 179,1 |
| **Суммарно (17,0 ч)** | **4,40** | **95,0** | **5,14** | **177,6** |

*Замеры на одной карте NVIDIA Tesla T4 (16 ГБ) на всех 4 371 клипах (17,0 часов аудио) в пакетном режиме GPU с 0 обрывов. На контрольном наборе Golden-28 пакетный режим совпадает с одиночным на 28/28 записях (отличие по символам к 16-битному эталону 0,06% для Cohere 2.0). Исходный отчёт: [`benchmarks/cohere_open_asr_t4_batched.json`](benchmarks/cohere_open_asr_t4_batched.json).*

### Сводка по распознаванию речи (Tesla T4 и Apple M1 Max)

| Модель | Размер (ГБ) | Режим | Tesla T4 (x RT) | Apple M1 Max (x RT) |
| :--- | :---: | :--- | :---: | :---: |
| Cohere Transcribe 2.0 (2,15B) | 1,15 | Пакетный GPU | 95,0 | 46,7 |
| Cohere Transcribe 2.0 Nano (456M) | 0,29 | Пакетный GPU | 177,6 | 143,5 |
| Whisper Large v3 (1,55B) | 0,90 | Одиночный клип | 10,5 | 8,0 |
| GigaAM-v4 Zapformer-RNNT | 0,25 | Пакетный Metal | Н/Д | 151,1 |

*Скорость Cohere на T4 приведена суммарно по 5 наборам; Whisper на T4 измерен на записи 4,17 с (в 7,9 раза быстрее строгого FP32; [`benchmarks/t4_5model_turbo_report.json`](benchmarks/t4_5model_turbo_report.json)). Показатели Apple M1 Max сняты на MacBook Pro с 32 ГБ памяти на релизной сборке `cuckoo-engine-bin-macos-arm64-metal.tar.gz`.*

### Скорость гибридных рассуждающих LLM (Tesla T4 и Apple M1 Max)

| Модель | Размер (ГБ) | Режим | T4 Префилл (ток/с) | T4 Декод (ток/с) | M1 Max Префилл (ток/с) | M1 Max Декод (ток/с) |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| Qwen3.5-4B | 2,55 | Базовый шаг | 913,5 | 41,3 | 339,4 | 53,0 |
| Qwen3.5-4B | 2,55 | С ускорителем MTP K=1 | 840,0 | 49,5 | 318,1 | 62,4 |
| Qwen3.5-9B SGNE-S4 | 5,05 | Базовый шаг | 648,9 | 25,8 | 198,0 | 34,3 |
| Qwen3.5-9B SGNE-S4 | 5,05 | С ускорителем MTP K=1 | 600,9 | 28,1 | 185,5 | 38,3 |

*Префилл на контексте 512 токенов и генерация 128 токенов с точным побитовым совпадением 128/128 против строгого FP32. Потребление видеопамяти составляет 2,7 – 2,8 ГБ для Qwen3.5-4B и 5,2 – 5,3 ГБ для Qwen3.5-9B. Исходные отчёты: [`benchmarks/t4_5model_turbo_report.json`](benchmarks/t4_5model_turbo_report.json) и [`benchmarks/mac_metal_llm_report.json`](benchmarks/mac_metal_llm_report.json).*

## Верификация и сертификация санитайзерами

- **Санитайзеры NVIDIA CUDA 12.6 (`b117772`):** проверка `compute-sanitizer` на Tesla T4 завершилась с результатом 0 ошибок в memcheck, 0 ошибок в synccheck и 0 предупреждений в racecheck ([`benchmarks/cuda126_certification_b117772.json`](benchmarks/cuda126_certification_b117772.json)).
- **Автономная проверка репозитория:** команда `python3 -O verification/verify_repo_integrity.py` сверяет все контрольные суммы в `SHA256SUMS.txt`, проверяет совпадение констант C11 ABI в `python/cuckoo_engine.py`, отсутствие приватных исходников и бинарей в git, а также наличие лицензионной оговорки.

## Дорожная карта

- **`v0.1.0` (текущая, Public Beta):** готовые архивы для Linux CUDA 12.6, macOS Apple Metal и Linux CPU; поддержка Cohere Transcribe 2.0 (2,15B и Nano), Whisper Large v3, GigaAM-v4 и Qwen3.5 (4B и 9B); замороженный C11 ABI `v1.5` и пакетный ASR с возвратом top-k лог-вероятностей.
- **`v0.2.0`:** встроенная диаризация дикторов (Sortformer v2.1), сборки для Windows x86_64 (CUDA и CPU) и Linux arm64, расширение открытого каталога `.sph`-весов.
- **`v0.3.0`:** непрерывное пакетирование запросов (continuous batching) для LLM внутри процесса, бинарный OpenAI-совместимый HTTP-сервер, мобильные пакеты для iOS и Android.
- **`v1.0.0` (GA):** долгосрочная гарантия стабильности C11 ABI, сквозная мультиплатформенная CI-сертификация и открытый набор тестов совместимости.

## Ограничения

- **Закрытая бинарная поставка:** в публичном репозитории открыты заголовочные файлы C11, Python-обёртка, примеры и отчёты бенчмарков; исходный код внутренних ядер C++/CUDA/Metal остаётся закрытым.
- **Минимальная архитектура GPU:** бинарная сборка CUDA 12.6 поддерживает ускорители NVIDIA от compute capability 7.5 до 9.0 (от Turing до Hopper) и требует драйвер с поддержкой CUDA 12.6; карты поколения Pascal и старше не поддерживаются.
- **Охват платформ в Public Beta:** сборки для Windows, Linux arm64 и мобильных платформ не вошли в `v0.1.0` и запланированы на версии от `v0.2.0` до `v0.3.0`.
- **Пакетный режим для LLM:** плотная упаковка нескольких запросов в `v0.1.0` реализована для речевых моделей; непрерывное пакетирование для LLM запланировано в `v0.3.0`.
- **Нарезка длинного аудио:** энкодер Cohere Transcribe принимает фрагменты до 35 с; более длинные записи нужно предварительно делить по паузам энергии или детектору речи.
- **Некоммерческая лицензия:** использование ограничено личной, учебной и некоммерческой исследовательской оценкой согласно [`LICENSE`](LICENSE).

## Содержимое репозитория

- `include/sph/`: замороженные заголовочные файлы C11 ABI (`sph_format.h`, `sph_reader.h`, `sph_simd.h`, `sph_gpu.h`, `sph_runtime.h`, `sph_moe_kv.h`).
- `python/`: лёгкая обёртка на `ctypes` (`cuckoo_engine.py`) со встроенной проверкой заголовочных файлов.
- `examples/`: готовый пример пакетного ASR, запуск LLM CLI, минимальный тест линковки на C11 и контейнер `Dockerfile.cuda126`.
- `benchmarks/`: исходные JSON-отчёты бенчмарков и проверки санитайзерами.
- `verification/`: автономный скрипт проверки целостности, заголовков и хешей (`verify_repo_integrity.py`).
- `THIRD_PARTY_LICENSES/` и `NOTICE`: тексты уведомлений об исходных открытых моделях.

## Цитирование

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

## Поддержка исследования

Проект развивается как независимое открытое исследование. Поддержка идёт на вычислительные ресурсы и дальнейшую работу по сферическому сжатию, нативным движкам инференса и открытым бенчмаркам.

| Валюта | Сеть | Адрес |
| :--- | :--- | :--- |
| Bitcoin | BTC | `bc1qlaxsrum7fxpml57nsrtkjfkkxl5v3xtj4d0uxe` |
| USDT | TRC20 | `TM8U2EqVaT3tjvG6NyuKTqY4F5qc2A69Sy` |
| Ethereum | ETH | `0x4fFc68f0d55d19Fa5EBd5f6570a41E100aFe4a98` |

## Лицензия и патентное уведомление

Бинарные сборки Cuckoo Runtime, заголовки C11 ABI, Python-обёртка, формат контейнера `.sph` и сферические кодеки распространяются по лицензии **Cuckoo Non-Commercial Research License v1.0** ([`LICENSE`](LICENSE)) исключительно для личных, учебных и некоммерческих исследований. **No patent license is granted for commercial use.** Приоритет защищён патентными заявками РФ (ФИПС) № 2026137954, № 2026137952, № 2026138012, № 2026138010, № 2026138007 и № 2026138397. Уведомления об исходных моделях под лицензией Apache-2.0 приведены в [`NOTICE`](NOTICE) и [`THIRD_PARTY_LICENSES/APACHE-2.0-UPSTREAM.txt`](THIRD_PARTY_LICENSES/APACHE-2.0-UPSTREAM.txt).
