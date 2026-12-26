# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.

add_library(kon-qi INTERFACE)

target_include_directories(kon-qi INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/..)

if(MSVC)
  target_compile_options(kon-qi INTERFACE /utf-8 /Zc:preprocessor)
endif()

target_compile_definitions(kon-qi
  INTERFACE
    $<IF:$<BOOL:${KON_QI_ENABLE_INLINE_ADDON}>,KON_QI_ENABLE_INLINE_ADDON,>
)

add_library(kon::qi ALIAS kon-qi)