# CoreTres2PC — AC3P 日版静态重编译

[English](README.md) | [简体中文](README.zh-CN.md)

![平台：Windows UCRT64](https://img.shields.io/badge/platform-Windows%20UCRT64-blue)
![渲染器：OpenGL 3.3+ Core](https://img.shields.io/badge/renderer-OpenGL%203.3%2B%20Core-5586a4)
![里程碑：ac3p-jp-m3-pc](https://img.shields.io/badge/milestone-ac3p--jp--m3--pc-success)
![协议：MIT](https://img.shields.io/badge/license-MIT-green)

CoreTres2PC 将《装甲核心 3 携带版》日版 v1.02（ULJM05492）静态重编译为
Windows 原生可执行文件。项目使用 Allegrex 重编译器与 PSP 共享运行时、
SDL2 输入和音频，以及 OpenGL 3.3 Core 渲染器。

<!-- 截图预留：经确认并纳入版本管理的画面可放在 docs/screenshots/。 -->

> [!CAUTION]
> **版权声明：** 本仓库不包含游戏资源、ISO/UMD 镜像、解密后的游戏可执行文件
> 或生成的游戏 C 代码。你必须自行提供合法取得的日版 v1.02 游戏镜像。请勿将
> 游戏内容、固件或解密密钥提交到本仓库。

## 当前状态：ac3p-jp-m3-pc

PC 阶段覆盖日版游戏启动、原生存档、现代操控和可选的高帧率战斗呈像。

- OpenGL 3.3 Core 渲染，可使用 PSP 分辨率或窗口分辨率；guest 内存仍保留
  PSP 原生布局。
- 通过 PSP Memory Stick 文件映射保存原版游戏存档。
- 双摇杆操控、SDL2 GameController、键盘/鼠标输入，以及用于设置和即时存档的
  游戏内 Overlay。
- 可选 60 FPS 战斗呈像，游戏模拟步长仍为原版 30 Hz。菜单、车库和影片保持
  原版节奏。
- guest worker 之间串行交接 SDL/GL 上下文。关闭窗口会排空 worker 并按顺序
  释放渲染资源；M3 PC 里程碑实测退出码为 0。

### 路线图

- **已完成：** M2 启动、渲染、音频、存档和干净关窗。
- **已完成：** M3-A 显示分辨率和设置持久化。
- **已完成：** M3-B 原生模拟量双摇杆操控。
- **已完成：** M3-C 固定步长模拟与战斗插帧呈像。
- **后续：** 验证更多主线过场镜头，并准备可分发的独立包。

## 操控速查

| 动作 | 默认按键 |
|---|---|
| 打开/关闭 Overlay | Escape；或同时按手柄 View/Back 与 Menu/Start |
| 退出 | Ctrl+Shift+Q，或点击窗口关闭按钮 |
| 快速保存状态 | F5 |
| 上一个/下一个状态槽位 | F6 / F7 |
| 读取状态 | Overlay → Load state |
| 鼠标捕获 | 默认关闭；开启 Mouse capture 后，Escape 释放，点击重新捕获 |

日版配置的默认 Control scheme 是 **Dual stick / mouse look**，Controller
layout 为 **Follow control scheme**。左摇杆移动，右摇杆转向和观察。现代手柄
动作分布为：LT 推进、RT 右臂、LB 左臂/事件、RB 切换武器、L3 扩展、R3
OB/EO、A 内藏武器、B 视角复位、Y 丢弃修饰键、X 备用。菜单仍使用常规确认/
取消键。

默认键盘布局是 **Classic**：方向键对应 PSP 方向键，Z/X/A/S 对应
Cross/Circle/Square/Triangle，Q/E 对应肩键，Enter 为 Start，Backspace 为
Select。**WASD** 布局将 W/A/S/D 作为数字式移动摇杆；Space 为 Cross，C 为
Square，V 为 Triangle，Q 为游戏默认的方向键上动作，鼠标按钮沿用游戏默认武器
分配。鼠标观察需要 Control scheme = Dual 且 Mouse capture = On。

## 常用设置

名为 settings.toml 的文件使用版本 2 行式设置格式，包含 [player] 与
[pack ac3p-jp] 两个区段。每个设置项还可通过 PSPRECOMP_<OPTION> 环境变量覆盖。
环境变量和命令行覆盖不会写回设置文件。

| 设置项 | 默认值 | 取值 / 作用 |
|---|---:|---|
| RESOLUTION | psp | psp（480×272）或 window（窗口物理分辨率，需要 OpenGL） |
| WINDOW_SIZE | 960x544 | 预设包括 960x544、1280x720、1600x900、1920x1080、2560x1440、3840x2160；也接受自由尺寸 |
| WINDOW_MODE | windowed | windowed 或 borderless |
| RENDER | auto | auto、software、gl 或 null（诊断） |
| ASPECT | native | native 或 window；window 扩展 3D 视野并将 HUD 安全区居中 |
| MPEG_DECODE | 0 | 设为 1 启用开场影片解码，需要编译时检测到 OpenH264 |
| INPUT | dual | classic、modern 单摇杆或 dual |
| GAMEPAD | auto | auto 跟随 INPUT；也可选 classic PSP 键位或 modern 动作键位 |
| KEYS | classic | classic 或 wasd |
| MOUSE | 0 | 设为 1 捕获鼠标；鼠标观察需要 Dual 输入 |
| MOUSE_SENS | 1 | 鼠标观察灵敏度；1.0 对应每个鼠标计数 0.001 弧度 |
| MOVE_DEADZONE | 0.10 | 0–0.50 |
| LOOK_DEADZONE | 0.08 | 0–0.50 |
| STICK_OUTER_DEADZONE | 0.02 | 0–0.20 |
| LOOK_EXPO | 0.60 | 0 为线性；数值越高越强调摇杆中心精度 |
| CAMERA_LAG | game | 保留游戏平滑；0 为即时跟随，数值越高跟随越慢 |
| HIGH_FPS | 0 | 仅 FPS_LOOP=1 构建提供；设为 1 开启战斗插帧 |
| FPS_CAP | 60 | 仅 FPS_LOOP=1 构建提供；30–1000 或 unlimited |

窗口尺寸和窗口模式立即生效。多数渲染器和游戏操控选项在下次启动时生效。
Overlay 中修改的设置会在继续游戏、按 Escape 或从菜单退出时保存。启动程序时
传入 --config 才能将修改写入对应文件。

## Windows UCRT64 构建

以下命令在 MSYS2 **UCRT64** 终端中执行。启动程序时保持 /ucrt64/bin 在 PATH
中，使 SDL2、SDL2_ttf、FFmpeg 和 OpenH264 DLL 可被找到。

### 1. 克隆并安装依赖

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

CMake 目标需要 C/C++ 编译器、CMake 3.24+、Ninja、pkg-config、SDL2 和
SDL2_ttf。SDL2_ttf 依赖 FreeType。FFmpeg 的 libavcodec/libavutil 提供 ATRAC
解码；OpenH264 提供可选 H.264 影片路径。CMake 检测到这两个库时会启用对应功能。
上述 MSYS2 工具包涵盖仓库脚本使用的 Bash、文件操作、哈希、grep 和 awk 工具。
Linux FFmpeg 配方锁定 9.0.1；Windows CMake 使用已安装的 UCRT64 包，不运行该
仅支持 Linux 的配方。

当前 profile 指向 games/ac3p/ac3p_jp_cn.iso，并为所需的已解密 EBOOT.BIN
设置固定的 PLAIN_ELF_SHA256。这并不表示零售 UMD 的 EBOOT 本身是明文。该
profile 的提取流程只校验提取出的文件，不调用 pspdecrypt。标准加密零售 UMD
中的 ~PSP 格式 EBOOT，或不同补丁版本的镜像，需要你先自行解密，并确认解密后
的 ELF 哈希与 profile 期望值一致。ISO 中的 PSP_GAME/SYSDIR/EBOOT.BIN 必须
能提供这个匹配的 EBOOT。profile 配置的哈希是
`c241b26ac1851972848dd64d538053ce2ae32b965021fa1bfd8b1b61ad5f7319`。若为其他
加密游戏构建 pspdecrypt，另装其依赖：

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-clang mingw-w64-ucrt-x86_64-zlib mingw-w64-ucrt-x86_64-openssl
```

其 Makefile 使用 clang++、zlib、OpenSSL/libcrypto 和 make。

### 2. 构建重编译器

日版 emitter 会从 build-pc/psprecomp 查找 allegrexrecomp，因此先将它构建到该
目录：

```bash
cmake -S tools/psprecomp -B build-pc/psprecomp -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-pc/psprecomp --target allegrexrecomp
```

此 UCRT64 流程不要运行 scripts/build-tools.sh：其中固定版本 FFmpeg 构建脚本
明确只支持 Linux。Windows 构建可使用 CMake 自动检测到的 UCRT64 FFmpeg 包。

### 3. 放置并提取自己的 ISO

将镜像放在 games/ac3p/ac3p_jp_cn.iso。profile 期望 Disc ID 为 ULJM05492，
读取 PSP_GAME/SYSDIR/EBOOT.BIN，并要求提取结果匹配其配置的已解密 ELF SHA-256。

```bash
GAME=ac3p-jp scripts/00-identify.sh
GAME=ac3p-jp scripts/01-extract-decrypt.sh
```

确认识别报告显示 ULJM05492。第 01 阶段提取 EBOOT.BIN，检查格式为 ELF32
MIPS LE 且 SHA-256 匹配 profile 指定的已解密 EBOOT，然后复制到
games/ac3p-jp/extracted/ac3p_jp.elf。此 profile 不会解密输入镜像。若零售 ISO
中仍是加密的 ~PSP EBOOT，或补丁版本不同，请先自行解密并核对结果是否匹配
PLAIN_ELF_SHA256；哈希不匹配时 profile 会拒绝该文件。

### 4. Emit 并编译

Emitter 与 CMake 开关必须配套。FPS_LOOP=1 会生成日版战斗循环替换并启用可选
高帧率呈像；FPS_LOOP=0 会过滤这些替换并保留原版 30 FPS 循环。

**战斗插帧 60 FPS：**

```bash
FPS_LOOP=1 scripts/emit-pc-ac3p-jp.sh
cmake -S tools/psprecomp/player/windows -B build-pc/ac3p-jp-host -G Ninja -DCMAKE_BUILD_TYPE=Release -DAC3P_JP_FPS_LOOP=ON
cmake --build build-pc/ac3p-jp-host --target ac3p-jp
```

**原版 30 FPS 循环：**

```bash
FPS_LOOP=0 scripts/emit-pc-ac3p-jp.sh
cmake -S tools/psprecomp/player/windows -B build-pc/ac3p-jp-host -G Ninja -DCMAKE_BUILD_TYPE=Release -DAC3P_JP_FPS_LOOP=OFF
cmake --build build-pc/ac3p-jp-host --target ac3p-jp
```

切换 FPS_LOOP 时需要重新运行 emitter，并用匹配的 AC3P_JP_FPS_LOOP 选项重新
配置 CMake。输出程序是 build-pc/ac3p-jp.exe。FPS_LOOP=1 构建中的 HIGH_FPS
默认值为 0；在 Overlay 中开启并设置 FPS_CAP=60，保存后重启游戏。

### 5. 使用 CLI 启动

boot 程序接受以下参数：

```text
ac3p-jp.exe [module.elf] [disc.iso] [--config FILE] [--print-settings] [--window] [--load-state FILE]
```

直接启动默认无窗口，传入 --window 才会打开窗口。使用 --config 时，设置文件
必须已经存在。以下示例把 PSP 存档和状态文件留在 build-pc/runtime，并将设置
文件放在同一目录下：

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
# FPS_LOOP=1 构建可按需在这里添加 HIGH_FPS=1 和 FPS_CAP=60。
EOF

cd build-pc/runtime
../ac3p-jp.exe ../../games/ac3p-jp/extracted/ac3p_jp.elf \
  ../../games/ac3p/ac3p_jp_cn.iso --config config/settings.toml --window
```

当前工作目录就是文件 I/O 根目录：ms0: 存档映射到 ms/ 下，默认状态文件夹为
states/。--config 指定设置文件；CLI 没有独立的 runtime 目录参数。
--print-settings 可在不启动游戏时查看解析后的设置。

## 技术架构与日版 v1.02 地址

| 适配点 | 地址 / 实现 | 证据或范围 |
|---|---|---|
| 战斗主循环 | 0x000E0FC0 | scripts/fps-loop.py 在 FPS_LOOP=1 时重写日版 v1.02 战斗循环 |
| 帧 Pacer | 0x001CD268 | 独立注册的 Pacer 替换；仅增强循环绕过原等待 |
| 暂停门控 | 0x0046A42F | 实机验证：暂停时 0x00 → 0x01，恢复后回到 0x00 |
| 相机模式字节 | 0x0046A440 | 候选门控；还需检查更多主线过场运镜 |
| 显示 | OpenGL 3.3 Core / SDL2 | 标准 core profile；不调用 Vulkan 或兼容性 profile |

tools/psprecomp 已直接并入本仓库。其 PC 适配包含 Windows UCRT64 CMake 目标、
由 scheduler 管理的 guest worker 间 GL 上下文交接、由 SDL 线程负责的 renderer
teardown，以及退出时阻止 survey_vram 在启动线程触发异步 GL 读回的修复。
scripts/fps-loop.py 对生成文本显式使用 UTF-8 编码，不依赖 Windows 系统区域设置。

## 已知局限与常见问题

- 高帧率战斗中推进喷口火焰可能略微滞后。粒子仍按 30 Hz 模拟，而骨骼和相机
  在插入的 60 Hz 帧中已前移半个模拟 tick。这与美版 AC3P 的同类架构现象一致，
  不是屏幕坐标或分辨率偏差。
- 车库、菜单和影片保持原版节奏。HIGH_FPS 只作用于战斗循环，不会把所有游戏
  子系统整体加速。
- 如果看不到 60 FPS 菜单项，程序很可能使用 AC3P_JP_FPS_LOOP=OFF 构建，或者
  emitter 使用了 FPS_LOOP=0。保持两个开关一致后重新生成并编译。
- 如果启动时提示缺少影片解码器，安装 OpenH264 后重新配置和编译，再设置
  MPEG_DECODE=1。FFmpeg 的 ATRAC 库与 OpenH264 是不同依赖。
- 如果设置没有持久化，请使用带已有 --config 文件的命令启动。Overlay 会写回
  启动时指定的文件。
- 若 CMake 找不到 sdl2 或 SDL2_ttf，请确认安装了 UCRT64 对应包和
  mingw-w64-ucrt-x86_64-pkgconf，再从 UCRT64 终端重新配置。
- fps-loop.py 已明确使用 UTF-8，Windows 中文系统不需要设置 PYTHONUTF8=1。

## 致谢与上游项目

| 项目 | 角色 |
|---|---|
| [Sifayne/last-raven-recomp](https://github.com/Sifayne/last-raven-recomp) | 原始 MIT 项目与研究基础 |
| [Sifayne/psprecomp](https://github.com/Sifayne/psprecomp) | MIT fork，改动现已并入 tools/psprecomp/ |
| [sp00nznet/psprecomp](https://github.com/sp00nznet/psprecomp) | psprecomp 原始 MIT 上游 |
| [John-K/pspdecrypt](https://github.com/John-K/pspdecrypt) | GPL-3.0 工具，保留为 tools/pspdecrypt/ 子模块；不链接进游戏宿主 |
| [Dear ImGui](https://github.com/ocornut/imgui) | Overlay UI 源码位于 tools/psprecomp/third_party/imgui/ |
| [stb](https://github.com/nothings/stb) | 图像辅助源码位于 tools/psprecomp/third_party/stb/ |
| [FFmpeg](https://ffmpeg.org/) | ATRAC 解码构建配方和说明位于 tools/psprecomp/third_party/ffmpeg/；Linux 配方单独获取锁定版本的源码 |

根项目协议见 LICENSE（非游戏资产免责声明与第三方许可说明见 NOTICE）。合并进仓库的
psprecomp 保留其 MIT 协议，见 tools/psprecomp/LICENSE。pspdecrypt 子模块保留自己
的 GPL-3.0 条款。FFmpeg 和其他 vendored 依赖继续适用各自的版权声明和许可证。

## 仓库结构

| 路径 | 内容 |
|---|---|
| host/ | AC3P 替换函数、操控辅助代码和标题设置 |
| scripts/ | 识别、明文 EBOOT 提取、emit 和 FPS 循环生成器 |
| games/ac3p-jp/generated/ | 本地生成的 C；被忽略，不随仓库分发 |
| games/ac3p-jp/extracted/ | 本地提取的 ELF；被忽略，不随仓库分发 |
| tools/psprecomp/ | 已合并的重编译器、共享运行时、SDL2/OpenGL 宿主及 UI 依赖 |
| tools/pspdecrypt/ | 独立 Git 子模块 |
| build-pc/ | 本地 UCRT64 构建与运行数据；被忽略 |
| docs/ | 架构、渲染、FPS 和工程调研文档 |
