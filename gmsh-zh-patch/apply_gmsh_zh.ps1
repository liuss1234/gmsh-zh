<#
 将 Gmsh 汉化补丁应用到一份新的上游源码目录。

 用法：
   powershell -ExecutionPolicy Bypass -File .\apply_gmsh_zh.ps1 -Target D:\gmsh-new\gmsh-git-source
   powershell -ExecutionPolicy Bypass -File .\apply_gmsh_zh.ps1 -Target D:\gmsh-new\gmsh-git-source -Check

 参数：
   -Target  新版 Gmsh 源码根目录（其中应有 src\common 和 src\fltk）
   -Patch   补丁文件，默认是本脚本同目录的 gmsh-zh.patch
   -Check   只检查补丁能否干净应用，不写入文件
#>
param(
  [Parameter(Mandatory = $true)][string]$Target,
  [string]$Patch = '',
  [switch]$Check
)

$ErrorActionPreference = 'Stop'
if([string]::IsNullOrEmpty($Patch)) {
  $Patch = Join-Path $PSScriptRoot 'gmsh-zh.patch'
}
$Target = (Resolve-Path $Target).Path
if(-not (Test-Path (Join-Path $Target 'src\common'))) {
  throw "目标目录不是 Gmsh 源码根目录（缺少 src\common）：$Target"
}
if(-not (Test-Path $Patch)) {
  throw "补丁文件不存在：$Patch"
}

$git = Get-Command git.exe -ErrorAction SilentlyContinue
if($null -ne $git) {
  & git -C $Target -c core.autocrlf=false apply --check $Patch
  if($LASTEXITCODE -ne 0) {
    throw '补丁无法干净应用（上游改动可能冲突）。请查看上方 git apply 的错误信息。'
  }
  if($Check) {
    Write-Host '补丁检查通过（git apply --check）。'
    exit 0
  }
  & git -C $Target -c core.autocrlf=false apply $Patch
  if($LASTEXITCODE -ne 0) { throw 'git apply 失败。' }
  Write-Host '补丁已应用（git apply）。'
}
else {
  $pt = Get-Command patch.exe -ErrorAction SilentlyContinue
  if($null -eq $pt) {
    throw '未找到 git 或 patch.exe。请安装 Git，或在 MSYS2 的 shell 中运行。'
  }
  Push-Location $Target
  try {
    & patch -p1 --dry-run -N -i $Patch
    if($LASTEXITCODE -ne 0) {
      throw '补丁无法干净应用（dry-run 失败）。'
    }
    if($Check) {
      Write-Host '补丁检查通过（patch --dry-run）。'
      exit 0
    }
    & patch -p1 -N -i $Patch
    if($LASTEXITCODE -ne 0) { throw 'patch 应用失败，请检查 .rej 文件。' }
    Write-Host '补丁已应用（patch）。'
  }
  finally {
    Pop-Location
  }
}

Write-Host ''
Write-Host '下一步：用 MSYS2 UCRT64 环境重新配置并编译，例如：'
Write-Host '  cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release'
Write-Host '  cmake --build build'
Write-Host '首次编译前请确认依赖（FLTK、GMP、...）已安装，并重新运行 CMake 以拾取新增的 Translation.cpp。'
