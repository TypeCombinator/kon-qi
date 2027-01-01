# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.

import io
import shutil
import subprocess
import sys
import tarfile
from pathlib import Path

from backends.kon_qi import KonQiBackend

PROJECT_ROOT = Path(__file__).resolve().parents[3]
BASELINE_DIR = PROJECT_ROOT / "build" / "bench" / "baseline"


class BaselineBackend(KonQiBackend):
    LABEL = "kon::qi (baseline)"
    SLUG = "kon_baseline"

    def __init__(self, ref: str) -> None:
        super().__init__([PROJECT_ROOT])
        self.ref = ref
        self.short = ""

    @staticmethod
    def _is_complete(snapshot_dir: Path) -> bool:
        return (
            snapshot_dir.is_dir()
            and (snapshot_dir / "kon" / "qi" / "struct.hpp").is_file()
            and (snapshot_dir / "kon" / "qi" / "detail" / "mcall_va.inc").is_file()
        )

    def prepare(self, compiler: str) -> bool:
        resolve = subprocess.run(
            ["git", "rev-parse", "--verify", f"{self.ref}^{{commit}}"],
            capture_output=True,
            text=True,
            cwd=PROJECT_ROOT,
            check=False,
        )
        if resolve.returncode != 0:
            print(
                f"error: invalid baseline ref: {self.ref}\n{resolve.stderr.strip()}",
                file=sys.stderr,
            )
            return False

        commit = resolve.stdout.strip()
        self.short = subprocess.run(
            ["git", "rev-parse", "--short", commit],
            capture_output=True,
            text=True,
            cwd=PROJECT_ROOT,
            check=False,
        ).stdout.strip()
        snapshot_dir = BASELINE_DIR / self.short
        if not self._is_complete(snapshot_dir):
            archive = subprocess.run(
                ["git", "archive", "--format=tar", commit, "kon/qi"],
                capture_output=True,
                cwd=PROJECT_ROOT,
                check=False,
            )
            if archive.returncode != 0:
                print(
                    f"error: failed to archive baseline {self.ref}\n"
                    f"{archive.stderr.decode(errors='replace').strip()}",
                    file=sys.stderr,
                )
                return False

            tmp_dir = BASELINE_DIR / f"{self.short}.tmp"
            shutil.rmtree(tmp_dir, ignore_errors=True)
            tmp_dir.mkdir(parents=True, exist_ok=True)
            try:
                with tarfile.open(fileobj=io.BytesIO(archive.stdout)) as tf:
                    tf.extractall(tmp_dir, filter="data")
                if not self._is_complete(tmp_dir):
                    raise RuntimeError(f"incomplete baseline archive for {self.ref}")
                shutil.rmtree(snapshot_dir, ignore_errors=True)
                tmp_dir.replace(snapshot_dir)
            except (OSError, tarfile.TarError, RuntimeError) as exc:
                shutil.rmtree(tmp_dir, ignore_errors=True)
                print(
                    f"error: failed to extract baseline {self.ref}: {exc}",
                    file=sys.stderr,
                )
                return False

        self.include_roots = [snapshot_dir, PROJECT_ROOT]
        return True
