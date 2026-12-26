// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#ifndef NAME_50B1C3B5_5521_4D01_AB74_4F0AB0278A4E
#define NAME_50B1C3B5_5521_4D01_AB74_4F0AB0278A4E
#include <string_view>
#if defined(__GNUC__) || defined(__clang__)
    #define KON_QI_FUN_SIG __PRETTY_FUNCTION__, sizeof(__PRETTY_FUNCTION__) - 1
#elif defined(_MSC_VER)
    #define KON_QI_FUN_SIG __FUNCSIG__, sizeof(__FUNCSIG__) - 1
#else
    #include <source_location>
    #define KON_QI_FUN_SIG std::source_location::current().function_name()
#endif
namespace kon {
//
namespace qi {
template <typename T>
consteval std::basic_string_view<char> signature_of_type() noexcept {
    return {KON_QI_FUN_SIG};
}

template <auto V>
consteval std::basic_string_view<char> signature_of_nttp() noexcept {
    return {KON_QI_FUN_SIG};
}

struct type_guider {
    static constexpr std::string_view name{"int"};
    static constexpr std::string_view fname{signature_of_type<int>()};
    static constexpr std::size_t offset = fname.find(name);
    static constexpr std::size_t garbage = fname.size() - name.size();
};

struct value_guider {
    static constexpr std::string_view name{"nullptr"};
    static constexpr std::string_view fname{signature_of_nttp<nullptr>()};
    static constexpr std::size_t offset = fname.find(name);
    static constexpr std::size_t garbage = fname.size() - name.size();
};

template <typename T>
consteval std::basic_string_view<char> pretty_type_name() noexcept {
    std::string_view n{signature_of_type<T>()};
#if defined(_MSC_VER) && not defined(__clang__)
    std::string_view n1{n.data() + type_guider::offset, n.size() - type_guider::garbage};
    std::string_view n2 = n1.substr(0, 7);
    std::size_t sp = n2.find(' ');
    if ((sp != std::string_view::npos) && (n1[sp + 1] != '*')) {
        return std::string_view{
            n1.data() + (sp + 1),
            n1.size() - (sp + 1),
        };
    }
    return n1;
#else
    return {n.data() + type_guider::offset, n.size() - type_guider::garbage};
#endif
}

template <auto V>
consteval std::basic_string_view<char> pretty_value_name() noexcept {
    std::string_view n{KON_QI_FUN_SIG};
    return {n.data() + value_guider::offset, n.size() - value_guider::garbage};
}

constexpr std::string_view pretty_name_prefix(std::string_view v) noexcept {
    std::size_t offset = v.rfind("::");
    if (offset != std::string_view::npos) {
        return std::string_view{v.data(), offset + 2};
    }
    // A name declared in the global namespace has no scope to strip.
    return {};
}

namespace detail {
// Strips a trailing template argument list by matching angle brackets.
consteval std::string_view strip_template_suffix(std::string_view str) noexcept {
    const char *first = str.data();
    const char *last = first + str.size() - 1;
    std::size_t depth = 0;
    char c;
    for (; last > first; last--) {
        c = *last;
        if (c == '>') {
            depth++;
        } else if (c == '<') {
            depth--;
            if (depth == 0) {
                return {first, static_cast<std::size_t>(last - first)};
            }
        }
    }
    return str;
}
} // namespace detail

} // namespace qi
} // namespace kon
#endif // name.hpp