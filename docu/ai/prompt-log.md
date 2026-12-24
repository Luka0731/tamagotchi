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
| 2026-12-21 | No comments in code/config files (user removed them from sketch.yaml). Explanations go in the chat or the docs. |

# Important Info

| Date & Time | Entry |
|---|---|
| 2026-12-21 | Big sprites (up to 360x360) are important to the user. Don't push them towards small pixel art. |
| 2026-12-21 | The user doesn't read Japanese (LovyanGFX examples are in Japanese), so English resources/translations are needed. |


# Other important stuff

| Date & Time | Entry |
|---|---|
| 2026-12-21 | Waveshare SD example calls `SD_MMC.begin("/sdcard", true, true)`, the last `true` formats the card on mount failure. Format the 64GB card as FAT32 and set it to `false`. |
| 2026-12-21 | `waveshare-example.zip` in the repo is the V1 example (PCM5101 audio). The board is V2: official V2 examples + libraries are at https://github.com/waveshareteam/ESP32-S3-Touch-LCD-1.85C (LVGL 9.3.0, ESP32-audioI2S 2.0.0, ES7210, ES8311). LCD reset is on the TCA9554 IO expander (EXIO2), backlight is PWM on GPIO 5. |

# Prompt Log

| Date & Time | Prompt | Changes |
|---|---|---|
| 2026-12-21 | Translate LovyanGFX "1_simple_use" example to English, find English docs, re-check all files. | Added `docu/information-resources/lovyangfx-1_simple_use-english.ino`, added English LovyanGFX links to `information-resources.md`, filled this log. |
| 2026-12-21 | Fix "invalid storage class for a class member" in `src/core/statemachine/StateMachine.h:9`. | Renamed `register()` to `registerState()` (`register` is a reserved C++ keyword), added missing `#include <iostream>`. |
| 2026-12-21 | Fix "cannot open source file iostream" (IntelliSense includePath). | Added `.vscode/c_cpp_properties.json`: IntelliSense uses the Arduino ESP32-S3 compiler (`xtensa-esp32s3-elf-g++`, esp32 core 3.1.1) + Arduino core/ESP-IDF include paths. |
| 2026-12-21 | Fix compile error "src/core/statemachine/StateManager.h: No such file or directory". | Renamed `StateMachine.h` to `StateManager.h` (file name = class name), replaced `std::cout` with `Serial.println` (+ `#include <Arduino.h>`), `.ino` now uses `statemachine::StateManager`. Compiles for ESP32-S3 (10% flash, 6% RAM). |
| 2026-12-21 | Save board settings and installed packages. | Added `sketch_tamagotchi/sketch.yaml` (default board settings + `tamagotchi` profile with package versions), added settings + package tables to `docu/hardware.md`. |
| 2026-12-21 | Where does the Arduino IDE save board settings? (checked `C:\Users\lukag\.arduinoIDE`) | No files changed for that. Found: IDE saves Tools options per sketch path in `%APPDATA%\arduino-ide\Local Storage\leveldb`; latest entry had been reset to defaults. Updated `.vscode/c_cpp_properties.json` paths and `docu/hardware.md` to esp32 3.2.0 (user upgraded). Sketch compiles with 3.2.0. |
| 2026-12-21 | One easy setup for people using the project, committable with git. | `sketch.yaml`: added `default_profile: tamagotchi` (plain `arduino-cli compile/upload` now installs + uses exact versions). Added "Setup" section to `README.md` (Arduino CLI + Arduino IDE + VS Code). Profile build tested OK. |
| 2026-12-21 | LovyanGFX example: no serial output, screen stays dark. | Cause: `LGFX_AUTODETECT` doesn't know this board, LCD reset is on the TCA9554 expander (EXIO2), sprite was never created. Added `src/core/display/WaveshareDisplay.h/.cpp` (LovyanGFX `Panel_ST77916` + QSPI pins + backlight GPIO 5 + expander reset), `.ino` now a display test. Init sequence of LovyanGFX ST77916 == Waveshare V2 sequence. Compiles, not yet tested on the board. |
| 2026-12-21 | IntelliSense: `namespace "lgfx" has no member "Panel_ST77916"` and more. | `.vscode/c_cpp_properties.json`: added the real build defines (`ESP_PLATFORM`, USB CDC, F_CPU, cores, ...) and `gnu++20` (what the ESP32 core really uses). Problems panel shows 0 errors. |
