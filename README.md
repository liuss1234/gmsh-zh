# Gmsh 中文汉化版（5.0.0-git）

基于 Gmsh 官方 **5.0.0-git** 开发版源码制作的中文界面版本，支持**中英文界面切换**。

Gmsh 是一款开源的三维有限元网格生成器，内置几何建模、网格划分、求解器接口与后处理功能。

![主界面](docs/images/01-main.png)

## 特性

- **界面全面汉化**：菜单、工具栏、状态栏、提示语、选项窗口、帮助文本等约 1300 条界面文字
- **模块树全中文**：左侧模块树（模块 / 几何 / 网格 / 求解器）及其子命令项均已汉化
- **中英文可切换**：默认中文，设置环境变量 `GMSH_LANG=en` 即可恢复英文界面
- **不改动核心逻辑**：翻译通过运行时查表完成，网格算法、几何内核、文件格式完全保持官方行为
- **脚本兼容**：`.geo` 脚本关键字（`Point`、`Box`、`Mesh` 等）保持英文，已有脚本无需任何修改
- **补丁可移植**：提供 `gmsh-zh.patch`，可将汉化改动直接应用到官方新版源码
- **开箱即用**：仓库内附完整构建产物，解压即可运行

## 界面预览

文件菜单：

![文件菜单](docs/images/02-file-menu.png)

分类编辑器与操作面板（右侧面板文字全部中文化）：

![分类编辑器](docs/images/03-tools-menu.png)

## 快速开始

### 直接运行（Windows 64 位）

1. 下载或克隆本仓库
2. 进入 `gmsh-git-build/` 目录
3. 双击 `gmsh.exe` 启动

> `gmsh.exe` 依赖同目录下的 MinGW 运行库与 FLTK 库
> （`libstdc++-6.dll`、`libgcc_s_seh-1.dll`、`libwinpthread-1.dll`、`libfltk-1.4.dll` 等），
> 请勿单独拷贝 exe 文件。

### 切换语言

| 界面语言 | 设置方式 |
|---|---|
| 中文（默认） | 不做任何设置，或设 `GMSH_LANG=zh` |
| 英文 | 设置环境变量 `GMSH_LANG=en` 后启动 |

命令行示例：

```powershell
$env:GMSH_LANG='en'; .\gmsh.exe        # 英文界面
$env:GMSH_LANG='zh'; .\gmsh.exe        # 中文界面
```

## 汉化范围与限制

**已汉化**

- 菜单栏与右键菜单（文件 / 工具 / 窗口 / 帮助，以及各子菜单）
- 左侧模块树（模块 / 几何 / 网格 / 求解器）及其子命令项与提示
- 状态栏、工具栏悬浮提示
- 选项窗口中的选项分类与说明（约 1000 条）
- 帮助窗口中的命令行参数、鼠标操作说明
- 各类对话框（裁剪、统计、插件、可见性、上下文等）的标题与按钮文字

**显示中文、内部保持英文（有意为之）**

| 内容 | 显示 | 内部键 | 原因 |
|---|---|---|---|
| 模块 / 几何 / 网格 / 求解器 等模块名 | 中文 | 英文 | 同时是回调与查找的标识符，翻译键会导致崩溃 |
| 选项窗口的分类与条目 | 中文 | 英文 | 选项名是内部标识符，仅 label 翻译 |
| `Point` / `Line` / `Box` / `Volume` 等脚本关键字 | 英文 | 英文 | `.geo` 脚本语法关键字，翻译会破坏解析 |
| `OpenCASCADE` / `StringTexture` 等专有名词 | 英文 | — | 技术术语，无通用译名 |

> 汉化遵循"**显示文字翻译、回调与查找键保持英文**"的原则，
> 这是为了避免翻译后的字符串被当作 map 键或选项标识符使用而引发崩溃。

## 实现方式

Gmsh 本身没有 gettext 之类的多语言框架，界面文字直接写在源码里。
本汉化版新增了一个轻量翻译层：

