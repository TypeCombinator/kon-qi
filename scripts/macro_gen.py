#!/usr/bin/env python3
"""Regenerate kon/qi/detail/mcall_each.hpp and kon/qi/detail/mcall_va.inc."""

import argparse
from pathlib import Path

PROJECT_ROOT = Path(__file__).resolve().parents[1]
DETAIL_DIR = PROJECT_ROOT / "kon" / "qi" / "detail"

HEADER_GUARD = "MCALL_EACH_33C5277C_C5CA_4918_8492_168437E5A4A0"


def gen_call_each(limit: int) -> str:
    lines = [
        f"#ifndef {HEADER_GUARD}",
        f"#define {HEADER_GUARD}",
        "// clang-format off",
    ]
    for n in range(1, limit):
        params = ",".join(f"_{i}" for i in range(n))
        calls = ",".join(f"F(_{i})" for i in range(n))
        lines.append(f"#define KON_CALL_EACH{n}(F,{params}) {calls}")
    lines.append("#endif")
    return "\n".join(lines)


def gen_call_va(limit: int) -> str:
    lines = ["// clang-format off"]
    for n in range(1, limit):
        params = ",".join(f"_{i}" for i in range(n))
        lines.append(f"KON_CALL_VA({n},{params})")
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--limit", type=int, default=128, help="max arity (exclusive)")
    args = parser.parse_args()

    (DETAIL_DIR / "mcall_each.hpp").write_text(gen_call_each(args.limit) + "\n")
    (DETAIL_DIR / "mcall_va.inc").write_text(gen_call_va(args.limit) + "\n")
    print(f"Wrote {DETAIL_DIR / 'mcall_each.hpp'} and {DETAIL_DIR / 'mcall_va.inc'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
