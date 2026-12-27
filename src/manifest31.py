"""驰境数据清单。默认生成清单，--check 逐文件核对大小与 SHA-256。"""
from __future__ import annotations

import argparse
import hashlib
import os
import re
import stat
import sys
import tempfile
from pathlib import Path

NAME = "manifest31.txt"
MAXIMUM = 512 << 20
PATTERN = re.compile(r"[a-zA-Z0-9_-][a-zA-Z0-9_.-]{0,169}")


def check_name(file: str) -> None:
    if not PATTERN.fullmatch(file) or ".." in file or file.casefold() == NAME:
        raise ValueError(f"无法将文件列入清单 {file!r}")


def inventory(root: Path) -> dict[str, Path]:
    paths: dict[str, Path] = {}
    seen = set()
    for p in sorted(root.iterdir(), key=lambda v: v.name.lower()):
        if p.name == NAME:
            continue
        check_name(p.name)
        if p.is_symlink() or not p.is_file() or getattr(p.stat(), "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT:
            raise ValueError(f"资源必须是目录内的普通文件 {p}")
        if p.name.lower() in seen:
            raise ValueError(f"文件名仅大小写不同 {p}")
        if not 0 < p.stat().st_size <= MAXIMUM:
            raise ValueError(f"文件为空或超过单文件 512 MiB 上限 {p}")
        if p.suffix.lower() == ".txt" and p.stat().st_size > (2 << 20):
            raise ValueError(f"文本清单或参数文件超过 2 MiB 上限 {p}")
        seen.add(p.name.lower())
        paths[p.name] = p
    if not 0 < len(paths) <= 40000:
        raise ValueError("资源目录为空或文件过多")
    return paths


def load(path: Path) -> dict[str, tuple[int, str]]:
    if path.stat().st_size > (4 << 20):
        raise ValueError("清单长度超过 4 MiB")
    lines = path.read_text("ascii").splitlines()
    if not lines or lines[0] != f"CHIJING31 1 {len(lines)-1}" or len(lines) < 2:
        raise ValueError(f"清单版本或行数错误 {path}")
    result = {}
    for row in lines[1:]:
        n, sha, name = row.split()
        check_name(name)
        if name in result or not 0 < int(n) <= MAXIMUM or not re.fullmatch("[0-9a-f]{64}", sha):
            raise ValueError(f"清单条目无效 {name}")
        result[name] = (int(n), sha)
    return result


def digest(path: Path) -> tuple[int, str]:
    meta = path.stat()
    with path.open("rb") as f:
        checksum = hashlib.file_digest(f, "sha256").hexdigest()
    after = path.stat()
    if meta.st_size != after.st_size or meta.st_mtime_ns != after.st_mtime_ns:
        raise ValueError(f"校验时文件发生变化 {path}，请在构建结束后重试")
    return meta.st_size, checksum


def save(path: Path, lines: list[str]) -> None:
    blob = ("\n".join(lines) + "\n").encode("ascii")
    if len(blob) > (4 << 20):
        raise ValueError("清单超过 4 MiB")
    temp = None
    try:
        with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
            temp = Path(f.name)
            f.write(blob)
            f.flush()
            os.fsync(f.fileno())
        os.replace(temp, path)
    finally:
        if temp is not None:
            temp.unlink(missing_ok=True)


def run(root: Path, target: Path, check: bool) -> int:
    files = inventory(root)
    if not check and target.parent.resolve() == root.resolve() and target.name != NAME:
        raise ValueError("自定义清单请放在 data 目录外")
    if check:
        required = load(target)
        if missing := required.keys()-files.keys():
            raise ValueError("缺失文件 " + ", ".join(sorted(missing)))
        if extra := files.keys()-required.keys():
            raise ValueError("未登记文件 " + ", ".join(sorted(extra)))
    total = 0
    lines = [f"CHIJING31 1 {len(files)}"]
    for name, file in files.items():
        if check and file.stat().st_size != required[name][0]:
            raise ValueError(f"长度不符 {name}")
        n, sha = digest(file)
        if check and (n, sha) != required[name]:
            raise ValueError(f"校验不符 {name}")
        total += n
        lines.append(f"{n} {sha} {name}")
    if not check:
        save(target, lines)
    print("验证通过" if check else "已生成", target, len(files), "个文件", total, "字节")
    return 0


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("data", type=Path)
    cli.add_argument("--check", action="store_true", help="只读校验，遇到缺失、额外或损坏的文件时失败")
    cli.add_argument("--manifest", type=Path, help="自定义清单位置，默认在资源目录内生成 manifest31.txt")
    args = cli.parse_args()
    try:
        sys.exit(run(args.data, args.manifest or args.data / NAME, args.check))
    except (OSError, ValueError) as error:
        print(f"清单错误　{error}", file=sys.stderr)
        sys.exit(1)
