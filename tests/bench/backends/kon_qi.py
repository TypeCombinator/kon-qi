# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.


from collections.abc import Sequence
from pathlib import Path

from backends.base import Backend

PROJECT_ROOT = Path(__file__).resolve().parents[3]


class KonQiBackend(Backend):
    LABEL = "kon::qi"
    SLUG = "kon"
    STD = "c++20"

    def __init__(self, include_roots: Sequence[Path] | None = None) -> None:
        self.include_roots = list(include_roots) if include_roots else [PROJECT_ROOT]

    def extra_flags(self, kind: str) -> list[str]:
        return [f"-I{root}" for root in self.include_roots]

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
        lines = ["#include <kon/qi/enum.hpp>", ""]
        for e in range(type_count):
            name = f"bench_enum_{e}"
            lines += [
                f"enum class {name} : int {{",
                f"    {values}",
                "};",
                "",
                "template <>",
                f"struct kon::qi::addon_register<{name}> {{",
                f"    using kq_host_type = {name};",
                f"    static constexpr int kq_value_ranges[][2] = {{{{0, {max_val}}}}};",
                "};",
                "",
                f"using minfo_{e} = kon::qi::reflect_e<{name}>;",
                f"static_assert(minfo_{e}::size() == {count});",
            ]
            for i in range(count):
                lines.append(
                    f"static_assert(minfo_{e}::to_name({name}::{prefix}{i}) "
                    f'== std::string_view{{"{prefix}{i}"}});'
                )
            lines.append("")
        return "\n".join(lines)

    @staticmethod
    def _generate_struct(count: int, type_count: int, width: int = 5) -> str:
        prefix = "m" * width
        lines = ["#include <kon/qi/struct.hpp>", ""]
        for s in range(type_count):
            name = f"bench_struct_{s}"
            lines += [
                f"struct {name} {{",
                *[f"    int {prefix}{i};" for i in range(count)],
                "};",
                "",
                f"using minfo_{s} = kon::qi::reflect_c<{name}>;",
                f"static_assert(minfo_{s}::size() == {count});",
            ]
            for i in range(count):
                lines.append(
                    f"static_assert(minfo_{s}::member_name<{i}>() "
                    f'== std::string_view{{"{prefix}{i}"}});'
                )
            lines.append(f"constexpr {name} obj_{s}{{}};")
            for i in range(count):
                lines.append(
                    f"static_assert(minfo_{s}::member_get<{i}>(obj_{s}) == 0);"
                )
            lines.append("")
        return "\n".join(lines)
