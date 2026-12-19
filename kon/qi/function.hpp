// Copyright (c) 2026 TypeCombinator <typecombinator@foxmail.com>
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying file LICENSE_1_0.txt
// or copy at http://www.boost.org/LICENSE_1_0.txt)

#ifndef FUNCTION_BF8FA690_0B69_44DD_B8A2_C93E07CB556E
#define FUNCTION_BF8FA690_0B69_44DD_B8A2_C93E07CB556E
#include <kon/qi/pack.hpp>
#include <kon/qi/name.hpp>

namespace kon {
//
namespace qi {

inline constexpr unsigned char fun_attr_noexcept = 1;
inline constexpr unsigned char fun_attr_rref = 2;
inline constexpr unsigned char fun_attr_lref = 4;
inline constexpr unsigned char fun_attr_const = 8;
// Set for non-static member function pointers only. A static member
// function has an ordinary function pointer type, so it is not marked.
inline constexpr unsigned char fun_attr_member = 16;

template <typename T>
struct reflect_f;

template <typename T>
    requires requires { &T::operator(); }
struct reflect_f<T> : reflect_f<decltype(&T::operator())> { };

template <typename Ret, typename... Args>
struct reflect_f<Ret(Args...)> {
    using ret = Ret;
    using fun = Ret(Args...);
    using args = kon::qi::type_pack<Args...>;
    static constexpr std::size_t argn = sizeof...(Args);
    static constexpr unsigned char attrs = 0;
};

// C variadic function types (Ret(Args..., ...)) are not supported.

template <typename Ret, typename... Args>
struct reflect_f<Ret(Args...) noexcept> {
    using ret = Ret;
    using fun = Ret(Args...);
    using args = kon::qi::type_pack<Args...>;
    static constexpr std::size_t argn = sizeof...(Args);
    static constexpr unsigned char attrs = fun_attr_noexcept;
};

template <typename Ret, typename... Args>
struct reflect_f<Ret (*)(Args...)> : reflect_f<Ret(Args...)> { };

template <typename Ret, typename... Args>
struct reflect_f<Ret (*)(Args...) noexcept> : reflect_f<Ret(Args...) noexcept> { };

template <typename Ret, typename... Args>
struct reflect_f<Ret (&)(Args...)> : reflect_f<Ret(Args...)> { };

template <typename Ret, typename... Args>
struct reflect_f<Ret (&)(Args...) noexcept> : reflect_f<Ret(Args...) noexcept> { };

template <typename Ret, typename... Args>
struct reflect_f<Ret (&&)(Args...)> : reflect_f<Ret(Args...)> { };

template <typename Ret, typename... Args>
struct reflect_f<Ret (&&)(Args...) noexcept> : reflect_f<Ret(Args...) noexcept> { };

// Attribute bitmap: 0b10000 = member, 0b01000 = const, 0b00100 = &,
// 0b00010 = &&, 0b00001 = noexcept
#define KON_QI_REFLECT_MEM_FUN(QUAL, ATTRS)                                                        \
    template <typename Ret, typename Class, typename... Args>                                      \
    struct reflect_f<Ret (Class::*)(Args...) QUAL> {                                               \
        using type = Class;                                                                        \
        using ret = Ret;                                                                           \
        using fun = Ret(Args...);                                                                  \
        using args = kon::qi::type_pack<Args...>;                                                  \
        static constexpr std::size_t argn = sizeof...(Args);                                       \
        static constexpr unsigned char attrs = (ATTRS) | fun_attr_member;                          \
    }

KON_QI_REFLECT_MEM_FUN(, 0b0000);
KON_QI_REFLECT_MEM_FUN(noexcept, 0b0001);
KON_QI_REFLECT_MEM_FUN(const, 0b1000);
KON_QI_REFLECT_MEM_FUN(const noexcept, 0b1001);
KON_QI_REFLECT_MEM_FUN(&, 0b0100);
KON_QI_REFLECT_MEM_FUN(& noexcept, 0b0101);
KON_QI_REFLECT_MEM_FUN(const &, 0b1100);
KON_QI_REFLECT_MEM_FUN(const & noexcept, 0b1101);
KON_QI_REFLECT_MEM_FUN(&&, 0b0010);
KON_QI_REFLECT_MEM_FUN(&& noexcept, 0b0011);
KON_QI_REFLECT_MEM_FUN(const &&, 0b1010);
KON_QI_REFLECT_MEM_FUN(const && noexcept, 0b1011);

#undef KON_QI_REFLECT_MEM_FUN

template <typename T>
concept is_function_c = requires { typename reflect_f<T>::fun; };

// Strips a trailing template argument list by matching angle brackets.
consteval std::string_view remove_template_parameter_suffix(std::string_view str) noexcept {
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

// Extracts the name of the function referenced by V, stripping enclosing
// scopes and trailing template arguments, so `ns::tf<int>` becomes `tf`.
//
// Limitations:
// - Template arguments containing operators whose symbol has '<' or '>'
//   (for example `&op::operator>`) are not supported, because parsing them is
//   complex and would slow down compilation.
// - Template arguments containing literals with '<' or '>' (for example the
//   character literal `'>'`) are not supported either, since bracket counting
//   does not parse literal contents.
// - Operator functions whose own symbol contains '<' or '>' (such as
//   `operator>`) are not supported either.
template <auto V>
consteval std::string_view function_name() noexcept {
#if not defined(_MSC_VER) || defined(__clang__)
    std::string_view vn = pretty_value_name<V>();
    if (vn[0] == '&') {
        vn.remove_prefix(1);
    }
#else
    std::string_view vn = signature_of_nttp<V>();
    vn.remove_prefix(value_guider::offset);

    std::string_view tn = signature_of_type<decltype(V)>();
    tn.remove_prefix(type_guider::offset);

    const char *vs = vn.data();
    const char *ts = tn.data();
    const char *ts_end = ts + tn.size();
    if (*vs == '&') {
        vs++;
    }
    char vc, tc;
    for (; ts < ts_end;) {
        vc = *vs;
        tc = *ts;
        if (vc == tc) {
            vs++;
            ts++;
            continue;
        }
        if (vc == ' ') {
            vs++;
            continue;
        }
        if (tc == '(') {
            ts++;
            continue;
        }
        if (tc == '*') {
            break;
        }
    }
    if (ts[1] == ' ') {
        ts++;
    }
    vn.remove_prefix(vs - vn.data());
    vn.remove_suffix(ts_end - ts - 2);
#endif
#if not defined(__clang__)
    if (vn.back() == '>') {
        vn = remove_template_parameter_suffix(vn);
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


#endif /* function.hpp */