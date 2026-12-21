# Prompt Log

# Planing

| Date & Time | Entry |
|---|---|
| 2026-12-21 | Art is planned to be big (up to 360x360, "a lot of it"). Animations (brushing teeth etc.) are stored on the SD card, loaded into PSRAM, then displayed. Core idle sprite should stay in flash as fallback. |
| 2026-12-21 | Graphics library: LovyanGFX. It supports the ST77916 QSPI display (`Panel_ST77916`, needs `#define LGFX_USE_QSPI`). Its init sequence was made for a Guition board, might need the Waveshare init commands. |

# Code Formatting

| Date & Time | Entry |
|---|---|
| 2026-12-21 | From the user's state-machine (C++) project: 4 space indent, `public:`/`private:` indented inside the class and members indented again, `#pragma once`, namespaces, PascalCase classes, camelCase methods/variables, one class per file, own exception classes in an `exceptions/` folder, 3 empty lines between include block and code. |
| 2026-12-21 | From the user's Java frameworks: section headers like `// \|----- register methods -----\|`, 3 empty lines between sections. |

# Important Info

| Date & Time | Entry |
|---|---|
| 2026-12-21 | Big sprites (up to 360x360) are important to the user. Don't push them towards small pixel art. |
| 2026-12-21 | The user doesn't read Japanese (LovyanGFX examples are in Japanese), so English resources/translations are needed. |


# Other important stuff

| Date & Time | Entry |
|---|---|
| 2026-12-21 | Waveshare SD example calls `SD_MMC.begin("/sdcard", true, true)`, the last `true` formats the card on mount failure. Format the 64GB card as FAT32 and set it to `false`. |

# Prompt Log

| Date & Time | Prompt | Changes |
|---|---|---|
| 2026-12-21 | Translate LovyanGFX "1_simple_use" example to English, find English docs, re-check all files. | Added `docu/information-resources/lovyangfx-1_simple_use-english.ino`, added English LovyanGFX links to `information-resources.md`, filled this log. |
