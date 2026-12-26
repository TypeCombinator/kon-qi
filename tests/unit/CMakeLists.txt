# SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
# SPDX-License-Identifier: MPL-2.0
#
# This project is licensed under the Mozilla Public License 2.0.
# Please see the accompanying LICENSE file in this project root
# or https://spdx.org/licenses/MPL-2.0.html for details.

add_executable(kon_qi_tests
    qi/enum.cpp
    qi/function.cpp
    qi/function_name.cpp
    qi/member.cpp
    qi/private.cpp
    qi/struct.cpp
    qi/class.cpp
    qi/class_struct.cpp
    qi/utility.cpp
    qi/variable.cpp
    qi/addon_enum.cpp
    qi/addon_struct.cpp
    qi/addon_class.cpp
)

target_link_libraries(kon_qi_tests PRIVATE
    Catch2::Catch2WithMain
    kon::qi
)

enable_testing()

# list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(CTest)
include(Catch)

catch_discover_tests(kon_qi_tests
  DL_PATHS
    # Set by cmake/module/asan.cmake， it's non-empty only when building
    # with clang-cl and using ASan.
    "${KON_QI_CLANG_CL_RT_DIR}"
)