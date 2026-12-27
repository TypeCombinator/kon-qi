// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/struct.hpp>

namespace kq_addon_struct_test {
#if defined(KON_QI_ENABLE_INLINE_ADDON)
template <char V>
struct foo {
    using kon_qi_host_type = foo;
    static constexpr std::size_t kon_qi_count_range[2] = {3, 10};

    int KON_QI_IADDON_M(a, 100, nullptr);
    double KON_QI_IADDON_M(b, V);
    const char KON_QI_IADDON_MI(c, ({'a'}));
    short d;

    KON_QI_IADDON_INIT();
};

static_assert(kon::qi::has_inline_addon_c<foo<'X'>>);
static_assert(kon::qi::has_struct_count_range_c<foo<'X'>>);
#else
template <char V>
struct foo {
    int a;
    double b;
    const char c{'a'};
    short d;

    template <typename kon_qi_host_type = foo>
    struct addon_register {
        static constexpr std::size_t kon_qi_count_range[2] = {3, 10};

        KON_QI_ADDON_M(a, 100, nullptr);
        KON_QI_ADDON_M(b, V);
        KON_QI_ADDON_M(c);

        KON_QI_ADDON_INIT();
    };
};

static_assert(kon::qi::has_internal_addon_c<foo<'X'>>);
#endif
static_assert(!kon::qi::has_external_addon_c<foo<'X'>>);

template <typename T, char V>
consteval bool test_struct_foo_addon() noexcept {
    using minfo = kon::qi::reflect_c<T>;
    using addon = minfo::addon_type;

    static_assert(kon::qi::has_struct_count_range_c<addon>);

    using foo_a_addon = addon::template of<typename minfo::template addon_tag_t<0>>;
    static_assert(foo_a_addon::size() == 2);
    static_assert(foo_a_addon::template get<0>() == 100);
    static_assert(foo_a_addon::template get<1>() == nullptr);

    using foo_b_addon = addon::template of<typename minfo::template addon_tag_t<1>>;
    static_assert(foo_b_addon::size() == 1);
    static_assert(foo_b_addon::template get<0>() == V);

    using foo_c_addon = addon::template of<typename minfo::template addon_tag_t<2>>;
    static_assert(foo_c_addon::size() == 0);

    using foo_d_addon = addon::template of<typename minfo::template addon_tag_t<3>>;
    static_assert(foo_c_addon::size() == 0);
    return T{}.c == 'a';
}

static_assert(test_struct_foo_addon<foo<'X'>, 'X'>());
static_assert(test_struct_foo_addon<foo<'Y'>, 'Y'>());

template <char V>
struct foo_ext {
    int a;
    double b;
    const char c{'a'};
    short d;
};
} // namespace kq_addon_struct_test

namespace kon::qi {
template <char V>
struct addon_register<kq_addon_struct_test::foo_ext<V>> {
    using kon_qi_host_type = kq_addon_struct_test::foo_ext<V>;
    static constexpr std::size_t kon_qi_count_range[2] = {3, 10};

    KON_QI_ADDON_M(a, 100, nullptr);
    KON_QI_ADDON_M(b, V);
    KON_QI_ADDON_M(c);

    KON_QI_ADDON_INIT();
};
} // namespace kon::qi

namespace kq_addon_struct_test {
static_assert(!kon::qi::has_internal_addon_c<foo_ext<'X'>>);
static_assert(kon::qi::has_external_addon_c<foo_ext<'X'>>);

static_assert(test_struct_foo_addon<foo_ext<'X'>, 'X'>());
static_assert(test_struct_foo_addon<foo_ext<'Y'>, 'Y'>());
} // namespace kq_addon_struct_test