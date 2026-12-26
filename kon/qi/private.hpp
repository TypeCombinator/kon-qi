// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

// Access to non-public members through friend injection. The trick relies on the usual access
// checking rules not applying to names in a declaration of an explicit instantiation ([temp.spec]),
// which is what lets `&T::member` name a protected or private member at namespace scope.
//
// WARNING: this deliberately defeats access control and can steal both protected and private
// members. It is a hack, because it leans on obscure corners of the language. GCC reports the
// friend declaration with -Wnon-template-friend. Prefer using it in test scenarios only and be
// cautious in any other scenario.

#ifndef PRIVATE_09B32BEF_FF27_43E3_A694_2E4EEEE00FEB
#define PRIVATE_09B32BEF_FF27_43E3_A694_2E4EEEE00FEB

#include <kon/qi/pack.hpp>

namespace kon {
//
namespace qi {
// `T` is a tag, not the class that declares the members. It only pairs the key with its
// `private_access_push<T, ...>`, so it can differ from the `T` in `&T::m` and one tag can bundle
// pointers taken from several classes. For example `private_access_push<my_tag, &foo::a,
// &bar::b>` is pulled through `private_access_key<my_tag>{}`.
#if defined(__GNUC__) and not defined(__clang__)
    // GCC reports the injected friend declaration with -Wnon-template-friend. The diagnostic is
    // expected for this idiom, so silence it here instead of forcing every user to add a flag.
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wnon-template-friend"
#endif
template <class T>
struct private_access_key {
    friend constexpr auto kon_qi_private_access_pull(private_access_key) noexcept;
};

template <class T, auto... Ms>
struct private_access_push {
    friend constexpr auto kon_qi_private_access_pull(private_access_key<T>) noexcept {
        return kon::qi::value_pack<Ms...>{};
    }
};
#if defined(__GNUC__) and not defined(__clang__)
    #pragma GCC diagnostic pop
#endif
} // namespace qi
} // namespace kon

#endif // private.hpp