- `src/common/Translation.h` / `Translation.cpp`：英文到中文的静态映射表与 `tr()` 函数
- 界面层在显示文字时调用 `tr()`，回调与查找仍使用英文原始键
- 是否翻译由环境变量 `GMSH_LANG` 控制，默认开启中文

这种方式的好处是**改动集中**，便于与官方新版本合并，也避免翻译破坏内部逻辑。

## 目录结构

| 目录 / 文件 | 说明 |
|---|---|
| `gmsh-git-source/` | 源码（含汉化改动） |
| `gmsh-git-build/` | 构建目录，含 `gmsh.exe`、运行库 DLL 与中间文件 |
| `gmsh-zh-patch/` | 汉化补丁与应用脚本，可移植到官方新版源码 |
| `docs/images/` | 界面截图 |

## 把汉化应用到官方新版源码

如果 Gmsh 官方发布了新版本，可以直接用本仓库的补丁把汉化移植过去，无需重新逐文件修改：

```powershell
# 1. 克隆官方新版源码（假设为 D:\gmsh-new\gmsh-git-source）
git clone https://gitlab.onelab.info/gmsh/gmsh.git D:\gmsh-new\gmsh-git-source

# 2. 先检查补丁能否干净应用（不写入文件）
powershell -ExecutionPolicy Bypass -File .\gmsh-zh-patch\apply_gmsh_zh.ps1 `
  -Target D:\gmsh-new\gmsh-git-source -Check

# 3. 应用补丁
powershell -ExecutionPolicy Bypass -File .\gmsh-zh-patch\apply_gmsh_zh.ps1 `
  -Target D:\gmsh-new\gmsh-git-source
```

`gmsh-zh-patch/` 目录内容：

| 文件 | 说明 |
|---|---|
| `gmsh-zh.patch` | 汉化改动的 unified diff（仅覆盖 `src/` 目录） |
| `apply_gmsh_zh.ps1` | 应用补丁的 PowerShell 脚本（自动 `git apply --check` 校验） |
| `make_gmsh_zh_patch.py` | 重新生成补丁的脚本：对比"干净上游源码"与"已汉化源码" |

> 若官方新版改动较大导致补丁冲突，可运行 `make_gmsh_zh_patch.py` 重新生成补丁，或手动解决冲突后再编译。

## 从源码构建

环境要求（Windows）：

- MSYS2 UCRT64 工具链（GCC 16.x）
- CMake 4.x + Ninja
- FLTK 1.4（`mingw-w64-ucrt-x86_64-fltk`）

```powershell
cmake -S gmsh-git-source -B gmsh-git-build -G Ninja `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_C_COMPILER='C:/msys64/ucrt64/bin/gcc.exe' `
  -DCMAKE_CXX_COMPILER='C:/msys64/ucrt64/bin/g++.exe' `
  -DENABLE_OCC=ON -DENABLE_OCC_CAF=ON -DENABLE_FLTK=ON

cmake --build gmsh-git-build -j 8
```

> 链接前请确认没有正在运行的 `gmsh.exe`，否则会因文件被占用而链接失败。
> 启用 OpenCASCADE 需自行安装 OCC（MSYS2 包 `mingw-w64-ucrt-x86_64-opencascade`），
> 运行所需的 `libTK*.dll` 等依赖已随本仓库的构建目录提供；
> 若不需要 STEP/IGES 支持，可改为 `-DENABLE_OCC=OFF` 精简体积。

## 已知问题

- 5.0 仍属开发版，部分新功能可能不稳定，生产环境建议使用官方 4.15 稳定版
- 选项窗口中仍有少量条目保持英文

## 许可

源码来自 Gmsh 官方项目：<https://gitlab.onelab.info/gmsh/gmsh>

Gmsh 遵循 **GNU General Public License v2.0 or later**，详见 `gmsh-git-source/LICENSE.txt`。
本仓库仅包含界面汉化改动，同样以 GPL 授权发布。
