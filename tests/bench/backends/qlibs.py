# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.


import sys
import urllib.request
from http.client import HTTPException
from pathlib import Path
from urllib.error import URLError

from backends.base import Backend

PROJECT_ROOT = Path(__file__).resolve().parents[3]
DEPS_DIR = PROJECT_ROOT / "build" / "bench" / "deps"
QLIBS_URL = "https://raw.githubusercontent.com/qlibs/reflect/v1.2.6/reflect"
QLIBS_HEADER = DEPS_DIR / "reflect"


class QlLibsBackend(Backend):
    LABEL = "qlibs/reflect"
    SLUG = "qlibs"
    STD = "c++20"

    def download(self) -> Path:
        """Download the qlibs/reflect single header into build/bench/deps."""
        if QLIBS_HEADER.is_file():
            return QLIBS_HEADER
        DEPS_DIR.mkdir(parents=True, exist_ok=True)
        print(f"downloading {QLIBS_URL} -> {QLIBS_HEADER}", flush=True)
        tmp = QLIBS_HEADER.with_suffix(".tmp")
        try:
            urllib.request.urlretrieve(QLIBS_URL, tmp)
            tmp.replace(QLIBS_HEADER)
        except (OSError, HTTPException, URLError) as e:
            tmp.unlink(missing_ok=True)
            print(
                f"error: failed to download qlibs/reflect: {e}\n"
                "hint: enable the proxy with `source ~/proxy_ctrl on` and retry",
                file=sys.stderr,
            )
            raise SystemExit(1) from e
        return QLIBS_HEADER

    def extra_flags(self, kind: str) -> list[str]:
        return [f"-I{QLIBS_HEADER.parent}", "-DNTEST"]

    def generate(self, kind: str, count: int, type_count: int, width: int = 5) -> str:
        if kind == "enum":
            return self._generate_enum(count, type_count, width)
        if kind == "struct":
            return self._generate_struct(count, type_count, width)
        raise ValueError(f"unsupported benchmark kind: {kind}")

    @staticmethod
    def _generate_enum(count: int, type_count: int, width: int = 5) -> str:
        prefix = "v" * width
        values = ", ".join(f"{prefix}{i}" for i in range(count))
        max_val = count + 3
        lines = ["#include <reflect>", ""]
        for e in range(type_count):
            name = f"bench_enum_{e}"
            lines += [
                f"enum class {name} : int {{",
                f"    {values}",
                "};",
                "",
            ]
            for i in range(count):
                lines.append(
                    f'static_assert(reflect::enum_name<{name}, "", 0, {max_val}>'
                    f'({name}::{prefix}{i}) == "{prefix}{i}");'
                )
            lines.append("")
        return "\n".join(lines)

    @staticmethod
    def _generate_struct(count: int, type_count: int, width: int = 5) -> str:
        prefix = "m" * width
        lines = ["#include <reflect>", ""]
        for s in range(type_count):
            name = f"bench_struct_{s}"
            lines += [
                f"struct {name} {{",
                *[f"    int {prefix}{i};" for i in range(count)],
                "};",
                "",
                f"static_assert(reflect::size<{name}>() == {count});",
            ]
            for i in range(count):
                lines.append(
                    f'static_assert(reflect::member_name<{i}, {name}>() == "{prefix}{i}");'
                )
            lines.append(f"constexpr {name} obj_{s}{{}};")
            for i in range(count):
                lines.append(f"static_assert(reflect::get<{i}>(obj_{s}) == 0);")
            lines.append("")
        return "\n".join(lines)
