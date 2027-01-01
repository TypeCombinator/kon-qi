#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.


import argparse
import json
import re
import shlex
import shutil
import subprocess
import sys
from collections.abc import Sequence
from pathlib import Path

from backends import BACKENDS
from backends.base import Backend
from backends.baseline import BaselineBackend
from backends.kon_qi import KonQiBackend

PROJECT_ROOT = Path(__file__).resolve().parents[2]
BENCH_DIR = Path(__file__).resolve().parent


class ReflectBench:
    """Run compile-time reflection benchmarks across enabled backends."""

    def __init__(
        self,
        kind: str,
        unit_label: str,
        compiler: str,
        values: Sequence[int],
        runs: int,
        warmup: int,
        type_count: int,
        width: int = 5,
        baseline_ref: str | None = None,
    ) -> None:
        self.kind = kind
        self.unit_label = unit_label
        self.gen_dir = BENCH_DIR / kind
        self.compiler = compiler
        self.values = list(values)
        self.runs = runs
        self.warmup = warmup
        self.type_count = type_count
        self.width = width
        self.baseline_ref = baseline_ref
        self.baseline_short = ""
        if baseline_ref is None:
            self.backends = [b for b in BACKENDS if b.supports(kind, compiler)]
        else:
            self.backends = [KonQiBackend(), BaselineBackend(baseline_ref)]

    @staticmethod
    def _compiler_display_name(compiler: str) -> str:
        """Return a short compiler family name and version, e.g. 'g++ 16.2.0'."""
        raw = subprocess.run(
            [compiler, "--version"],
            capture_output=True,
            text=True,
            check=False,
        ).stdout
        first = raw.splitlines()[0] if raw else ""
        match = re.search(r"\d+\.\d+(?:\.\d+)?", first)
        version = match.group(0) if match else ""

        name = Path(compiler).name
        if "clang-cl" in name:
            family = "clang-cl"
        elif "clang" in name:
            family = "clang++"
        elif "g++" in name or "gcc" in name:
            family = "g++"
        else:
            family = name

        return f"{family} {version}".strip()

    @staticmethod
    def _parse_values(text: str) -> list[int]:
        values = [int(item) for item in text.split(",") if item.strip()]
        if not values or any(v < 0 for v in values):
            raise argparse.ArgumentTypeError(
                "values must be non-negative integers separated by commas"
            )
        return values

    @staticmethod
    def _run_subprocess(cmd: list[str]) -> int:
        print(f"$ {shlex.join(cmd)}", flush=True)
        return subprocess.run(cmd, check=False, cwd=PROJECT_ROOT).returncode

    @staticmethod
    def _check_compiles(cmd: str) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            cmd,
            shell=True,
            check=False,
            cwd=PROJECT_ROOT,
            capture_output=True,
            text=True,
        )

    def _compile_cmd(self, backend: Backend, source: Path) -> str:
        compile_cmd = [
            self.compiler,
            f"-std={backend.STD}",
            "-fsyntax-only",
            *backend.extra_flags(self.kind),
            str(source),
        ]
        cmd = [
            *backend.command_prefix(),
            *compile_cmd,
            *backend.command_suffix(),
        ]
        return shlex.join(cmd)

    @staticmethod
    def _result_median_seconds(result: dict) -> float:
        """Read the median wall-clock time from a hyperfine JSON result."""
        # hyperfine 2.x nests stats under `summary`; older versions put scalar
        # fields like `median` at the top level.
        summary = result.get("summary", {})
        wall = summary.get("time_wall_clock", result)
        if "median" in wall:
            return float(wall["median"])
        # Fall back to the raw measurements if no summary is available.
        measurements = result.get("measurements", [])
        values = sorted(m["time_wall_clock"]["value"] for m in measurements)
        return values[len(values) // 2]

    def _write_sources(self, count: int) -> dict[Backend, Path]:
        self.gen_dir.mkdir(parents=True, exist_ok=True)
        sources = {}
        for backend in self.backends:
            src = self.gen_dir / f"{backend.SLUG}_{count}.cpp"
            src.write_text(
                backend.generate(self.kind, count, self.type_count, self.width)
            )
            sources[backend] = src
        return sources

    def _bench_once(self, count: int) -> tuple[float, ...] | None:
        sources = self._write_sources(count)
        commands = [(b.LABEL, self._compile_cmd(b, sources[b])) for b in self.backends]
        slugs = "_".join(b.SLUG for b in self.backends)
        safe_name = Path(self.compiler).name.replace(".", "_")
        export_json = self.gen_dir / f"hyperfine_{slugs}_{safe_name}_{count}.json"

        check_kon = self._check_compiles(commands[0][1])
        if check_kon.returncode != 0:
            src = sources[self.backends[0]]
            print(
                f"error: {self.compiler} failed to compile {src}\n{check_kon.stderr}",
                file=sys.stderr,
            )
            return None
        for label, cmd in commands[1:]:
            check = self._check_compiles(cmd)
            if check.returncode != 0:
                print(
                    f"warning: {label} cannot compile {count} "
                    f"{self.unit_label.lower()}; skipping\n{check.stderr}",
                    file=sys.stderr,
                )
                return None

        args = [
            "hyperfine",
            "--warmup",
            str(self.warmup),
            "--runs",
            str(self.runs),
            "--export-json",
            str(export_json),
        ]
        for label, _ in commands:
            args += ["--command-name", label]
        args += [cmd for _, cmd in commands]

        if self._run_subprocess(args) != 0:
            return None
        data = json.loads(export_json.read_text())
        return tuple(self._result_median_seconds(r) * 1000 for r in data["results"])

    def _print_table(self, rows: list[tuple[int, tuple[float, ...]]]) -> None:
        header = [
            self.unit_label,
            *(b.LABEL for b in self.backends),
        ]
        body = [
            [
                f"{count}×{self.type_count}",
                f"{times[0]:.2f}",
                *(
                    f"{ms:.2f}" if times[0] <= 0 else f"{ms:.2f} ({ms / times[0]:.2f})"
                    for ms in times[1:]
                ),
            ]
            for count, times in rows
        ]

        widths = [max(len(r[i]) for r in (header, *body)) for i in range(len(header))]
        for row in (header, ["-" * w for w in widths], *body):
            cells = (c.ljust(w) for c, w in zip(row, widths))
            print("| " + " | ".join(cells) + " |")

    def run(self) -> int:
        if not self.backends:
            return 1
        if shutil.which(self.compiler) is None:
            print(f"error: compiler not found: {self.compiler}", file=sys.stderr)
            return 1
        enabled = []
        for backend in self.backends:
            backend.download()
            if backend.prepare(self.compiler):
                enabled.append(backend)
                if isinstance(backend, BaselineBackend):
                    self.baseline_short = backend.short
            elif self.baseline_ref is not None and isinstance(backend, BaselineBackend):
                return 1
        self.backends = enabled
        rows = []
        failed = False
        for count in self.values:
            result = self._bench_once(count)
            if result is not None:
                rows.append((count, result))
            else:
                failed = True
        if not rows:
            print("no successful benchmark results", file=sys.stderr)
            return 1
        print()
        print(f"Compiler: {self._compiler_display_name(self.compiler)} (time unit: ms)")
        if self.baseline_ref is not None:
            print(f"Baseline: {self.baseline_ref} ({self.baseline_short})")
        print()
        self._print_table(rows)
        return 1 if failed else 0


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Compile-time benchmarks for kon::qi.",
        formatter_class=argparse.ArgumentDefaultsHelpFormatter,
    )
    subparsers = parser.add_subparsers(dest="command", required=True, metavar="command")
    enum_parser = subparsers.add_parser(
        "enum",
        help="compare enum reflection compile time",
    )
    struct_parser = subparsers.add_parser(
        "struct",
        help="compare struct reflection compile time",
    )
    for sub_parser, type_help, values_help in (
        (
            enum_parser,
            "number of enum types generated per translation unit",
            "comma-separated enumerator counts",
        ),
        (
            struct_parser,
            "number of struct types generated per translation unit",
            "comma-separated member counts",
        ),
    ):
        sub_parser.add_argument(
            "-c",
            "--compiler",
            default="g++",
            help="compiler to benchmark",
        )
        sub_parser.add_argument(
            "--values",
            type=ReflectBench._parse_values,
            default=ReflectBench._parse_values("4,8,16,32"),
            help=values_help,
        )
        sub_parser.add_argument(
            "--runs",
            type=int,
            default=10,
            help="hyperfine runs per command",
        )
        sub_parser.add_argument(
            "--warmup",
            type=int,
            default=2,
            help="hyperfine warmup runs per command",
        )
        sub_parser.add_argument(
            "-w",
            "--width",
            type=int,
            default=5,
            help="name prefix width ('m' count for struct members, 'v' count for enumerators)",
        )
        sub_parser.add_argument(
            "-b",
            "--baseline-ref",
            default=None,
            help=(
                "git revision (e.g. HEAD, HEAD~3, commit hash) to compare against "
                "working tree and disable other backends"
            ),
        )
        sub_parser.add_argument(
            "--count",
            dest="type_count",
            type=int,
            default=1,
            help=type_help,
        )
    args = parser.parse_args(argv)
    if args.command == "enum":
        return ReflectBench(
            "enum",
            "Enums",
            args.compiler,
            args.values,
            args.runs,
            args.warmup,
            args.type_count,
            args.width,
            args.baseline_ref,
        ).run()
    if args.command == "struct":
        return ReflectBench(
            "struct",
            "Members",
            args.compiler,
            args.values,
            args.runs,
            args.warmup,
            args.type_count,
            args.width,
            args.baseline_ref,
        ).run()
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
