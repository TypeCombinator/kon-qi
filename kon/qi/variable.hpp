// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#ifndef VARIABLE_9558AE31_BBD2_4A61_92CF_A83C936278AE
#define VARIABLE_9558AE31_BBD2_4A61_92CF_A83C936278AE
#include <kon/qi/name.hpp>
#include <kon/qi/utility.hpp>

namespace kon {
//
namespace qi {
// True when V is the address of an object with static storage duration, such
// as `&some_variable`. Function pointers and member pointers are excluded.
// A null object pointer also yields true, since only its type is inspected.
template <auto V>
concept is_variable_c =
    std::is_pointer_v<decltype(V)> && is_object_c<std::remove_pointer_t<decltype(V)>>;

// Extracts the name of the variable referenced by V, stripping enclosing
// scopes and trailing template arguments, so `ns::tv<int>` becomes `tv`.
//
// Limitations:
// - Template arguments containing operators whose symbol has '<' or '>'
//   (for example `&op::operator>`) are not supported, because parsing them is
//   complex and would slow down compilation.
// - Template arguments containing literals with '<' or '>' (for example the
//   character literal `'>'`) are not supported either, since bracket counting
//   does not parse literal contents.
template <auto V>
consteval std::string_view variable_name() noexcept {
    std::string_view vn = pretty_value_name<V>();
#if defined(__clang__)
    vn.remove_prefix(1);
#elif defined(__GNUC__)
    vn.remove_prefix(3);
    vn.remove_suffix(1);
    if (vn.back() == '>') {
        vn = detail::strip_template_suffix(vn);
    }
#else // defined(_MSC_VER)
    vn.remove_prefix(1);
    if (vn.starts_with(' ')) {
        vn.remove_prefix(1);
    }
    if (vn.back() == '>') {
        vn = detail::strip_template_suffix(vn);
    }
#endif
    std::size_t offset = vn.rfind(':');
    if (offset != std::string_view::npos) {
        offset += 1;
        return std::string_view{vn.data() + offset, vn.size() - offset};
    }
    return vn;
}
} // namespace qi
} // namespace kon

#endif /* variable.hpp */
