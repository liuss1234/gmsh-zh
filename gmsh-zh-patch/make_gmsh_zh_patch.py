# -*- coding: utf-8 -*-
"""
生成 Gmsh 汉化补丁：对比“干净的上游源码”和“已汉化的源码”，
把所有差异写成一个 unified diff，供 apply_gmsh_zh.ps1 应用到新版本。

用法：
    py make_gmsh_zh_patch.py --base <干净上游源码目录> \
                             [--current <已汉化源码目录>] \
                             [--out gmsh-zh.patch]

--current 默认为本脚本上一级目录的 gmsh-git-source，
--out     默认为本脚本同目录的 gmsh-zh.patch。
只比较 src/ 目录（汉化改动都在这里），忽略构建产物。
"""
import argparse
import difflib
import os
import sys

ROOT = os.path.dirname(os.path.abspath(__file__))
PARENT = os.path.dirname(ROOT)
DEFAULT_CURRENT = os.path.join(PARENT, 'gmsh-git-source')

SKIP_DIRS = {'.git', 'build', 'CMakeFiles', '.cache'}
SKIP_EXTS = {'.o', '.obj', '.a', '.lib', '.dll', '.exe', '.pdb', '.ilk',
             '.log', '.zip', '.tgz', '.tar', '.gz', '.png', '.jpg', '.pdf'}


def files(root):
    out = {}
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
        for name in filenames:
            if os.path.splitext(name)[1].lower() in SKIP_EXTS:
                continue
            full = os.path.join(dirpath, name)
            out[os.path.relpath(full, root).replace('\\', '/')] = full
    return out


def read_lines(path):
    with open(path, 'r', encoding='utf-8', errors='replace', newline='') as f:
        return f.readlines()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--base', required=True, help='干净的上游源码目录')
    ap.add_argument('--current', default=DEFAULT_CURRENT,
                    help='已汉化的源码目录（默认 %(default)s）')
    ap.add_argument('--out', default=os.path.join(ROOT, 'gmsh-zh.patch'))
    args = ap.parse_args()

    base = os.path.join(args.base, 'src')
    cur = os.path.join(args.current, 'src')
    for d in (base, cur):
        if not os.path.isdir(d):
            sys.exit('找不到目录: ' + d)

    bf, cf = files(base), files(cur)
    changed = []
    for rel in sorted(set(bf) | set(cf)):
        bp, cp = bf.get(rel), cf.get(rel)
        if bp and cp:
            with open(bp, 'rb') as f1, open(cp, 'rb') as f2:
                if f1.read() == f2.read():
                    continue
        changed.append(rel)

    chunks = []
    for rel in changed:
        old = read_lines(bf[rel]) if rel in bf else []
        new = read_lines(cf[rel]) if rel in cf else []
        fromfile = 'a/src/' + rel if rel in bf else '/dev/null'
        tofile = 'b/src/' + rel if rel in cf else '/dev/null'
        diff = difflib.unified_diff(old, new, fromfile=fromfile,
                                    tofile=tofile, n=3, lineterm='\n')
        chunks.append(''.join(diff))

    with open(args.out, 'w', encoding='utf-8', newline='\n') as f:
        f.write(''.join(chunks))

    print('changed files: %d' % len(changed))
    for rel in changed:
        print('  ' + rel)
    print('patch: ' + args.out)


if __name__ == '__main__':
    main()
