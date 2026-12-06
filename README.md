# Gmsh 中文汉化版（5.0.0-git）

基于 Gmsh 官方 **5.0.0-git** 开发版源码制作的中文界面版本，支持**中英文界面切换**。

Gmsh 是一款开源的三维有限元网格生成器，内置几何建模、网格划分、求解器接口与后处理功能。

![主界面](docs/images/01-main.png)

## 特性

- **界面全面汉化**：菜单、工具栏、状态栏、提示语、选项窗口、帮助文本等约 1000 条界面文字
- **中英文可切换**：默认中文，设置环境变量 `GMSH_LANG=en` 即可恢复英文界面
- **不改动核心逻辑**：翻译通过运行时查表完成，网格算法、几何内核、文件格式完全保持官方行为
- **脚本兼容**：`Geometry`、`Mesh`、`Point`、`Box` 等 `.geo` 脚本关键字保持英文，已有脚本无需任何修改
- **开箱即用**：仓库内附完整构建产物，解压即可运行

## 界面预览

文件菜单：

![文件菜单](docs/images/02-file-menu.png)

工具菜单：

![工具菜单](docs/images/03-tools-menu.png)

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
- 左侧模块树中的命令项与提示
- 状态栏、工具栏悬浮提示
- 选项窗口中的选项分类与说明（约 800 条）
- 帮助窗口中的命令行参数、鼠标操作说明

**保持英文（有意为之）**

| 内容 | 原因 |
|---|---|
| `Geometry` / `Mesh` / `Solver` 等模块名 | 同时是脚本与选项中的标识符 |
| `Point` / `Line` / `Box` / `Volume` 等命令关键字 | `.geo` 脚本语法关键字，翻译会破坏解析 |
| `OpenCASCADE` / `StringTexture` 等专有名词 | 技术术语，无通用译名 |

## 实现方式

Gmsh 本身没有 gettext 之类的多语言框架，界面文字直接写在源码里。
本汉化版新增了一个轻量翻译层：

- `src/common/Translation.h` / `Translation.cpp`：英文到中文的静态映射表与 `tr()` 函数
- 界面层在显示文字时调用 `tr()`，回调与查找仍使用英文原始键
- 是否翻译由环境变量 `GMSH_LANG` 控制，默认开启中文

这种方式的好处是**改动集中**，便于与官方新版本合并，也避免翻译破坏内部逻辑。

## 目录结构

| 目录 | 说明 |
|---|---|
| `gmsh-git-source/` | 源码（含汉化改动） |
| `gmsh-git-build/` | 构建目录，含 `gmsh.exe`、运行库 DLL 与中间文件 |
| `docs/images/` | 界面截图 |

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
  -DENABLE_OCC=OFF -DENABLE_FLTK=ON

cmake --build gmsh-git-build -j 8
```

> 链接前请确认没有正在运行的 `gmsh.exe`，否则会因文件被占用而链接失败。
> 可按需开启 `-DENABLE_OCC=ON` 获得 STEP/IGES 支持（需自行安装 OpenCASCADE）。

## 已知问题

- 5.0 仍属开发版，部分新功能可能不稳定，生产环境建议使用官方 4.15 稳定版
- 未启用 OpenCASCADE，因此不支持 STEP/IGES 等 CAD 格式导入
- 选项窗口中仍有少量条目保持英文

## 许可

源码来自 Gmsh 官方项目：<https://gitlab.onelab.info/gmsh/gmsh>

Gmsh 遵循 **GNU General Public License v2.0 or later**，详见 `gmsh-git-source/LICENSE.txt`。
本仓库仅包含界面汉化改动，同样以 GPL 授权发布。
