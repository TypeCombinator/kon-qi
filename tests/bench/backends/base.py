# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.


from abc import ABC, abstractmethod
from collections.abc import Sequence
from pathlib import Path


class Backend(ABC):
    """Interface implemented by each reflection library benchmarked."""

    LABEL: str
    SLUG: str
    STD = "c++20"

    def supports(self, kind: str, compiler: str) -> bool:
        return True

    def download(self) -> Path | None:
        return None

    def prepare(self, compiler: str) -> bool:
        return True

    def command_prefix(self) -> Sequence[str]:
        return []

    def command_suffix(self) -> Sequence[str]:
        return []

    @abstractmethod
    def extra_flags(self, kind: str) -> list[str]:
        raise NotImplementedError

    @abstractmethod
    def generate(self, kind: str, count: int, type_count: int, width: int = 5) -> str:
        raise NotImplementedError
