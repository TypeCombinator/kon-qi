# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.

import shlex
import subprocess
from pathlib import Path

from backends.base import Backend

PROJECT_ROOT = Path(__file__).resolve().parents[3]


class Cpp26Backend(Backend):
    LABEL = "C++26"
    SLUG = "cpp26"
    STD = "c++26"

    def supports(self, kind: str, compiler: str) -> bool:
        return kind in ("enum", "struct")

    def prepare(self, compiler: str) -> bool:
        source = (
            "#include <meta>\n"
            "enum class E { a };\n"
            "constexpr std::meta::info info = ^^E;\n"
            "static_assert(std::meta::enumerators_of(info).size() == 1);\n"
            "static_assert(std::meta::identifier_of("
            'std::meta::enumerators_of(info)[0]) == "a");\n'
        )
        probe_cmd = shlex.join(
            [
                compiler,
                "-std=c++26",
                "-fsyntax-only",
                "-freflection",
                "-x",
                "c++",
                "-",
            ]
        )
        result = subprocess.run(
            probe_cmd,
            shell=True,
            check=False,
            input=source,
            capture_output=True,
            text=True,
            cwd=PROJECT_ROOT,
        )
        supported = result.returncode == 0
        state = "enabled" if supported else "disabled"
        print(f"C++26 reflection probe: {compiler} -> {state}", flush=True)
        return supported

    def extra_flags(self, kind: str) -> list[str]:
        return ["-freflection"]

    def generate(self, kind: str, count: int, type_count: int, width: int = 5) -> str:
        lines = ["#include <meta>", ""]
        if kind == "enum":
            lines += self._generate_enum(count, type_count, width)
        elif kind == "struct":
            lines += self._generate_struct(count, type_count, width)
        else:
            raise ValueError(f"unsupported benchmark kind: {kind}")
        return "\n".join(lines)

    @staticmethod
    def _generate_enum(count: int, type_count: int, width: int = 5) -> list[str]:
        prefix = "v" * width
        values = ", ".join(f"{prefix}{i}" for i in range(count))
        lines: list[str] = []
        for e in range(type_count):
            name = f"bench_enum_{e}"
            lines += [
                f"enum class {name} : int {{",
                f"    {values}",
                "};",
                "",
                f"constexpr std::meta::info info_{e} = ^^{name};",
                (
                    f"constexpr auto enumerators_{e} = "
                    f"std::define_static_array(std::meta::enumerators_of(info_{e}));"
                ),
                "",
                "template <std::size_t I>",
                f"consteval std::string_view name_{e}() noexcept {{",
                f"    return std::meta::identifier_of(enumerators_{e}[I]);",
                "}",
                "",
                f"static_assert(enumerators_{e}.size() == {count});",
            ]
            for i in range(count):
                lines.append(
                    f'static_assert(name_{e}<{i}>() == std::string_view{{"{prefix}{i}"}});'
                )
            lines.append("")
        return lines

    @staticmethod
    def _generate_struct(count: int, type_count: int, width: int = 5) -> list[str]:
        prefix = "m" * width
        decls = [f"int {prefix}{i};" for i in range(count)]
        lines: list[str] = []
        for s in range(type_count):
            name = f"bench_struct_{s}"
            lines += [
                f"struct {name} {{",
                *(f"    {d}" for d in decls),
                "};",
                "",
                f"constexpr std::meta::info info_{s} = ^^{name};",
                f"constexpr auto ctx_{s} = std::meta::access_context::unchecked();",
                (
                    f"constexpr auto members_{s} = std::define_static_array("
                    f"std::meta::nonstatic_data_members_of(info_{s}, ctx_{s}));"
                ),
                "",
                "template <std::size_t I>",
                f"consteval std::string_view member_name_{s}() noexcept {{",
                f"    return std::meta::identifier_of(members_{s}[I]);",
                "}",
                "",
                "template <std::size_t I>",
                f"consteval decltype(auto) member_get_{s}(const {name}& obj) noexcept {{",
                f"    return obj.[:members_{s}[I]:];",
                "}",
                "",
                f"static_assert(members_{s}.size() == {count});",
            ]
            for i in range(count):
                lines.append(
                    f'static_assert(member_name_{s}<{i}>() == std::string_view{{"{prefix}{i}"}});'
                )
            lines.append(f"constexpr {name} obj_{s}{{}};")
            for i in range(count):
                lines.append(f"static_assert(member_get_{s}<{i}>(obj_{s}) == 0);")
            lines.append("")
        return lines
