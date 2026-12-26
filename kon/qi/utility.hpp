// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#ifndef UTILITY_44B17ECA_BB77_47E5_8054_AB3A5CA86A50
#define UTILITY_44B17ECA_BB77_47E5_8054_AB3A5CA86A50
#include <type_traits>

#define KON_QI_FFWD(...)    static_cast<decltype(__VA_ARGS__) &&>(__VA_ARGS__)

#define KON_QI_FFWD1(_arg_) static_cast<decltype(_arg_) &&>(_arg_)

namespace kon {
//
namespace qi {
template <auto V>
struct value_identity {
    static constexpr auto value = V;
};

#if defined(_MSC_VER) and not defined(__clang__)
template <class, class>
constexpr bool is_same_v = false;
template <class T>
constexpr bool is_same_v<T, T> = true;
#else
template <class T0, class T1>
constexpr bool is_same_v = __is_same(T0, T1);
#endif

namespace detail {
// cv-qualifiers are ignored on function types, so `const T` names the same
// type as `T` only for functions. References ignore cv as well, and cv-qualified
// arrays keep their cv, so both are excluded explicitly.
template <typename T>
concept is_function_type_c = is_same_v<const T, T> and not std::is_reference_v<T>
                         and not std::is_const_v<T> and not std::is_volatile_v<T>;
} // namespace detail

// True when T is an object type, namely not a function, reference or void.
template <typename T>
concept is_object_c =
    not detail::is_function_type_c<T> and not std::is_reference_v<T> and not std::is_void_v<T>;

template <typename T>
concept is_enum_c = __is_enum(T);

template <typename T>
concept is_aggregate_c = __is_aggregate(T);

template <typename T>
concept is_non_aggregate_c = __is_class(T) && not __is_aggregate(T);

// True when `Base` is a virtual base class of `Derived`.
#if __has_builtin(__builtin_is_virtual_base_of)
template <typename Base, typename Derived>
concept is_virtual_base_of_c = __builtin_is_virtual_base_of(Base, Derived);
#else
namespace detail {
// True when `From *` can be converted to `To *` with a static_cast. A downcast
// to a virtual base class is ill-formed because its subobject offset is only
// known at run time, which is what distinguishes it from a non-virtual base.
template <typename To, typename From>
concept is_pointer_castable_c =
    __is_class(From) && requires { static_cast<To *>(static_cast<From *>(nullptr)); };
} // namespace detail

// A derived-to-base (upcast) static_cast is valid for both virtual and
// non-virtual bases, while a base-to-derived (downcast) static_cast is
// ill-formed only for a virtual base, because its offset cannot be computed
// at compile time. Both directions being valid therefore means a non-virtual
// base, and a valid upcast without a valid downcast means a virtual base.
template <typename Base, typename Derived>
concept is_virtual_base_of_c = __is_class(Base) && __is_class(Derived)
                            && detail::is_pointer_castable_c<Base, Derived>
                            && not detail::is_pointer_castable_c<Derived, Base>;
#endif

#if __has_builtin(__is_scoped_enum)
template <typename T>
concept is_scoped_enum_c = __is_scoped_enum(T);

template <typename T>
concept is_unscoped_enum_c = is_enum_c<T> && !__is_scoped_enum(T);
#else
template <typename T>
concept is_scoped_enum_c = __is_enum(T) && !requires(T e, void (*f)(int)) { f(e); };

template <typename T>
concept is_unscoped_enum_c = is_enum_c<T> && requires(T e, void (*f)(int)) { f(e); };
#endif

template <std::size_t N>
struct fixed_string {
    char m_data[N];
    static constexpr std::size_t m_size{N - 1};

    constexpr fixed_string(char const (&str)[N]) noexcept {
#if defined(__clang__)
        __builtin_memcpy(m_data, str, N);
#else
        for (std::size_t i{}; i < N; ++i) {
            m_data[i] = str[i];
        }
#endif
    }

    [[nodiscard]]
    constexpr std::size_t size() const noexcept {
        return m_size;
    }
};

template <typename To, typename From = To>
struct forward_inheritance {
    static constexpr To &invoke(From &obj) noexcept {
        return static_cast<To &>(obj);
    }

    static constexpr const To &invoke(const From &obj) noexcept {
        return static_cast<const To &>(obj);
    }

    static constexpr To &&invoke(From &&obj) noexcept {
        return static_cast<To &&>(obj);
    }

    static constexpr const To &&invoke(const From &&obj) noexcept {
        return static_cast<const To &&>(obj);
    }
};
} // namespace qi
} // namespace kon
#endif // utility.hpp
