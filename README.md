# CoreTres2PC — AC3P JP static recompilation

[English](README.md) | [简体中文](README.zh-CN.md)

![Platform: Windows UCRT64](https://img.shields.io/badge/platform-Windows%20UCRT64-blue)
![Renderer: OpenGL 3.3+ Core](https://img.shields.io/badge/renderer-OpenGL%203.3%2B%20Core-5586a4)
![Milestone: ac3p-jp-m3-pc](https://img.shields.io/badge/milestone-ac3p--jp--m3--pc-success)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

CoreTres2PC statically recompiles the Japanese v1.02 release of *Armored Core
3 Portable* (ULJM05492) into a native Windows executable. It uses the
repository's Allegrex recompiler and shared PSP runtime, SDL2 input and audio,
and an OpenGL 3.3 Core renderer.

<!-- Screenshot slot: checked-in gameplay captures may be placed in docs/screenshots/. -->

> [!CAUTION]
> **Legal notice:** This repository contains no game assets, ISO/UMD image,
> decrypted game executable, or generated game C code. You must supply a
> legally obtained Japanese v1.02 game image yourself. Do not submit game
> content, firmware, or decryption keys to this repository.

## Status: ac3p-jp-m3-pc

The PC milestone covers the Japanese release from boot through native saves,
modern controls, and the optional high-rate mission renderer.

- OpenGL 3.3 Core rendering at PSP or window resolution, with the original PSP
  layout retained in guest memory.
- Original game save data through the PSP Memory Stick file mapping.
- Dual-stick controls, SDL2 GameController support, keyboard/mouse input, and
  the in-game Overlay for settings and save states.
- Optional 60 FPS mission rendering with the original 30 Hz simulation step.
  Menus, garage scenes, and movies retain their original timing.
- SDL/GL context handoff is serialized across guest workers. Window close
  drains workers and tears down the renderer; the M3 PC milestone was verified
  to exit with code 0.

### Roadmap

- **Complete:** M2 boot, rendering, audio, saves, and clean window close.
- **Complete:** M3-A display resolution and settings persistence.
- **Complete:** M3-B native analog dual-stick controls.
- **Complete:** M3-C fixed-rate simulation with interpolated mission rendering.
- **Next:** Validate more main-story cutscene camera paths and prepare a
  redistributable standalone package.

## Controls

| Action | Default |
|---|---|
| Open/close Overlay | Escape, or controller View/Back + Menu/Start together |
| Quit | Ctrl+Shift+Q, or the window close button |
| Quick save state | F5 |
| Previous/next save-state slot | F6 / F7 |
| Load a state | Overlay → Load state |
| Mouse capture | Off by default; set Mouse capture on. Escape releases it and a click captures it again. |

With the default Japanese profile, Control scheme is **Dual stick / mouse
look** and Controller layout is **Follow control scheme**. The left stick
moves; the right stick turns and looks. The modern gamepad actions are LT
boost, RT right arm, LB left arm/event, RB weapon switch, L3 extension, R3
OB/EO, A inside, B view reset, Y purge modifier, and X spare. Menu navigation
keeps the usual confirm/cancel buttons.

The default keyboard layout is **Classic**: arrows are the d-pad, Z/X/A/S are
Cross/Circle/Square/Triangle, Q/E are the shoulders, Enter is Start, and
Backspace is Select. **WASD** makes W/A/S/D the digital movement stick; Space
is Cross, C is Square, V is Triangle, Q is the game's d-pad-up action, and
mouse buttons use the game's default weapon assignment. Mouse look requires
Control scheme = Dual and Mouse capture = On.

## Common settings

The file named settings.toml is the version 2 line-oriented settings format.
It has a [player] section and a [pack ac3p-jp] section. Every option also has
an environment override named PSPRECOMP_<OPTION>. Environment and command-line
overrides are not written back to the file.

| Option | Default | Values / effect |
|---|---:|---|
| RESOLUTION | psp | psp (480×272) or window (physical window size; OpenGL required) |
| WINDOW_SIZE | 960x544 | Window presets include 960x544, 1280x720, 1600x900, 1920x1080, 2560x1440, 3840x2160; free dimensions are accepted |
| WINDOW_MODE | windowed | windowed or borderless |
| RENDER | auto | auto, software, gl, or null (diagnostics) |
| ASPECT | native | native or window; window expands the 3D view while keeping the HUD safe area centered |
| MPEG_DECODE | 0 | 1 enables the intro decoder and requires a build with OpenH264 |
| INPUT | dual | classic, modern one-stick, or dual |
| GAMEPAD | auto | auto follows INPUT; classic PSP buttons or modern action layout |
| KEYS | classic | classic or wasd |
| MOUSE | 0 | 1 captures the mouse; Dual input is required for mouse look |
| MOUSE_SENS | 1 | Mouse-look multiplier; 1.0 is 0.001 radians per mouse count |
| MOVE_DEADZONE | 0.10 | 0–0.50 |
| LOOK_DEADZONE | 0.08 | 0–0.50 |
| STICK_OUTER_DEADZONE | 0.02 | 0–0.20 |
| LOOK_EXPO | 0.60 | 0 is linear; higher values add center precision |
| CAMERA_LAG | game | Preserve game smoothing; 0 is immediate and larger values are slower |
| HIGH_FPS | 0 | Present only in FPS_LOOP=1 builds; 1 enables interpolated mission frames |
| FPS_CAP | 60 | Present only in FPS_LOOP=1 builds; 30–1000 or unlimited |

Window size and window mode apply live. Most renderer and game-control options
take effect on the next launch. In the Overlay, settings are saved when you
resume, press Escape, or quit from the menu. Start the executable with
--config to make those changes persistent.

## Windows UCRT64 build

Run these commands in an MSYS2 **UCRT64** shell. Keep /ucrt64/bin on PATH when
running the executable so SDL2, SDL2_ttf, FFmpeg, and OpenH264 DLLs can load.

### 1. Clone and install packages

```bash
git clone --recurse-submodules https://github.com/SimmeRas/CoreTres2PC.git
cd CoreTres2PC

pacman -S --needed \
  git bash coreutils findutils gawk grep make \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja \
  mingw-w64-ucrt-x86_64-python \
  mingw-w64-ucrt-x86_64-pkgconf \
  mingw-w64-ucrt-x86_64-SDL2 \
  mingw-w64-ucrt-x86_64-SDL2_ttf \
  mingw-w64-ucrt-x86_64-freetype \
  mingw-w64-ucrt-x86_64-ffmpeg \
  mingw-w64-ucrt-x86_64-openh264
```

The CMake target requires a C and C++ compiler, CMake 3.24+, Ninja,
pkg-config, SDL2, and SDL2_ttf. FreeType is pulled in by SDL2_ttf. FFmpeg
libavcodec/libavutil supplies ATRAC decoding, and OpenH264 supplies the
optional H.264 movie path; CMake detects these two libraries when present.
The MSYS2 utilities above cover the Bash, file, hash, grep, and awk commands
used by the repository scripts.
The Linux FFmpeg recipe pins 9.0.1; Windows CMake detects the installed UCRT64
package instead of running that Linux-only recipe.

The current profile points to games/ac3p/ac3p_jp_cn.iso and sets a fixed
PLAIN_ELF_SHA256 for the decrypted EBOOT.BIN it expects. This is not a claim
that a retail UMD's EBOOT is plaintext. The profile's extraction path only
checks the extracted file and does not invoke pspdecrypt. A standard encrypted
retail EBOOT in ~PSP format, or an image with a different patch version, must
be decrypted by you first; verify that the decrypted ELF matches the profile's
expected hash before using this profile. The configured hash is
`c241b26ac1851972848dd64d538053ce2ae32b965021fa1bfd8b1b61ad5f7319`. The ISO
must expose that matching EBOOT at PSP_GAME/SYSDIR/EBOOT.BIN. If building
pspdecrypt for a different encrypted title, install its extra dependencies:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-clang mingw-w64-ucrt-x86_64-zlib mingw-w64-ucrt-x86_64-openssl
```

Its Makefile uses clang++, zlib, OpenSSL/libcrypto, and make.

### 2. Build the recompiler tool

The JP emitter looks for allegrexrecomp under build-pc/psprecomp, so build it
there first:

```bash
cmake -S tools/psprecomp -B build-pc/psprecomp -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-pc/psprecomp --target allegrexrecomp
```

Do not use scripts/build-tools.sh for this UCRT64 flow: its pinned FFmpeg
recipe explicitly supports Linux only. The Windows build can use the UCRT64
FFmpeg package detected by CMake.

### 3. Place and extract your own ISO

Place the image at games/ac3p/ac3p_jp_cn.iso. The profile expects disc ID
ULJM05492, reads PSP_GAME/SYSDIR/EBOOT.BIN, and requires the extracted file
to match its configured decrypted-ELF SHA-256.

```bash
GAME=ac3p-jp scripts/00-identify.sh
GAME=ac3p-jp scripts/01-extract-decrypt.sh
```

Confirm the identify report says ULJM05492. Stage 01 extracts EBOOT.BIN and
checks that its format is ELF32 MIPS LE and its SHA-256 matches the profile's
specific decrypted EBOOT value, then copies it to
games/ac3p-jp/extracted/ac3p_jp.elf. It does not decrypt this profile's input.
If your retail ISO contains an encrypted ~PSP EBOOT, or your patch differs,
decrypt it yourself and verify the resulting ELF against PLAIN_ELF_SHA256;
the profile will reject a mismatch.

### 4. Emit and build

Keep the emitter and CMake switch paired. FPS_LOOP=1 emits the Japanese
mission-loop replacement and enables the optional high-rate renderer. FPS_LOOP=0
filters those entries and keeps the original 30 FPS loop.

**Interpolated 60 FPS missions:**

```bash
FPS_LOOP=1 scripts/emit-pc-ac3p-jp.sh
cmake -S tools/psprecomp/player/windows -B build-pc/ac3p-jp-host -G Ninja -DCMAKE_BUILD_TYPE=Release -DAC3P_JP_FPS_LOOP=ON
cmake --build build-pc/ac3p-jp-host --target ac3p-jp
```

**Original 30 FPS loop:**

```bash
FPS_LOOP=0 scripts/emit-pc-ac3p-jp.sh
cmake -S tools/psprecomp/player/windows -B build-pc/ac3p-jp-host -G Ninja -DCMAKE_BUILD_TYPE=Release -DAC3P_JP_FPS_LOOP=OFF
cmake --build build-pc/ac3p-jp-host --target ac3p-jp
```

Changing FPS_LOOP requires running the emitter again and reconfiguring CMake
with the matching AC3P_JP_FPS_LOOP option. The output executable is
build-pc/ac3p-jp.exe. With FPS_LOOP=1, HIGH_FPS defaults to 0; turn it on and
set FPS_CAP=60 in the Overlay, save on close, then restart.

### 5. Start from the CLI

The boot executable accepts:

```text
ac3p-jp.exe [module.elf] [disc.iso] [--config FILE] [--print-settings] [--window] [--load-state FILE]
```

Direct boot is headless unless --window is supplied. A config file must
already exist when --config is passed. This example keeps PSP saves and
save-state files under build-pc/runtime, and stores settings beside them:

```bash
mkdir -p build-pc/runtime/config
cat > build-pc/runtime/config/settings.toml <<'EOF'
version=2

[player]
RESOLUTION=window
WINDOW_MODE=windowed
WINDOW_SIZE=1280x720
RENDER=gl
MPEG_DECODE=1

[pack ac3p-jp]
INPUT=dual
GAMEPAD=auto
# In an FPS_LOOP=1 build, add HIGH_FPS=1 and FPS_CAP=60 here if desired.
EOF

cd build-pc/runtime
../ac3p-jp.exe ../../games/ac3p-jp/extracted/ac3p_jp.elf \
  ../../games/ac3p/ac3p_jp_cn.iso --config config/settings.toml --window
```

The current working directory is the I/O root: ms0: saves map below ms/, and
the default save-state folder is states/. --config names the settings file;
there is no separate runtime-directory CLI option. --print-settings can
inspect resolved options without starting the game.

## Technical notes and JP v1.02 addresses

| Adaptation | Address / implementation | Evidence or scope |
|---|---|---|
| Mission loop | 0x000E0FC0 | Japanese v1.02 loop rewritten by scripts/fps-loop.py when FPS_LOOP=1 |
| Frame pacer | 0x001CD268 | Independently registered Pacer replacement; skips the original wait only in the enhanced loop |
| Pause gate | 0x0046A42F | Runtime verified: 0x00 → 0x01 on pause and back to 0x00 on resume |
| Camera-mode byte | 0x0046A440 | Candidate gate; more main-story cutscene camera paths remain to be checked |
| Display | OpenGL 3.3 Core / SDL2 | Standard core profile; no Vulkan or compatibility-profile calls |

The vendored tools/psprecomp code is now part of this repository. Its PC work
includes a Windows UCRT64 CMake target, scheduler-controlled GL context
handoff across guest workers, SDL-thread-owned renderer teardown, and the
shutdown fix that prevents survey_vram diagnostics from completing an
asynchronous GL readback on the boot thread. scripts/fps-loop.py reads and
writes generated text explicitly as UTF-8, independent of the Windows locale.

## Known limits and troubleshooting

- At high mission rendering rates, nozzle flames can trail the interpolated
  skeleton slightly. The game simulates particles at 30 Hz while the model and
  camera receive an inserted 60 Hz frame, leaving a half-tick phase difference.
  This is also present in the US AC3P approach; it does not indicate a
  screen-space or resolution offset.
- Garage, menus, and movies retain original timing. HIGH_FPS applies to the
  mission loop; it does not double every game subsystem.
- If a 60 FPS menu entry is absent, the executable was built with
  AC3P_JP_FPS_LOOP=OFF, or the file was emitted with FPS_LOOP=0. Keep both
  switches aligned and rebuild.
- If the intro is refused, install OpenH264, reconfigure and rebuild, then set
  MPEG_DECODE=1. FFmpeg's optional ATRAC libraries are separate from OpenH264.
- If settings do not persist, start with an existing --config file. Overlay
  changes are saved to the file used at launch when the menu closes.
- If CMake cannot find sdl2 or SDL2_ttf, confirm the UCRT64 versions of those
  packages and mingw-w64-ucrt-x86_64-pkgconf are installed, then reconfigure
  from the UCRT64 shell.
- fps-loop.py uses UTF-8 explicitly, so the Windows locale does not require
  PYTHONUTF8=1.

## Credits and upstream

| Project | Role |
|---|---|
| [Sifayne/last-raven-recomp](https://github.com/Sifayne/last-raven-recomp) | Original MIT-licensed project and research base |
| [Sifayne/psprecomp](https://github.com/Sifayne/psprecomp) | MIT fork whose changes are now in tools/psprecomp/ |
| [sp00nznet/psprecomp](https://github.com/sp00nznet/psprecomp) | Original MIT-licensed psprecomp upstream |
| [John-K/pspdecrypt](https://github.com/John-K/pspdecrypt) | GPL-3.0 tool retained as the tools/pspdecrypt/ submodule; not linked into the game host |
| [Dear ImGui](https://github.com/ocornut/imgui) | Overlay UI source in tools/psprecomp/third_party/imgui/ |
| [stb](https://github.com/nothings/stb) | Image helper source in tools/psprecomp/third_party/stb/ |
| [FFmpeg](https://ffmpeg.org/) | ATRAC decoder recipe and notices under tools/psprecomp/third_party/ffmpeg/; the Linux recipe fetches its pinned source separately |

The root project license is in LICENSE (see NOTICE for the non-game-asset
disclaimer and third-party notices). Vendored psprecomp retains its own
MIT license at tools/psprecomp/LICENSE. The pspdecrypt submodule retains its
own GPL-3.0 terms. FFmpeg and all other vendored dependencies retain their
individual notices and licenses.

## Repository map

| Path | Contents |
|---|---|
| host/ | AC3P replacement functions, control helpers, and title settings |
| scripts/ | identification, plaintext EBOOT extraction, emit, and FPS-loop generator |
| games/ac3p-jp/generated/ | locally generated C; ignored and not distributed |
| games/ac3p-jp/extracted/ | locally extracted ELF; ignored and not distributed |
| tools/psprecomp/ | merged recompiler, shared runtime, SDL2/OpenGL host, and vendored UI dependencies |
| tools/pspdecrypt/ | separate Git submodule |
| build-pc/ | local UCRT64 builds and runtime data; ignored |
| docs/ | architecture, renderer, FPS, and project findings |
