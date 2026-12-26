#!/usr/bin/env python3
import argparse
import subprocess
from collections.abc import Sequence

from build import PROJECT_ROOT

SPDX_LICENSE = "MPL-2.0"
TEMPLATE = "kon-qi"

# Source directories annotated with `license.py add`; generated files under
# `kon/qi/detail` are excluded and covered by REUSE.toml instead.
ADD_TARGETS = ("examples", "kon", "tests/unit")
EXCLUDE_PARTS = ("kon/qi/detail",)


class License:
    """Manage project licenses with the REUSE tool."""

    @staticmethod
    def _run_subprocess(cmd: list[str]) -> int:
        """Print the command line and execute it from the project root."""
        print(f"$ {' '.join(cmd)}", flush=True)
        return subprocess.run(cmd, check=False, cwd=PROJECT_ROOT).returncode

    def add(self) -> int:
        """Add SPDX license headers to the configured source directories."""
        sources = []
        for target in ADD_TARGETS:
            for path in (PROJECT_ROOT / target).rglob("*"):
                if not path.is_file():
                    continue
                rel = path.relative_to(PROJECT_ROOT).as_posix()
                if any(rel == ex or rel.startswith(f"{ex}/") for ex in EXCLUDE_PARTS):
                    continue
                sources.append(rel)
        return self._run_subprocess(
            [
                "reuse",
                "annotate",
                "--replace-license",
                "--license",
                SPDX_LICENSE,
                "--year",
                "2026",
                "--copyright",
                "TypeCombinator <typecombinator@foxmail.com>",
                "--template",
                TEMPLATE,
                *sources,
            ]
        )

    def download(self) -> int:
        """Download the project license into root LICENSE and the REUSE LICENSES/ copy."""
        rc = self._run_subprocess(
            ["reuse", "download", "--output", "LICENSE", SPDX_LICENSE]
        )
        if rc != 0:
            return rc
        return self._run_subprocess(
            [
                "reuse",
                "download",
                "--output",
                f"LICENSES/{SPDX_LICENSE}.txt",
                SPDX_LICENSE,
            ]
        )

    def lint(self) -> int:
        """Check REUSE compliance."""
        return self._run_subprocess(["reuse", "lint"])


ACTIONS = {
    "add": "add SPDX license headers to sources",
    "download": "download LICENSE and LICENSES/MPL-2.0.txt",
    "lint": "check REUSE compliance",
}


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Manage project licenses with the REUSE tool.",
        formatter_class=argparse.ArgumentDefaultsHelpFormatter,
    )
    subparsers = parser.add_subparsers(dest="action", required=True, metavar="action")
    for action, help_text in ACTIONS.items():
        subparsers.add_parser(action, help=help_text)
    args = parser.parse_args(argv)

    return getattr(License(), args.action)()


if __name__ == "__main__":
    raise SystemExit(main())
