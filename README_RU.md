# Cuckoo Engine v3.0.0 (`libsph`)

[![Release](https://img.shields.io/badge/Release-v3.0.0-blue.svg)](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v3.0.0) [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25509811.svg)](https://doi.org/10.5281/zenodo.25509811) [![C11 ABI](https://img.shields.io/badge/C11%20ABI-213%20symbols-brightgreen.svg)](include/sph/sph_runtime.h) [![Platforms](https://img.shields.io/badge/Platforms-CUDA%2012.4%20%7C%20Metal%20%7C%20Linux%20CPU%20%7C%20Windows%20x64-informational.svg)](#загрузки-релиза-v300) [![License](https://img.shields.io/badge/License-Non--Commercial%20Research%20v1.0-orange.svg)](LICENSE)

**[English README](README.md)** · **[Отчёт Qwen4 (RU)](article/QWEN4_35B_A3B_RU.md)** · **[Qwen4 Report (EN)](article/QWEN4_35B_A3B_EN.md)** · **[Формат SPH](docs/SPH_UNIFIED_FORMAT.md)** · **[Память MoE](docs/MEMORY_TIERS_AND_MOE.md)** · **[Архитектура](docs/ENGINE_V3_ARCHITECTURE.md)** · **[Миграция v1/v2 → v3](docs/MIGRATION_V1_V2_TO_V3.md)** · **[Changelog](CHANGELOG.md)**

> **Автор:** Игорь М. Жук ([ORCID 0009-0003-1670-8388](https://orcid.org/0009-0003-1670-8388))  
> **Архив ПО (Zenodo):** [Concept DOI: 10.5281/zenodo.25509811](https://doi.org/10.5281/zenodo.25509811)  
> **Готовые модели (Hugging Face):** [Qwen3.5-9B](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) · [Qwen3.5-4B](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) · [Qwen3.8-27B](https://huggingface.co/Nondual-Observer/Qwen3.8-27B-DOT-Cuckoo-v2) · [Whisper Large v3](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) · [Cohere Transcribe 2.0](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) · [Cohere Nano](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) · [Коллекция](https://huggingface.co/collections/Nondual-Observer/dot-cuckoo-data-free-4-bit-models-6b1d06c171bfb89b06c3bdc4)  
> **Лицензия:** Cuckoo Non-Commercial Research License v1.0 (`LICENSE`). **No patent license is granted for commercial use.**  
> **Заявки ФИПС РФ:** № 2026137954, № 2026137952, № 2026138012, № 2026138010, № 2026138007, № 2026138397.

**Cuckoo Engine v3.0.0** (не связан с Cuckoo Sandbox) это самостоятельный нативный движок инференса и бинарный SDK для формата `.sph`: аппаратно-нейтральных однофайловых контейнеров со сферическим и решёточным E8-квантованием без калибровочных датасетов. Одна библиотека (`libsph_shared`) запускает языковые модели, гибридные MoE, мультимодальные сети и распознавание речи без PyTorch, cuDNN и компилятора во время работы.

## Флагманский пример: Qwen4-35B-A3B (Cuckoo 4-8-8, 4.6 bpw)

Модель Qwen4-35B-A3B объединяет 35 млрд основных параметров и экспертов (около 3 млрд активных на токен), таблицу n-грамм PLE на 20 млрд и модуль ускорения MTP на 2 млрд. Вынос 4-битной таблицы PLE на SSD и 4-битный сферический кэш (KV 4-bit) позволяют запускать всю модель на одной карте 24 ГБ или Mac с 32 ГБ памяти:

| Показатель | 16-bit | Unsloth UD-Q4 | Basalt NVFP4 | Cuckoo 4-8-8 (4.6 bpw) |
| :--- | ---: | ---: | ---: | ---: |
| Размер на диске, ГБ | 113,7 | 36,2 | 34,4 | **31,5** |
| Основные веса (GPU), ГБ | ~74,0 | ~24,7 | ~23,0 | **20,1** |
| KLD на `basalt-quality-v2` | 0,0000 | нет данных | 0,0711 | **0,0672** |
| AIME 2026 | нет данных | нет данных | 93,3% | **96,7%** |

*Остальные завершённые тесты Qwen4-35B-A3B (температура 1,0, без штрафа за повторы): GPQA Diamond 86,4% (0 петель), LiveCodeBench v6 73,7% (Hard 61,2%), AllenAI IFBench 42,7% Strict / 52,3% Loose. Скорость строгого декода на v3.0.0: 31,31 ток/с на RTX 4090 (пик 20,4 ГБ), 17,19 ток/с на A40, 5,01 ток/с на Tesla T4 16 ГБ (тир GPU+RAM, 0 чтений с диска); Apple M1 Max Metal в рабочем режиме показывает 42,18 ток/с prefill, 8,41 ток/с декод и 13,71 ток/с с MTP K=3 (70,83% accept). Полный отчёт: [article/QWEN4_35B_A3B_RU.md](article/QWEN4_35B_A3B_RU.md).*

## Быстрый старт за 60 секунд

### Python (`from_pretrained`, автозагрузка рантайма v3.0.0 с проверкой SHA-256)

```bash
pip install git+https://github.com/Nondual-Observer/cuckoo-runtime.git
python3 -c 'from cuckoo_engine import CuckooModel; m = CuckooModel.from_pretrained("Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo"); print(m.transcribe("sample_16k.wav").text)'
```

### 1. Скачивание и распаковка SDK

```bash
# Пример: Linux x86-64 CUDA 12.4 static (или выберите macOS Metal / Linux CPU / Windows x64 ниже)
curl -fsSL -O https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz
mkdir -p ./cuckoo_sdk
tar -xzf cuckoo-engine-bin-linux-x86_64-cuda.tar.gz --strip-components=1 -C ./cuckoo_sdk

# Проверка констант C11 ABI офлайн (GPU не нужен)
python3 -B -O ./cuckoo_sdk/python/cuckoo_engine.py \
  --verify-abi-headers ./cuckoo_sdk/include/sph/sph_format.h
```

### 2. Запуск LLM или OpenAI-совместимого HTTP-сервера

```bash
huggingface-cli download Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo \
  qwen35-9b-cuckoo-v2_1-sgne-s4.sph tokenizer.json --local-dir ./weights_9b

# Консольный запуск
./cuckoo_sdk/bin/cuckoo_llm \
  --model ./weights_9b/qwen35-9b-cuckoo-v2_1-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --backend auto --kv-codec turbo --mode thinking \
  --prompt "Compute 17 * 23 and explain briefly."

# OpenAI-совместимый сервер (Open WebUI, Continue, агенты программирования)
python3 ./cuckoo_sdk/python/serve_cuckoo.py \
  --model ./weights_9b/qwen35-9b-cuckoo-v2_1-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --lib ./cuckoo_sdk/lib/libsph_shared.so \
  --kv-codec turbo --max-seq 262144 --port 8080
```

### 3. Распознавание речи (Whisper и Cohere)

```bash
huggingface-cli download Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo \
  cohere_transcribe_2_nano_cuckoo.sph --local-dir ./weights_asr

./cuckoo_sdk/bin/cuckoo_asr \
  --model ./weights_asr/cohere_transcribe_2_nano_cuckoo.sph \
  --audio sample_16k.wav --backend auto
```

## Способы интеграции

| Интерфейс | Файлы | Назначение |
| :--- | :--- | :--- |
| Готовые CLI | `cuckoo_llm`, `cuckoo_asr`, `cuckoo_bench` | Локальный чат, пакетная транскрипция, JSON-бенчмарки |
| Python SDK и HTTP-сервер | `python/cuckoo_engine.py`, `python/serve_cuckoo.py` | Скрипты без PyTorch, OpenAI API, вызов инструментов, `/v1/memory` |
| Нативный C11 SDK | `libsph_shared` + `include/sph/*.h` (213 символов) | Подключение через CMake или `pkg-config`; пример `examples/consumer_hermes_c11.c` |
| Аппаратные бэкенды | CUDA 12.4 static, Apple Metal, AVX-512/AVX2, NEON | Linux x86-64, macOS arm64, Windows x64 MSVC 2022 |

## Уровни памяти для MoE

Движок автоматически выбирает тир размещения (`--moe-tier auto`) или принимает явное указание. Подробные рецепты: [docs/MEMORY_TIERS_AND_MOE.md](docs/MEMORY_TIERS_AND_MOE.md).

| Тир | Флаг CLI | Где лежат веса | Рекомендуемое железо |
| :--- | :--- | :--- | :--- |
| Full GPU | `--moe-tier full` | Основные веса и все эксперты в VRAM (PLE на SSD) | RTX 4090 / 3090, A40 / A100, Mac 32 – 48 ГБ |
| GPU + RAM | `--moe-tier gpu_ram` | Горячее ядро и слоты в VRAM; остаток в закреплённом ОЗУ | Средние GPU (Tesla T4 проверена; RTX 3060 в очереди) |
| Direct SSD | `--moe-tier ssd` | Ядро в VRAM; капсулы 4 096 Б читаются напрямую с NVMe | Младшие GPU и ноутбуки с быстрым NVMe SSD |

*Во всех режимах таблица n-грамм PLE для Qwen4-35B-A3B остаётся на SSD (0 ГБ VRAM) с горячим кэшем в ОЗУ на 16,5 МБ.*

## Поддерживаемые модели и поколения контейнеров

Все четыре поколения `.sph` (SPH3V30, SPH4CPU, SPH4F64, SPHUNIF) работают без переконвертации. Подробнее: [docs/MIGRATION_V1_V2_TO_V3.md](docs/MIGRATION_V1_V2_TO_V3.md).

| Семейство | Модель | Схема (B-C-H) | Размер, ГБ | Веса |
| :--- | :--- | :--- | ---: | :--- |
| MoE Hybrid LLM | Qwen4-35B-A3B | Cuckoo 4-8-8 (4.6 bpw) | 31,5 (Core 20,1) | Отчёт готов (`article/`) |
| Hybrid Reasoning LLM | Qwen3.8-27B | Cuckoo 4-8-4 (4.9 bpw) | 16,5 | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.8-27B-DOT-Cuckoo-v2) |
| Hybrid Reasoning LLM | Qwen3.5-9B | Cuckoo 4-8-6 (4.9 bpw) | 5,61 / 6,97 | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) |
| Hybrid Reasoning LLM | Qwen3.5-4B | Cuckoo 4-8-4 (4.7 bpw) | 2,55 | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) |
| ASR (FastConformer) | Cohere Transcribe 2.0 (2.15B) | Cuckoo 4-8s-4 (4.6 bpw) | 1,15 | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) |
| ASR (FastConformer) | Cohere Transcribe 2.0 Nano (456M) | Cuckoo 4-8-8 (5.1 bpw) | 0,29 | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) |
| ASR (Encoder-Decoder) | Whisper Large v3 (1.55B) | Cuckoo 4-8-8 (5.0 bpw) | 0,90 | [Hugging Face](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) |

*Контейнеры распознавания речи содержат токенизатор внутри одного файла `.sph`. Для языковых моделей рядом кладётся стандартный `tokenizer.json`. Битность KV-кэша (KV 4-bit или KV FP16) указывается отдельно от схемы весов.*

## Пять особенностей формата `.sph` и ядра v3.0.0

1. **Без калибровочных датасетов и переконвертации:** квантование идёт прямо из 16-битных весов, а один файл `.sph` запускается на CUDA, Metal, Linux и Windows (кэш переупаковки пишется в отдельный `.sphcache`). См. [docs/SPH_UNIFIED_FORMAT.md](docs/SPH_UNIFIED_FORMAT.md).
2. **Защита точных узлов на длинном контексте:** нормы, роутеры и вентили GatedDeltaNet хранятся в 32 битах, а внимание и фаза поворота считают с защитой от дрейфа на окнах до 1 млн токенов.
3. **Точный откат при спекулятивном декодировании:** перед пачкой черновых токенов MTP движок снимает компактный снимок рекуррентного состояния и проигрывает только принятый префикс с побитовым совпадением с одиночным шагом.
4. **Паспорт запуска и защита от петель:** Observer Loop Guard v2.5 читает штатные настройки прямо из контейнера и гасит зацикливания без внешних словарей.
5. **Расширяемость и совпадение между GPU:** эталонный плагин Hermes подключается в 490 строк без правок ядра (`examples/consumer_hermes_c11.c`), а Qwen4-35B-A3B даёт побитово равные токены и логиты на T4, A40 и RTX 4090 (33 шага, `fnv64 = f3aa265d25326926`). См. [docs/ENGINE_V3_ARCHITECTURE.md](docs/ENGINE_V3_ARCHITECTURE.md).

## Сводка проверенных замеров v3.0.0

Полный JSON-отчёт: [`benchmarks/v3_0_0_5platform_verification.json`](benchmarks/v3_0_0_5platform_verification.json).

| Модель | Железо | Prefill, ток/с | Декод M1 / MTP K=3, ток/с |
| :--- | :--- | ---: | ---: |
| Qwen3.5-4B | NVIDIA RTX 4090 | 4 983,13 (4K) | 195,24 / **276,28** |
| Qwen3.5-9B | NVIDIA RTX 4090 | 3 431,57 (4K) | 122,93 / **153,73** |
| Qwen3.5-4B | NVIDIA A40 | 1 982,43 (4K) | 139,43 / **189,55** |
| Qwen3.5-9B | NVIDIA A40 | 1 422,92 (4K) | 89,10 / **99,97** |
| Qwen3.5-4B | Xeon AVX-512 VNNI CPU | 11,80 (512) | 2,50 / 2,48 |
| Qwen4-35B-A3B E8 | Apple M1 Max Metal | 42,18 (512) | 8,41 / **13,71** |

*ASR на Tesla T4 16 ГБ (17,0 ч по 5 сплитам Open ASR): Cohere Transcribe 2.0 достигает 4,40% macro WER на 95,0x RT; Cohere Nano показывает 5,14% macro WER на 177,6x RT.*

## Загрузки релиза (v3.0.0)

Собранные архивы размещены в [GitHub Release v3.0.0](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v3.0.0). Бинарники в историю git не кладутся.

| Архив | Платформа | Размер | SHA-256 |
| :--- | :--- | ---: | :--- |
| [cuckoo-engine-bin-linux-x86_64-cuda.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz) | Linux x86-64 CUDA 12.4 static (sm_75 – sm_90, glibc 2.35) | 35,74 МБ (35 743 054 Б) | `42d12995ab98c6ebf3b78e02f247dda2386c6881ca440717ee227ea8eb740c47` |
| [cuckoo-engine-bin-macos-arm64-metal.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-macos-arm64-metal.tar.gz) | macOS arm64 Apple Metal (M1 – M4) + NEON CPU | 2,02 МБ (2 024 167 Б) | `ecfb2774e95eaca3aab43766aff48bb1925e96308e28fee505344bae8c9cefeb` |
| [cuckoo-engine-bin-linux-x86_64-cpu.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-linux-x86_64-cpu.tar.gz) | Linux x86-64 CPU (glibc 2.35, AVX-512 / AVX2 / scalar) | 1,84 МБ (1 838 786 Б) | `7480b5479ee7aa64618ec50bc67885cad35d9745a4064e638d5003dc6c4830ec` |
| [cuckoo-engine-bin-windows-x86_64.zip](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v3.0.0/cuckoo-engine-bin-windows-x86_64.zip) | Windows x64 MSVC 2022 CPU (AVX-512 / AVX2 / scalar) | 2,75 МБ (2 745 953 Б) | `239cc886d2ca1c31e8c40a4ab68e831ecfa5192d7b8fb2cdf597d470533828c9` |

## Ограничения, проверка и лицензия

- **Закрытый бинарный SDK:** репозиторий публикует заголовки C11, Python SDK, HTTP-сервер, примеры, документацию и JSON-отчёты; исходники C++/CUDA/Metal остаются закрытыми. Офлайн-проверка целостности: `python3 -O verification/verify_repo_integrity.py`. В движке нет сетевой телеметрии.
- **Статус конвертера:** утилита квантования `.sph` пока не входит в публичный релиз; готовые модели выложены на Hugging Face.
- **Отложенный тест 12 ГБ:** тир `gpu_ram` подтверждён на Tesla T4 16 ГБ, а живой прогон на домашнем ПК с RTX 3060 12 ГБ и 32 ГБ ОЗУ (вместе с двумя санитайзер-пробами, упёршимися в таймаут на A40) запланирован сразу после публикации v3.0.0.
- **Один контейнер на процесс:** `serve_cuckoo.py` обслуживает одну загруженную модель на HTTP-процесс.
- **Некоммерческая лицензия:** только личное, учебное и некоммерческое научное использование по **Cuckoo Non-Commercial Research License v1.0** (`LICENSE`). **No patent license is granted for commercial use.** Заявки ФИПС РФ: 2026137954, 2026137952, 2026138012, 2026138010, 2026138007, 2026138397.
