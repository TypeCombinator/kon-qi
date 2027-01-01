# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.

import shlex
import subprocess
from collections.abc import Sequence
from pathlib import Path

from backends.base import Backend
from backends.cpp26 import Cpp26Backend

PROJECT_ROOT = Path(__file__).resolve().parents[3]
CACHE_DIR = PROJECT_ROOT / "build" / "bench" / "std_module"


class Cpp26ModuleBackend(Backend):
    LABEL = "C++26 (module)"
    SLUG = "cpp26_module"
    STD = "c++26"

    def supports(self, kind: str, compiler: str) -> bool:
        return kind in ("enum", "struct")

    def prepare(self, compiler: str) -> bool:
        CACHE_DIR.mkdir(parents=True, exist_ok=True)
        stamp = CACHE_DIR / ".compiler"
        version = subprocess.run(
            [compiler, "--version"],
            capture_output=True,
            text=True,
            check=False,
        ).stdout
        key = f"{compiler}\n{version}"
        gcm = CACHE_DIR / "gcm.cache" / "std.gcm"
        cached = (
            gcm.is_file()
            and stamp.is_file()
            and stamp.read_text(encoding="utf-8") == key
        )
        if not cached:
            cmd = [
                compiler,
                "-std=c++26",
                "-fmodules",
                "-freflection",
                "-fmodule-only",
                "--compile-std-module",
                "-c",
            ]
            print(f"$ (cd {CACHE_DIR} && {shlex.join(cmd)})", flush=True)
            build = subprocess.run(cmd, cwd=CACHE_DIR, check=False)
            if build.returncode != 0:
                print(f"C++26 module probe: {compiler} -> disabled", flush=True)
                return False
            stamp.write_text(key, encoding="utf-8")

        probe = CACHE_DIR / "probe.cpp"
        probe.write_text(
            "import std;\n"
            "enum class E { a };\n"
            "constexpr std::meta::info info = ^^E;\n"
            "static_assert(std::meta::enumerators_of(info).size() == 1);\n"
            "static_assert(std::meta::identifier_of("
            'std::meta::enumerators_of(info)[0]) == "a");\n',
            encoding="utf-8",
        )
        result = subprocess.run(
            [
                compiler,
                "-std=c++26",
                "-fmodules",
                "-freflection",
                "-fsyntax-only",
                str(probe),
            ],
            cwd=CACHE_DIR,
            check=False,
            capture_output=True,
            text=True,
        )
        supported = result.returncode == 0
        state = "enabled" if supported else "disabled"
        print(f"C++26 module probe: {compiler} -> {state}", flush=True)
        return supported

    def extra_flags(self, kind: str) -> list[str]:
        return ["-fmodules", "-freflection"]

    def command_prefix(self) -> Sequence[str]:
        script = f'cd {shlex.quote(str(CACHE_DIR))} && exec "$@"'
        return ["sh", "-c", script, "sh"]

    def generate(self, kind: str, count: int, type_count: int, width: int = 5) -> str:
        if kind not in ("enum", "struct"):
            raise ValueError(f"unsupported benchmark kind: {kind}")
        lines = ["import std;", ""]
        if kind == "enum":
            lines += Cpp26Backend._generate_enum(count, type_count, width)
        else:
            lines += Cpp26Backend._generate_struct(count, type_count, width)
        return "\n".join(lines)
