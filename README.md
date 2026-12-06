# gmsh-zh — Gmsh 5.0-git 中文界面汉化

基于 Gmsh 官方 5.0.0-git 开发版源码（`5.0.0-git-73f890895`）制作的界面汉化版本，
包含**修改后的源码**与**完整构建产物**。

## 目录结构

| 目录 | 说明 |
|---|---|
| `gmsh-git-source/` | Gmsh 5.0-git 源码（含汉化修改） |
| `gmsh-git-build/` | CMake + Ninja 构建目录，含 `gmsh.exe` 与全部中间文件 |

## 汉化改动

汉化为**直接修改源码中的界面字符串**（Gmsh 本身没有 i18n/gettext 机制）：

| 文件 | 改动 |
|---|---|
| `src/common/Actions.cpp` | 菜单、工具栏、状态栏、提示语的标签与说明翻译为中文，共替换 349 处 |
| `src/fltk/graphicWindow.cpp` | 同步修改按英文菜单路径查找的代码（如 `File/Quit` → `文件/退出`） |

原文件备份：`src/common/Actions.cpp.bak`。

### 说明

- 面板、菜单、提示语为中文；`Geometry`、`Mesh`、`Point`、`Box` 等**脚本关键字保持英文**，
  避免破坏 `.geo` 文件解析。
- 选项对话框中的选项名与说明（`src/common/DefaultOptions.h`）未翻译。
- 中文渲染依赖系统字体：`General.GraphicsFontEngine` 设为 `Embedded` 时仅英文字体，
  `StringTexture` / `Native` 可显示中文。

## 构建环境

- MSYS2 UCRT64：GCC 16.2.0
- CMake 4.x + Ninja
- FLTK 1.4.5（`mingw-w64-ucrt-x86_64-fltk`）
- OpenCASCADE 关闭（`ENABLE_OCC=OFF`）

构建命令：

```powershell
cmake -S gmsh-git-source -B gmsh-git-build -G Ninja `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_C_COMPILER='C:/msys64/ucrt64/bin/gcc.exe' `
  -DCMAKE_CXX_COMPILER='C:/msys64/ucrt64/bin/g++.exe' `
  -DENABLE_OCC=OFF -DENABLE_FLTK=ON
cmake --build gmsh-git-build -j 8
```

运行 `gmsh-git-build/gmsh.exe` 时需要同目录下的 MinGW 运行时 DLL
（`libstdc++-6.dll`、`libgcc_s_seh-1.dll`、`libwinpthread-1.dll`、`libfltk-1.4.dll` 等）。

## 许可

源码来自 Gmsh 官方项目：<https://gitlab.onelab.info/gmsh/gmsh>，
遵循 **GNU General Public License v2.0 or later**（见 `gmsh-git-source/LICENSE.txt`）。
本仓库仅为界面汉化改动，同样遵循 GPL。
