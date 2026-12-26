// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

// The MIT License (MIT)
//
// Copyright (c) 2024 Kris Jusiak <kris@jusiak.net>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#ifndef PACK_18471EA5_EC9B_4807_9CE6_3F6C9FD9DD4F
#define PACK_18471EA5_EC9B_4807_9CE6_3F6C9FD9DD4F
#include <cstddef>

#include <kon/qi/utility.hpp>

namespace kon {
//
namespace qi {
template <typename T, T...>
struct integer_sequence { };

template <std::size_t... Ns>
using index_sequence = integer_sequence<std::size_t, Ns...>;

template <std::size_t N>
using make_index_sequence =
#if defined(__clang__) || defined(_MSC_VER)
    __make_integer_seq<integer_sequence, std::size_t, N>;
#else
    index_sequence<__integer_pack(N)...>;
#endif

template <std::size_t N>
struct size_constant {
    static constexpr std::size_t value = N;
};

template <auto...>
struct black_hole {
    constexpr black_hole(auto&&...) noexcept {
    }
};

// Please refer to `nth_pack_element` in Kris Jusiak's https://github.com/qlibs/reflect.
template <std::size_t N>
inline constexpr auto
    value_pack_element = []<std::size_t... Ns>(index_sequence<Ns...>) -> decltype(auto) {
    return [](black_hole<Ns>&&..., auto&& nth, auto&&...) -> decltype(auto) {
        return KON_QI_FFWD1(nth);
    };
}(make_index_sequence<N>{});

#if __has_builtin(__type_pack_element)
    #if defined(__clang__)
        #define KON_QI_TYPE_PACK_ELEMENT_ALIAS __type_pack_element
    #else // For GCC
template <std::size_t I, typename... Ts>
using __type_pack_element_alias = __type_pack_element<I, Ts...>;
        #define KON_QI_TYPE_PACK_ELEMENT_ALIAS __type_pack_element_alias
    #endif
#endif


template <auto... Vs>
struct value_pack {
    static consteval std::size_t size() noexcept {
        return sizeof...(Vs);
    }

    template <std::size_t I>
    static consteval auto get() noexcept {
#if defined(KON_QI_TYPE_PACK_ELEMENT_ALIAS)
        return KON_QI_TYPE_PACK_ELEMENT_ALIAS<I, value_identity<Vs>...>::value;
#else
        return value_pack_element<I>(Vs...);
#endif
    }

    static constexpr decltype(auto) visit(auto&& fun, auto&&... args) noexcept {
        return KON_QI_FFWD1(fun).template operator()<Vs...>(KON_QI_FFWD1(args)...);
    }
};

#if __has_builtin(__type_pack_element)

template <typename... Ts>
struct type_pack_element_impl {
    template <std::size_t I>
    using element_t = __type_pack_element<I, Ts...>;

#else

template <std::size_t I, typename T>
struct type_element {
    using type = T;
    static type_element get(size_constant<I>) noexcept;
};

template <typename... Ts>
struct type_pack_element_impl { };

template <std::size_t... Is, typename... Ts>
struct type_pack_element_impl<index_sequence<Is...>, Ts...> : public type_element<Is, Ts>... {
    using type_element<Is, Ts>::get...;

    // Declares a get overload that is never selected. When Ts... is empty the
    // using-declaration above introduces no get member, so this fallback keeps
    // the name get declared and lets overload resolution fail cleanly instead
    // of producing a hard "no member named get" error.
    static void get(size_constant<~std::size_t{}>) noexcept;

    template <std::size_t I>
    using element_t = typename decltype(get(size_constant<I>{}))::type;

#endif

    static constexpr decltype(auto) visit(auto&& fun, auto&&... args) noexcept {
        return KON_QI_FFWD1(fun).template operator()<Ts...>(KON_QI_FFWD1(args)...);
    }
};

#if __has_builtin(__type_pack_element)

template <std::size_t I, typename... Ts>
using type_pack_element = __type_pack_element<I, Ts...>;

template <typename... Ts>
using type_pack = type_pack_element_impl<Ts...>;

#else

template <std::size_t I, typename... Ts>
using type_pack_element =
    type_pack_element_impl<make_index_sequence<sizeof...(Ts)>, Ts...>::template element_t<I>;

template <typename... Ts>
using type_pack = type_pack_element_impl<make_index_sequence<sizeof...(Ts)>, Ts...>;

#endif

} // namespace qi
} // namespace kon
#endif // pack.hpp