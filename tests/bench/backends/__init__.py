# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.


from backends.base import Backend
from backends.cpp26 import Cpp26Backend
from backends.cpp26_header_unit import Cpp26HeaderUnitBackend
from backends.cpp26_module import Cpp26ModuleBackend
from backends.kon_qi import KonQiBackend
from backends.qlibs import QlLibsBackend

BACKENDS: tuple[Backend, ...] = (
    KonQiBackend(),
    QlLibsBackend(),
    Cpp26Backend(),
    Cpp26ModuleBackend(),
    Cpp26HeaderUnitBackend(),
)
