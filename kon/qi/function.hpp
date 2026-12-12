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
    static constexpr unsigned char attrs = 1;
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

// Attribute bitmap: 0b0000 = [const][&][&&][noexcept]
#define KON_QI_REFLECT_MEM_FUN(QUAL, ATTRS)                                                        \
    template <typename Ret, typename Class, typename... Args>                                      \
    struct reflect_f<Ret (Class::*)(Args...) QUAL> {                                               \
        using type = Class;                                                                        \
        using ret = Ret;                                                                           \
        using fun = Ret(Args...);                                                                  \
        using args = kon::qi::type_pack<Args...>;                                                  \
        static constexpr std::size_t argn = sizeof...(Args);                                       \
        static constexpr unsigned char attrs = ATTRS;                                              \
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

} // namespace qi
} // namespace kon


#endif /* function.hpp */