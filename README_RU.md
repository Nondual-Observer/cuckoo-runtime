# Cuckoo Runtime

[![Релиз](https://img.shields.io/badge/Release-v0.2.3-blue.svg)](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.2.3) [![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25509811.svg)](https://doi.org/10.5281/zenodo.25509811) [![C11 ABI](https://img.shields.io/badge/C11%20ABI-v1.7%20(213%20symbols)-brightgreen.svg)](include/sph/sph_runtime.h) [![Платформы](https://img.shields.io/badge/Platforms-CUDA%2013.0%20%7C%20Apple%20Metal%20%7C%20Linux%20CPU-informational.svg)](#загрузки-релиза-v023) [![Лицензия](https://img.shields.io/badge/License-Non--Commercial%20Research%20v1.0-orange.svg)](LICENSE)

**[English README](README.md)** · **[Статья о технологии (RU)](article/ARTICLE_RU.md)** · **[Technology Article (EN)](article/ARTICLE_EN.md)** · **[История изменений](CHANGELOG.md)** · **[Заголовки C11](include/sph/sph_runtime.h)** · **[Python SDK](python/cuckoo_engine.py)** · **[OpenAI HTTP-сервер](python/serve_cuckoo.py)** · **[Бенчмарки](benchmarks/)** · **[Лицензия](LICENSE)**

> **Автор:** И. М. Жук ([ORCID 0009-0003-1670-8388](https://orcid.org/0009-0003-1670-8388))  
> **Архив релизов (Zenodo):** [Concept DOI: 10.5281/zenodo.25509811](https://doi.org/10.5281/zenodo.25509811)  
> **Готовые веса (Hugging Face):** [Cohere Transcribe 2.0 (2,15B)](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) · [Cohere Transcribe 2.0 Nano (456M)](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) · [Whisper Large v3](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) · [Qwen3.5-4B](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) · [Qwen3.5-9B](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) · [Qwen3.8-27B](https://huggingface.co/Nondual-Observer/Qwen3.8-27B-DOT-Cuckoo-v2)  
> **Препринты (Zenodo):** [Сжатие весов и KV: 10.5281/zenodo.24959653](https://doi.org/10.5281/zenodo.24959653) · [Индекс CAT(0) и префилл: 10.5281/zenodo.24959721](https://doi.org/10.5281/zenodo.24959721)  
> **Теория (ТНР):** [Том I: 2612.00140v1](https://hexagonmath.org/2612.00140v1) · [Том II: 2612.00141v1](https://hexagonmath.org/2612.00141v1) · [DOI: 10.5281/zenodo.23481643](https://doi.org/10.5281/zenodo.23481643)  
> **Лицензия:** Cuckoo Non-Commercial Research License v1.0 ([`LICENSE`](LICENSE)). **No patent license is granted for commercial use.**  
> **Патентные заявки РФ (ФИПС):** № 2026137954, № 2026137952, № 2026138012, № 2026138010, № 2026138007, № 2026138397.

**Cuckoo Runtime** объединяет автономный нативный движок и бинарный SDK для запуска моделей распознавания речи (ASR) и гибридных рассуждающих языковых моделей (LLM) в сферическом 4-битном контейнере `.sph`. В поставку входят готовая библиотека `libsph_shared`, консольные утилиты (cuckoo_asr, cuckoo_llm, cuckoo_bench), замороженные заголовочные файлы C11, лёгкая обёртка `python/cuckoo_engine.py` и OpenAI-совместимый HTTP-сервер `python/serve_cuckoo.py` с вызовом инструментов на окне до 262 144 токенов.

## Основные возможности

- **Запуск без тяжёлых ML-фреймворков:** не требуются PyTorch, cuDNN, компилятор `nvcc` или CMake. Архив для Linux x86_64 статически включает CUDA 13.0 Runtime и зависит только от драйвера NVIDIA и базовых системных библиотек (`libc`, `libm`, `libstdc++`).
- **Расчёт на месте без распаковки:** 4-битные сферические веса остаются сжатыми в видеопамяти или общей памяти и декодируются прямо во время матричных операций без создания 16-битных копий. Подробный разбор принципов сжатия, точности и скорости вынесен в [техническую статью](article/ARTICLE_RU.md).
- **OpenAI-совместимый HTTP-сервер и 4-битный KV-кэш на 262K токенов:** автономный сервер `python/serve_cuckoo.py` и пусковой скрипт `scripts/serve_cuckoo.sh` без сторонних веб-фреймворков поддерживают OpenAI-диалоги и завершения, вызов инструментов (`tool_calls`) для кодовых агентов (Pi 1.10.0), кэширование префикса, отмену по разрыву потока и живой паспорт памяти (`/v1/memory`).
- **Непрерывное пакетирование для LLM и пакетный ASR:** в C11 ABI v1.7 (213 экспортируемых символов, замороженный срез `6ccfdc6`) объединены многослотовый пул непрерывного пакетирования GPU для LLM, аддитивные функции эскалации Observer Loop Guard v2.5, плотная упаковка аудиозаписей разной длины, выравнивание слов Cohere 10 мс и исправление SentencePiece byte-fallback (имена функций перечислены в заголовочном файле `include/sph/sph_runtime.h`).
- **Стабильный C11 ABI и сертификация 4/4 санитайзерами:** 213 экспортируемых C11-символов (0 утечек C++) проверяются автономно по заголовочным файлам на всех платформах; сборки CUDA 13.0 и Apple Metal проходят 33 из 33 целей ctest с 0 предупреждений компилятора, 0 Б спиллов регистров, 27 из 27 микробенчмарков `cuckoo_bench` (0 выделений памяти на горячем пути) и полную проверку NVIDIA `compute-sanitizer` по всем 4 инструментам: 0 ошибок в memcheck, synccheck и initcheck, плюс 13 из 13 чистых групп (0 ошибок, 0 предупреждений) в racecheck ([`benchmarks/cuda130_certification_v023.json`](benchmarks/cuda130_certification_v023.json)).

## Спецификации рантайма и сравнение со стандартными стеками

| Характеристика | Спецификация Cuckoo Runtime v0.2.3 |
| :--- | :--- |
| Контейнер моделей | Единый файл `.sph` (v3/v4) со встроенным оглавлением и проверкой SHA-256; внешние калибровочные датасеты не используются |
| Формат точности весов и вентилей | Смешанные сферические профили (`B-C-H`, 4,6 – 5,1 bpw в сумме): 4-битные сферические базовые веса, 8-битные критические проекции, 4/6/8-битные эмбеддинги и голова, 32-битные рекуррентные вентили (GatedDeltaNet) |
| Сжатие длинного контекста | 4-битный сферический KV-кэш до 262 144 токенов (8,59 -> 3,09 ГБ на 4B/9B, экономия 5,50 ГБ видеопамяти) или плотный FP16 |
| Режимы расчёта и спекуляции | Регистровые ядра CUDA Roofline Recovery (DeltaNet WY <= 32 768 Б SMEM, 0 Б спиллов), ядра Apple Metal и SIMD ARM64/x86_64, встроенный драфт MTP K=1/K=2 |
| Аппаратные бэкенды | NVIDIA CUDA 13.0 (sm_75 до sm_90: T4, RTX 30/40, L4, A100, H100, H200), Apple Metal (M1 – M4), CPU (AVX-512 VNNI / AVX2 / NEON) |
| Программные интерфейсы | C11 ABI v1.7 (213 символов), обёртка Python (`ctypes`), CLI (`cuckoo_asr`, `cuckoo_llm`, `cuckoo_bench`), OpenAI HTTP-сервер |
| Зависимости и размер SDK | Без зависимостей от PyTorch, cuDNN, вызовов cuBLAS на горячем пути и компиляторов; размер бинарного архива ~1,6 – 19 МБ |

| Свойство | Типовой локальный движок (GGUF / 4-bit) | Серверный фреймворк (PyTorch / CUDA) | **Cuckoo Runtime (SPH v0.2.3)** |
| :--- | :--- | :--- | :--- |
| Внешние библиотеки на инференсе | C++ / GGML, ручная сборка под бэкенд | PyTorch, cuDNN, CUDA Toolkit | Готовый SDK без PyTorch и cuDNN |
| Сжатие длинного KV-кэша на 262K | Обычно FP16 или Q8 по запросу | Внешнее квантование, тяжёлый старт | Штатный 4-битный сферический KV (3,09 ГБ) |
| Калибровка весов | Часто imatrix или внешние тексты | Внешние датасеты или QAT | Без внешних корпусов и без дообучения |
| Прямой расчёт и вызов инструментов | Раздельные бинарники или обёртки | Отдельный Python-стек агента | Встроенный `serve_cuckoo.py` с `tool_calls` |

## Поддерживаемые семейства моделей

| Семейство | Модель | Схема точности (`B-C-H`) | Размер (ГБ) | Встроенный токенизатор | Бэкенды | Веса |
| :--- | :--- | :--- | :---: | :---: | :--- | :--- |
| ASR (FastConformer) | Cohere Transcribe 2.0 (2,15B) | Cuckoo 4-8s-4 (4.6 bpw) | 1,15 | Да | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-DOT-Cuckoo) |
| ASR (FastConformer) | Cohere Transcribe 2.0 Nano (456M) | Cuckoo 4-8-8 (5.1 bpw) | 0,29 | Да | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Cohere-Transcribe-2.0-Nano-DOT-Cuckoo) |
| ASR (Encoder-Decoder) | Whisper Large v3 (1,55B) | Cuckoo 4-8-8 (5.0 bpw) | 0,90 | Да | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Whisper-Large-v3-DOT-Cuckoo) |
| ASR (Conformer-RNNT) | GigaAM-v4 Zapformer-RNNT | Сферический профиль (в плане) | 0,25 | Да | Metal, CUDA, CPU | Планируется |
| LLM (гибридная) | Qwen3.5-4B | Cuckoo 4-8-4 (4.7 bpw) | 2,55 | Внешний JSON | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-4B-DOT-Cuckoo-CPU) |
| LLM (гибридная) | Qwen3.5-9B SGNE-S4 | Cuckoo 4-8-6 (4.9 bpw) | 5,61 (v2.1) / 6,97 (v4) | Внешний JSON | CUDA, Metal, CPU | [Hugging Face](https://huggingface.co/Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo) |

*Все речевые `.sph`-контейнеры содержат токенизатор и паспорт модели внутри одного файла. Для языковых моделей Qwen3.5 рядом передаётся стандартный `tokenizer.json`. Теги схемы заданы в формате B-C-H (X.X bpw): базовый блок (B), критические проекции (C), эмбеддинги и выходная голова (H) и честная суммарная битность на вес (точные значения: 4,59 / 5,06 / 5,02 / 4,71 / 4,88 bpw).*

## Загрузки релиза (v0.2.3)

Готовые архивы опубликованы в [GitHub Release v0.2.3](https://github.com/Nondual-Observer/cuckoo-runtime/releases/tag/v0.2.3) (замороженный срез `6ccfdc6`, C11 ABI v1.7, 213 экспортируемых символов). Бинарные файлы не хранятся в истории git.

| Архив | Платформа и архитектура | Точный размер | SHA-256 |
| :--- | :--- | ---: | :--- |
| [cuckoo-engine-bin-linux-x86_64-cuda.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.3/cuckoo-engine-bin-linux-x86_64-cuda.tar.gz) | Linux x86_64, CUDA 13.0 static (sm_75, sm_80, sm_86, sm_89, sm_90: T4, A100, RTX 30/40, L4, H100, H200) | 33,00 МБ (32 997 376 Б) | `2220fb050e466f4ebfc1214799458daa9bd6b4a80b94d1af9d469e744f17c416` |
| [cuckoo-engine-bin-macos-arm64-metal.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.3/cuckoo-engine-bin-macos-arm64-metal.tar.gz) | macOS arm64, Apple Silicon Metal (M1, M2, M3, M4) и NEON CPU | 1,62 МБ (1 615 090 Б) | `5cfd204e72467f1a56599830b8bb758d53396dd0e04da5797a17b9f1b1df5400` |
| [cuckoo-engine-bin-linux-x86_64-cpu.tar.gz](https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.3/cuckoo-engine-bin-linux-x86_64-cpu.tar.gz) | Linux x86_64 CPU (AVX-512 VNNI, AVX2, базовый скалярный путь) | 1,46 МБ (1 464 237 Б) | `0e974ac60074b827dae73b6e7e0115cc5221338a75bab0af5b44dcb20c2757bb` |

Каждый архив распаковывается в автономную структуру SDK:

```text
cuckoo_sdk/
  bin/                  # cuckoo_asr, cuckoo_llm, cuckoo_bench
  lib/                  # libsph_shared.so (или .dylib) и pkgconfig/libsph.pc
  include/sph/          # 6 замороженных заголовков C11 ABI
  python/               # cuckoo_engine.py + serve_cuckoo.py (OpenAI HTTP-сервер)
  LICENSE
  SHA256SUMS.txt
```

## Быстрый старт

### 1. Скачивание, проверка хеша и распаковка

```bash
# Пример для macOS arm64 Apple Silicon Metal (для Linux CUDA или Linux CPU подставьте свой архив)
curl -fsSL -O https://github.com/Nondual-Observer/cuckoo-runtime/releases/download/v0.2.3/cuckoo-engine-bin-macos-arm64-metal.tar.gz
echo "5cfd204e72467f1a56599830b8bb758d53396dd0e04da5797a17b9f1b1df5400  cuckoo-engine-bin-macos-arm64-metal.tar.gz" | shasum -a 256 -c -

mkdir -p ./cuckoo_sdk
tar -xzf cuckoo-engine-bin-macos-arm64-metal.tar.gz --strip-components=1 -C ./cuckoo_sdk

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

### 3. Гибридные рассуждающие LLM и OpenAI HTTP-сервер

```bash
huggingface-cli download Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo \
  qwen35-9b-cuckoo-v4-sgne-s4.sph tokenizer.json --local-dir ./weights_9b

# Прямой запуск из командной строки
./cuckoo_sdk/bin/cuckoo_llm \
  --model ./weights_9b/qwen35-9b-cuckoo-v4-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --backend auto --kv-codec fp16 --mode thinking \
  --prompt "Вычисли 17 * 23 и кратко поясни шаги."

# OpenAI-совместимый HTTP-сервер на окне 262 144 токена с 4-битным сферическим KV-кэшем
python3 ./cuckoo_sdk/python/serve_cuckoo.py \
  --model ./weights_9b/qwen35-9b-cuckoo-v4-sgne-s4.sph \
  --tokenizer ./weights_9b/tokenizer.json \
  --lib ./cuckoo_sdk/lib/libsph_shared.so \
  --kv-codec turbo --max-seq 262144 --port 8080

# Либо через единый пусковой скрипт (скачивает SDK и модель, сверяет SHA-256)
CUCKOO_MODEL=Nondual-Observer/Qwen3.5-9B-DOT-Cuckoo \
CUCKOO_SERVE_ONLY=1 bash scripts/serve_cuckoo.sh
```

### 4. Подключение из C11 или Docker

```bash
# Сборка и запуск минимальной C11-проверки с библиотекой libsph_shared
SDK="$PWD/cuckoo_sdk"
cc -std=c11 -I"$SDK/include" examples/c11_abi_smoke.c \
  -L"$SDK/lib" -Wl,-rpath,"$SDK/lib" -lsph_shared -o c11_abi_smoke
./c11_abi_smoke

# Лёгкий контейнер CUDA 13.0 (собирается примерно за 15 секунд без nvcc и PyTorch)
docker build -f examples/Dockerfile.cuda130 -t cuckoo-runtime:v0.2.3 .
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
| **Среднее по 5 наборам (17,0 ч)** | **4,40** | **95,0** | **5,14** | **177,6** |

*Замеры на одной карте NVIDIA Tesla T4 (16 ГБ) на всех 4 371 клипах (17,0 часов аудио) в пакетном режиме GPU с 0 обрывов (в Monsoon EN-IN зафиксировано 4 срабатывания защиты от повторов без обрывов). По 5 наборам приведён макро-WER (взвешенный по словам WER равен 4,36% для Cohere 2.0 и 4,96% для Nano). На контрольном наборе Golden-28 пакетный режим совпадает с одиночным на 28/28 записях (отличие по символам к 16-битному эталону 0,06% для Cohere 2.0). Исходный отчёт: [`benchmarks/cohere_open_asr_t4_batched.json`](benchmarks/cohere_open_asr_t4_batched.json).*

### Сводка по распознаванию речи на NVIDIA Tesla T4

| Модель | Размер (ГБ) | Режим | Tesla T4 (x RT) | Примечание по замерам |
| :--- | :---: | :--- | :---: | :--- |
| Cohere Transcribe 2.0 (2,15B) | 1,15 | Пакетный GPU | 95,0 | 5 полных наборов Open ASR (17,0 ч) |
| Cohere Transcribe 2.0 Nano (456M) | 0,29 | Пакетный GPU | 177,6 | 5 полных наборов Open ASR (17,0 ч) |
| Whisper Large v3 (1,55B) | 0,90 | Одиночный клип (полные 30 с) | 4,61 | Запись 25,05 с, паритет EXACT_IDS к FP32 |
| Whisper Large v3 (1,55B) | 0,90 | Короткий клип (с отсечением тишины Pi_0) | 10,45 | Запись 4,17 с (без Pi_0 на полных 30 с = 1,59x) |

*Скорости Cohere и Whisper на Tesla T4 подтверждены сырыми логами в [cohere_open_asr_t4_batched.json](benchmarks/cohere_open_asr_t4_batched.json) и [t4_5model_turbo_report.json](benchmarks/t4_5model_turbo_report.json). На коротком клипе 4,17 с в Whisper переход от строгого FP32 на полных 30 с (1,32x) к ускоренному пути с отсечением 30-секундного паддинга (Pi_0 FULL) даёт 10,45x с пометкой DIFF(18 vs 18), тогда как полный 30-секундный проход без обрезки тишины даёт 1,59x (4,17 с) и 4,61x (25,05 с) при побитовом совпадении токенов.*

### Скорость гибридных рассуждающих LLM (v0.2.3: Tesla T4, Apple M1 Max Metal и ARM64 CPU 8T)

#### NVIDIA Tesla T4 (16 ГБ видеопамяти, CUDA 13.0, шина 320 ГБ/с)

| Модель и схема (`B-C-H`) | Размер (ГБ) | Режим | Префилл 512 (ток/с) | Префилл 4K WY (ток/с) | Декод (ток/с) | Эфф. ПС (ГБ/с) |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2,55 | Базовый шаг (M=1) | 1 296,7 | 1 053,9 | **58,29** | 148,6 |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2,55 | MTP K=1 (tau=1,88) | 1 132,3 | 1 053,0 | **83,94** | 214,0 |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2,55 | MTP K=2 (tau=2,76) | 1 123,4 | 1 053,0 | **91,56** | 233,5 |
| Qwen3.5-4B · `llama.cpp Q4_K_M` | 2,73 | Базовый шаг (без MTP) | 1 608,1 | 1 729,3 | 55,50 | 151,5 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5,61 | Базовый шаг (M=1) | 699,9 | 717,2 | **33,31** | 186,9 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5,61 | MTP K=1 (tau=1,84) | 560,9 | 719,3 | **52,09** | 292,2 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5,61 | MTP K=2 (tau=2,54) | 547,5 | 719,3 | **53,38** | 299,5 |
| Qwen3.5-9B · `llama.cpp Q4_K_M` | 5,67 | Базовый шаг (без MTP) | 1 055,1 | 1 021,2 | 28,62 | 162,3 |

*Замеры сняты на NVIDIA Tesla T4 (CUDA 13.0, срез `6ccfdc6`) на промпте 475 токенов (Префилл 512), длинном промпте 4 195 токенов с компактным DeltaNet WY (<= 32 768 Б SMEM, ускорение в 2,50 раза) и жадной генерации 128 токенов. Эффективная пропускная способность (`Эфф. ПС`) равна объёму контейнера, умноженному на скорость генерации. Паритет: на Qwen3.5-4B режимы M=1 auto1sl, K=1, K=2, K=3 и префилл 4 195 WY совпадают 128/128 побитово со строгим FP32 внутри `.sph`; на Qwen3.5-9B режим M=1 B1 (29,91 ток/с) совпадает 128/128 со строгим FP32, режимы K=1/K=2/K=3 совпадают 128/128 с M=1 auto1sl, а префилл 4 195 WY turbo совпадает 128/128 с WY FP32 (M=1 auto1sl расходится со строгим FP32 на 32-м токене из-за порядка сложения FP16). Отчёт: [`benchmarks/t4_v023_roofline_report.json`](benchmarks/t4_v023_roofline_report.json).*

#### Apple M1 Max (32 ГБ общей памяти: Metal и ARM64 CPU 8T)

| Модель и схема (`B-C-H`) | Размер (ГБ) | Бэкенд и режим | Префилл 512 / 16K (ток/с) | Декод (ток/с) | Эфф. ПС (ГБ/с) |
| :--- | :---: | :--- | :---: | :---: | :---: |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2,55 | Metal проза (strict -> K=1) | 430,8 / 181,1 | 56,2 -> **59,4** | 151,5 |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2,55 | Metal код (strict -> K=2) | 430,8 / 181,1 | 55,1 -> **64,0** | 163,2 |
| Qwen3.5-4B · Cuckoo 4-8-4 (4.7 bpw) | 2,55 | ARM64 CPU 8T (K=0 -> K=2) | 150,8 / н/д | 24,08 -> **29,10** | 74,2 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5,61 | Metal проза (K=0 -> K=1) | н/д / 143,5 | 38,8 -> **41,1** | 230,6 |
| Qwen3.5-9B · Cuckoo 4-8-6 (4.9 bpw) | 5,61 | Metal рассуждение / код (K=1) | н/д / 143,5 | **46,7** / **47,6** | 267,0 |

*Замеры Apple M1 Max Metal и ARM64 CPU 8T перенесены в v0.2.3 (`6ccfdc6`, 33/33 ctest пройдены): 4B Metal на коде (64,0 ток/с) выходит на паритет с `llama.cpp Q4_K_M` (65,4 +/- 5,2 ток/с); префилл 16K ускоряется в 3,30 раза на 4B (54,9 -> 181,1 ток/с) и в 3,01 раза на 9B (47,6 -> 143,5 ток/с); на CPU 8T декод 4B ускоряется в 2,78 раза (10,48 -> 29,10 ток/с), а префилл в 5,29 раза (28,5 -> 150,8 ток/с). Отчёт: [`benchmarks/mac_v023_metal_cpu_report.json`](benchmarks/mac_v023_metal_cpu_report.json).*

### OpenAI HTTP-сервер, вызов инструментов и сферический KV-кэш на 262K

| Модель | Бэкенд | Окно контекста | 4-битный KV-кэш (ГБ) | Мин. видеопамять (ГБ) | Сценарии агента |
| :--- | :--- | :---: | :---: | :---: | :---: |
| Qwen3.5-4B (2,55 ГБ) | Apple Metal (4-bit KV) | 262 144 | 3,09 | 6,05 | 12/12 Pi пройдено |
| Qwen3.5-9B v2.1 (5,61 ГБ) | Apple Metal (4-bit KV) | 262 144 | 3,09 | 8,51 | 12/12 Pi пройдено |
| Qwen3.5-9B v4 (6,97 ГБ) | Tesla T4 CUDA (4-bit KV) | 262 144 | 3,09 | 9,54 – 9,60 | 12/12 Pi + 258 575 NIAH |

*Замеры сняты напрямую по /v1/memory и многошаговым тестам tool calls (чтение, правка, консоль, поиск, параллельные вызовы, восстановление после ошибок и обрыв соединения) на потолке 262 144 токена (16-битный кэш 8,59 ГБ сжимается до 3,09 ГБ, экономия 5,50 ГБ). Диапазон 9,54 – 9,60 ГБ на Tesla T4 объясняется размером рабочего буфера под конкретный сценарий (0,031 ГБ в тесте 260K NIAH и 0,116 ГБ в наборе Pi 12). Исходные отчёты: [live_4b_metal_pi12_report.json](benchmarks/live_4b_metal_pi12_report.json), [live_9b_metal_pi12_report.json](benchmarks/live_9b_metal_pi12_report.json), [live_9b_cuda_t4_pi12_report.json](benchmarks/live_9b_cuda_t4_pi12_report.json) и [live_9b_cuda_t4_260k_report.json](benchmarks/live_9b_cuda_t4_260k_report.json).*

## Верификация и сертификация санитайзерами

- **Проверка NVIDIA CUDA 13.0 и Apple Metal (v0.2.3):** тесты ctest проходят 33 из 33 целей на NVIDIA Tesla T4 и 33 из 33 целей на Apple M1 Max с 0 предупреждений компилятора, 0 Б спиллов регистров ptxas, 8 из 8 гейтов D-30, 27 из 27 микробенчмарков `cuckoo_bench` (0 выделений на горячем пути) и чистым проходом всех 4 санитайзеров NVIDIA `compute-sanitizer`: 0 ошибок в memcheck, synccheck и initcheck, плюс 13 из 13 чистых групп (0 ошибок, 0 предупреждений) в racecheck ([`benchmarks/cuda130_certification_v023.json`](benchmarks/cuda130_certification_v023.json)).
- **Автономная проверка репозитория:** команда `python3 -O verification/verify_repo_integrity.py` сверяет все контрольные суммы в `SHA256SUMS.txt`, проверяет совпадение констант C11 ABI в `python/cuckoo_engine.py`, отсутствие приватных исходников и бинарей в git, а также наличие лицензионной оговорки.

## Дорожная карта

- **v0.1.0 и v0.1.1 (Public Beta):** готовые архивы для Linux CUDA 12.6, macOS Apple Metal и Linux CPU; поддержка Cohere Transcribe 2.0 (2,15B и Nano), Whisper Large v3, GigaAM-v4 и Qwen3.5; замороженный C11 ABI v1.5, архивация Zenodo DOI и пакетный ASR.
- **v0.2.0:** непрерывное пакетирование запросов для LLM (C11 ABI v1.6, 210 символов), OpenAI-совместимый HTTP-сервер `serve_cuckoo.py` и пусковой скрипт `scripts/serve_cuckoo.sh` без сторонних веб-фреймворков с поддержкой инструментов на окне до 262 144 токенов и 4-битным сферическим KV-кэшем, выравнивание Cohere 10 мс.
- **v0.2.3 (текущая):** возврат CUDA Roofline (отказ от cuBLAS на горячем пути, 0 Б спиллов, компактный DeltaNet WY <= 32 768 Б SMEM), базовый шаг декода на Tesla T4 быстрее `llama.cpp Q4_K_M` на обеих моделях Qwen3.5-4B (58,29 ток/с; 91,56 ток/с с K=2) и Qwen3.5-9B (33,31 ток/с; 53,38 ток/с с K=2), ускорение Apple Metal и ARM64 CPU 8T, аддитивный C11 ABI v1.7 (213 символов) с хуками Loop Guard v2.5, исправление SentencePiece byte-fallback и полная 4/4 сертификация `compute-sanitizer`.
- **v0.3.0:** встроенная диаризация дикторов (Sortformer v2.1), сборки для Windows x86_64 (CUDA и CPU), Linux arm64 и мобильные пакеты для iOS и Android.
- **v1.0.0 (GA):** долгосрочная гарантия стабильности C11 ABI, сквозная мультиплатформенная CI-сертификация и открытый набор тестов совместимости.

## Ограничения

- **Закрытая бинарная поставка:** в публичном репозитории открыты заголовочные файлы C11, Python-обёртка, HTTP-сервер, пусковые скрипты, примеры и отчёты бенчмарков; исходный код внутренних ядер C++/CUDA/Metal остаётся закрытым.
- **Минимальная архитектура GPU:** бинарная сборка CUDA 13.0 поддерживает ускорители NVIDIA от compute capability 7.5 до 9.0 (от Turing до Hopper) с совместимым драйвером NVIDIA (проверено на драйвере 580.82.07); карты поколения Pascal и старше не поддерживаются.
- **Охват платформ:** сборки для Windows, Linux arm64 и мобильных платформ запланированы на v0.3.0.
- **Один контейнер на процесс сервера:** `serve_cuckoo.py` обслуживает одну загруженную `.sph`-модель в HTTP-процессе, используя непрерывное пакетирование v1.6 либо последовательный префикс-кэш в зависимости от бэкенда и окна KV.
- **Нарезка длинного аудио:** энкодер Cohere Transcribe принимает фрагменты до 35 с; более длинные записи нужно предварительно делить по паузам энергии или детектору речи.
- **Некоммерческая лицензия:** использование ограничено личной, учебной и некоммерческой исследовательской оценкой согласно [`LICENSE`](LICENSE).

## Содержимое репозитория

- `article/`: разбор технологии сферического сжатия, точности и скорости ([ARTICLE_RU.md](article/ARTICLE_RU.md), [ARTICLE_EN.md](article/ARTICLE_EN.md)).
- `include/sph/`: замороженные заголовочные файлы C11 ABI (`sph_format.h`, `sph_reader.h`, `sph_simd.h`, `sph_gpu.h`, `sph_runtime.h`, `sph_moe_kv.h`).
- `python/`: лёгкая обёртка на `ctypes` (`cuckoo_engine.py`) и OpenAI-совместимый HTTP-сервер (`serve_cuckoo.py`).
- `scripts/`: пусковой скрипт `serve_cuckoo.sh` с проверкой SHA-256 и выдачей паспорта памяти.
- `examples/`: готовый пример пакетного ASR, запуск LLM CLI, минимальный тест линковки на C11 и контейнер `Dockerfile.cuda130`.
- `benchmarks/`: исходные JSON-отчёты бенчмарков и проверки санитайзерами.
- `verification/`: автономный скрипт проверки целостности, заголовков и хешей (`verify_repo_integrity.py`).
- `THIRD_PARTY_LICENSES/` и `NOTICE`: тексты уведомлений об исходных открытых моделях.

## Цитирование

```bibtex
@software{zhuk2026cuckooruntime,
  author       = {Zhuk, Igor M.},
  title        = {Cuckoo Runtime: Native C11/CUDA/Metal/CPU Inference Runtime for Spherical-Compressed ASR and Reasoning Models},
  version      = {0.2.3},
  year         = {2026},
  publisher    = {Zenodo},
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
