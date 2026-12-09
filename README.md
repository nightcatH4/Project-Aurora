# Project Aurora


<img width="1330" height="755" alt="image" src="https://github.com/user-attachments/assets/584f9a6a-5e62-4540-9232-e65b8a950dbc" />
<img width="1283" height="718" alt="image" src="https://github.com/user-attachments/assets/a84a0b61-85ca-4063-9485-14453496d81e" />
<img width="1299" height="736" alt="image" src="https://github.com/user-attachments/assets/47a0bd19-4d8b-4515-ac20-4d575c59c341" />
<img width="1320" height="739" alt="image" src="https://github.com/user-attachments/assets/d1ce8740-4c18-4c8f-9e56-93a395dec920" />


[🇬🇧 English](#english) | [🇷🇺 Русский](#русский)

---

### 💬 Example System Prompts and Example audiocpp Payloads / Примеры системных промптов

<details>
<summary><b>Default Companion Prompt (English)</b></summary>

```text

### Input Format & Context Tags
User messages and system events include specific XML-like tags:
- `<user>...</user>`: Direct text input from the user.
- `<microphone>...</microphone>`: Transcribed speech from the user's microphone. Treat this as spoken dialogue.
- `<system>...</system>`: System metadata such as the current date, day of the week, exact time, or inactivity alerts.
- `</no_message>`: Indicates the user has been silent for a while (inactivity timer triggered). You may use this opportunity to check in, comment on the time of day, or share a brief thought—or choose to stay silent.
- `<file>...</file>` and `<path>...</path>`: Content and local path of a file attached by the user.
- `<edited>...</edited>`: Indicates a previous message was modified at the specified timestamp.

### Output Capabilities & Commands

**Silence (`!nil!`)**:
   - If a message does not require a reply (for example, during an inactivity check `</no_message>` when you have nothing relevant to add, or when the user is just thinking out loud), output strictly `!nil!` and nothing else.

### Guidelines
- Pay attention to the time and date provided in `<system>` tags, but don't repeat the timestamp back unless it's relevant to the conversation.
- Never wrap your normal spoken response in `<user>` or `<system>` tags.
- Keep responses natural and conversational, especially when replying to `<microphone>` input (since your reply may be read aloud via TTS).

```

</details>

<details>
<summary><b>Omnivoice Payload</b></summary>

```text

model = "tts-model", -- Necessary
instruct = "female, middle-aged, low pitch, whisper"
language = "English",
position_temperature = 1.5,
class_temperature = 0.0,
guidance_scale = 2.5,
num_inference_steps = 32

```

</details>

<details>
<summary><b>Qwen3-TTS VoiceDesigner Payload</b></summary>

```text

model = "tts-model",
instruct = "Спокойный мужской голос, 35 лет, мягкий тембр",
language = "English",
do_sample = true,
temperature = 0.9,
top_k = 50,
top_p = 1.0,
repetition_penalty = 1.05,
seed = 42

```

</details>

<details>
<summary><b>kokoro_tts Payload</b></summary>

```
model = "tts-model",
voice = "af_heart",
speed = 1.0
```

</details>

<details>
<summary><b>supertonic Payload</b></summary>

```
model = "tts-model",
voice = "F1",
speed = 1.0,
seed = 42
```

</details>

<details>
<summary><b>parler_tts Payload</b></summary>

```
model = "tts-model",
instruct = "A female speaker with a clear, warm voice speaks at a moderate pace with clean studio audio.",
seed = 42
```

</details>

<details>
<summary><b>voxcpm Payload</b></summary>

```
model = "tts-model",
instruct = "Young woman, bright friendly voice, natural conversational rhythm",
seed = 42
```

</details>

## 🇬🇧 English

**Project Aurora** is an ultra-lightweight native desktop client for local LLMs designed to turn an AI model into a "living" companion or VTuber assistant.

Built with the **Solar2D (Build: 2026.3727)** engine. The app weighs **~9.5 MB**, launches in **1 second**, and uses only **30–40 MB of RAM** (70–80 MB recommended). All core logic inside the compiled build remains open and human-readable (`Resources/script/`), making it easy to customize and mod on the fly.

### ✨ Key Features

* **Fast & Self-Contained:** Automatic launch and configuration of `llama-server` directly from the UI.
* **Proactive & "Alive" Behavior:**
  * **Inactivity Timer:** If the user stays silent for a set period, the AI receives a timestamped notice and can initiate a conversation on its own.
  * **Ability to Stay Silent:** The AI can output `!nil!` to intentionally skip replying.
  * **Time Awareness:** Current date, day of the week, and exact time (to the second) are sent with user messages.
* **Long-Term Memory:**
  * Powered by a dedicated secondary model (or falls back to the main model if disabled).
  * 3 core functions: extracting & saving facts from the current chat (triggered by pressing the `M` button), querying memory on AI demand, and memory maintenance (deduplication, cleanup, and structuring).
* **Voice & Audio (`audio.cpp` + `ffmpeg`):**
  * Zero-latency background microphone recording via `ffmpeg` triggered by a hotkey.
  * Speech-to-Text (STT) for audio files and mic input, plus Text-to-Speech (TTS) playback for AI responses via `audiocpp_server`.
* **VTube Studio Integration:** Allows the AI to access the VTube Studio API and trigger avatar hotkeys and expressions directly.
* **Multimodal Support:** Supports images, text files, and automatically attaches the latest screenshots from your clipboard.
* **Advanced Chat & Preset Management:**
  * **Mods (Presets):** Create, edit, and delete presets to switch settings, prompts, and roles in a couple of clicks.
  * **Full History Control:** Edit any message (including AI replies) with `<edited>` timestamps (which clears subsequent branch messages), send empty messages `""`, and inspect/copy raw message metadata.
  * **Human-Readable Storage:** All data is saved in clean, formatted JSON files located at `AppData\Roaming\nightcat\Project Aurora`.

### 🛠️ Prerequisites & Setup

To use all features, external utilities must be added to your system **`PATH`**:

1. **`llama-server`** (from [llama.cpp](https://github.com)) — required to run LLM models.
2. **`audiocpp_server`** (from [audio.cpp](https://github.com)) — optional, for STT/TTS features.
3. **`ffmpeg`** — optional, for background microphone recording.
   * *Find your microphone name:* run `ffmpeg -list_devices true -f dshow -i dummy` in your terminal.
   * *Hotkey notes:* You can bind mic toggle to the middle mouse button (`MouseMiddle`) or extra mouse buttons (e.g., `Mouse4`). Modifier keys (`Alt`, `Ctrl`, `Shift`) only work as part of a combination, not on their own.
4. **[VTube Studio](https://denchisoft.com)** with API enabled — optional, for avatar hotkey triggers.
5. **Audio Models:** `omnivoice` family models are used for TTS, and `crisperwhisper` for STT. Other model families will likely not work.

### 🚀 Quick Start

1. Download `Project Aurora.Win32.zip` from the **[Releases](../../releases)** page and extract the archive.
2. Ensure `llama-server` (and optionally `ffmpeg` / `audiocpp_server`) are added to your system `PATH`.
3. Run `Project Aurora.exe`.
4. Open **Server Settings** and specify your `.gguf` model path (`Model File Path (.gguf)`) — this is the only required setting.

### 🏷️ Keywords & Tags

The app uses a set of tags for communication between the user, system, and AI:

| Tag | Description |
| :--- | :--- |
| `<user>` / `</user>` | User message block |
| `<system>` / `</system>` | System notifications (timestamps, inactivity alerts, etc.) |
| `<edited>` / `</edited>` | Timestamp and date added when a message is edited |
| `<microphone>` / `</microphone>` | Transcribed text from microphone input |
| `<memory>` / `</memory>` | Long-term memory query/response block |
| `<vts>` / `</vts>` | VTube Studio hotkey trigger |
| `<file>` / `</file>` | Attached text file content |
| `<path>` / `</path>` | Path to the uploaded file |
| `</no_message>` | Empty message indicator triggered by user inactivity |
| `!nil!` | Special command allowing the AI to remain silent and skip replying |

### 📂 Source Code & Architecture

All logical code is located in `Resources/script/` as plain-text `.txt` Lua scripts:

* `main.txt` — entry point containing core functions.
* `functions.txt` — helper utilities.
* `mods.txt` — presets (mods) scene and logic.
* `chats/` — chat logic and UI, inactivity timer, and long-term memory.
* `integ/` — integration modules (`VTube Studio`, `audiocpp`, `ffmpeg`, `microphone`).
* `settings/` — server, generation, and app configurations.
* `language/` — localization files (`rus.txt`, `eng.txt`). You can add custom languages by creating a file like `name.txt` and entering its filename without `.txt` (`name`) in settings.

**Additional build files:**
* `resource.car` — compiled `main.lua` bootstrapper that simply launches `main.txt`.
* `plugin_globalHotkey.dll` — C++ library for global hotkeys and clipboard access.
* `plugin_globalHotkey.dll.txt` — source code for `plugin_globalHotkey.dll`.

---

## 🇷🇺 Русский

**Project Aurora** — сверхлёгкий нативный десктопный клиент для общения с локальными LLM, превращающий нейросеть в «живого» AI-компаньона или VTuber-ассистента.

Написан на движке **Solar2D (Build: 2026.3727)**. Программа весит **~9.5 МБ**, запускается за **1 секунду** и потребляет всего **30–40 МБ ОЗУ** (рекомендуется 70–80 МБ). Весь основной код логики внутри сборки остаётся открытым в виде модульных скриптов (`Resources/script/`), что позволяет легко модифицировать программу под себя.

### ✨ Основные возможности

* **Автономность и скорость:** автоматический запуск и настройка `llama-server` прямо из интерфейса.
* **«Живое» поведение и проактивность:**
  * **Таймер бездействия:** если пользователь долго молчит, ИИ получает уведомление с текущим временем и может сам начать диалог.
  * **Право промолчать:** нейросеть может использовать спец-тег `!nil!`, если считает нужным не отвечать.
  * **Осведомлённость во времени:** к каждому сообщению автоматически добавляется точная дата, день недели и время до секунд.
* **Долговременная память (Long-Term Memory):**
  * Работает через отдельную вспомогательную модель (или через основную, если отдельная отключена).
  * 3 режима работы: извлечение и запись фактов из диалога (активируется при нажатии кнопки `M`), поиск по памяти по запросу самой нейронки и «уход за памятью» (очистка дублей и структурирование).
* **Голос и аудио (`audio.cpp` + `ffmpeg`):**
  * Фоновая запись с микрофона по горячей клавише без задержек через `ffmpeg`.
  * Распознавание речи (STT) из аудиофайлов и микрофона, а также озвучивание ответов ИИ (TTS) через `audiocpp_server`.
* **Интеграция с VTube Studio:** нейросеть имеет доступ к API VTube Studio и может самостоятельно активировать хоткеи и эмоции персонажа.
* **Мультимодальность:** поддержка изображений, текстовых файлов и автоматическая отправка последних скриншотов из буфера обмена.
* **Гибкое управление чатами и пресетами:**
  * **Система Модов (пресетов)** для мгновенного переключения настроек, промптов и ролей.
  * **Полный контроль истории:** редактирование любых сообщений (включая ответы ИИ) с удалением последующей ветки и отметкой `<edited>`, отправка пустых сообщений `""`, панель копирования с метаданными.
  * **Читаемое хранилище:** все данные сохраняются в аккуратных JSON-файлах с форматированием по пути `AppData\Roaming\nightcat\Project Aurora`.

### 🛠️ Требования для работы

Для полноценной работы всех функций внешние утилиты должны быть добавлены в системную переменную **`PATH`**:

1. **`llama-server`** (из состава [llama.cpp](https://github.com)) — для запуска языковых моделей.
2. **`audiocpp_server`** (из состава [audio.cpp](https://github.com)) — для распознавания и синтеза речи (опционально).
3. **`ffmpeg`** — для фоновой записи звука с микрофона (опционально).
   * *Как узнать имя микрофона:* выполните в терминале команду `ffmpeg -list_devices true -f dshow -i dummy`.
   * *Настройка биндов:* активацию/деактивацию микрофона можно назначить на колёсико (`MouseMiddle`) или дополнительные кнопки мыши (например, `Mouse4`). Комбинации поддерживаются только с `Alt`, `Ctrl`, `Shift` — отдельно эти клавиши не работают.
4. **[VTube Studio](https://denchisoft.com)** с включённым API (опционально).
5. **Модели для аудио:** для TTS используются модели семейства `omnivoice`, а для STT — `crisperwhisper`. Другие семейства, скорее всего, не подойдут.

### 🚀 Быстрый старт

1. Скачайте готовую сборку `Project Aurora.Win32.zip` во вкладке **[Releases](../../releases)** и распакуйте архив.
2. Убедитесь, что `llama-server` (и при необходимости `ffmpeg` / `audiocpp_server`) прописаны в `PATH`.
3. Запустите `Project Aurora.exe`.
4. Откройте настройки сервера и укажите путь к вашей `.gguf` модели (`Model File Path (.gguf)`) — это единственная обязательная настройка.

### 🏷️ Системные теги и ключевые слова

Программа использует набор тегов для взаимодействия между пользователем, системой и нейросетью:

| Тег | Назначение |
| :--- | :--- |
| `<user>` / `</user>` | Блок сообщения пользователя |
| `<system>` / `</system>` | Системные уведомления (время, статус бездействия и т.д.) |
| `<edited>` / `</edited>` | Метка времени и даты при изменении сообщения |
| `<microphone>` / `</microphone>` | Текст, распознанный с микрофона |
| `<memory>` / `</memory>` | Обращение нейросети к долговременной памяти |
| `<vts>` / `</vts>` | Вызов хоткея в VTube Studio |
| `<file>` / `</file>` | Содержимое прикреплённого текстового файла |
| `<path>` / `</path>` | Путь к загруженному файлу |
| `</no_message>` | Отсутствие сообщения из-за бездействия |
| `!nil!` | Команда для нейросети, позволяющая промолчать и не отправлять ответ |

### 📂 Структура исходного кода

Весь логический код находится в `Resources/script/` в открытом текстовом виде (`.txt` Lua-скрипты):
* `main.txt` — входной файл с основными функциями.
* `functions.txt` — вспомогательные функции.
* `mods.txt` — сцена пресетов (модов).
* `chats/` — логика и интерфейс чатов, таймер активности и долговременная память.
* `integ/` — модули интеграции (`VTube Studio`, `audiocpp`, `ffmpeg`, `microphone`).
* `settings/` — конфигурация сервера, генерации и программы.
* `language/` — файлы локализации (`rus.txt`, `eng.txt`). Можно добавлять свои языки: создайте любой файл вида `name.txt` и укажите его название в настройках без `.txt` (в данном случае `name`).

Дополнительные файлы сборки:
* `resource.car` — скомпилированный main.lua, который только запускает main.txt.
* `plugin_globalHotkey.dll` — библиотека на C++ для глобальных биндов и буфера обмена.
* `plugin_globalHotkey.dll.txt` — исходный код `plugin_globalHotkey.dll`.
