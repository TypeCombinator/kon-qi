// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/class.hpp>

#if defined(KON_QI_ENABLE_INLINE_ADDON)
namespace {
template <char V>
struct foo {
    using kon_qi_host_type = foo;

    foo(int p_a, double p_b, char p_c, short p_d) noexcept
        : a{p_a}
        , b{p_b}
        , c{p_c}
        , d{p_d} {
    }

    int KON_QI_IADDON_CMI(a, ({}), 100, nullptr);
   private:
    double KON_QI_IADDON_CMI(b, ({}), V);
    const char KON_QI_IADDON_CMI(c, ({}));

    short d{};
   public:
    KON_QI_ADDON_INIT();
    using kon_qi_member_variables = kon::qi::value_pack<
        &foo::a,
        &foo::b,
        &foo::c,
        &foo::d
        //
        >;
};
} // namespace

static_assert(kon::qi::has_inline_addon_c<foo<'X'>>);
static_assert(!kon::qi::has_external_addon_c<foo<'X'>>);
#else
namespace {
template <char V>
struct foo {
    foo(int p_a, double p_b, char p_c, short p_d) noexcept
        : a{p_a}
        , b{p_b}
        , c{p_c}
        , d{p_d} {
    }

    int a{};
   private:
    double b{};
    const char c{};

    short d{};
   public:
    using kon_qi_member_variables = kon::qi::value_pack<
        &foo::a,
        &foo::b,
        &foo::c,
        &foo::d
        //
        >;

    template <typename kon_qi_host_type = foo>
    struct addon_register {
        KON_QI_ADDON_CM(a, 100, nullptr);
        KON_QI_ADDON_CM(b, V);
        KON_QI_ADDON_CM(c);

        KON_QI_ADDON_INIT();
    };
};
} // namespace

static_assert(kon::qi::has_internal_addon_c<foo<'X'>>);
static_assert(!kon::qi::has_external_addon_c<foo<'X'>>);
#endif

template <typename T, char V>
consteval bool test_struct_foo_addon() noexcept {
    using minfo = kon::qi::reflect_c<T>;
    using addon = minfo::addon_type;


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
    return true;
}

static_assert(test_struct_foo_addon<foo<'X'>, 'X'>());
static_assert(test_struct_foo_addon<foo<'Y'>, 'Y'>());

namespace {
template <char V>
struct foo_ext {
    foo_ext(int p_a, double p_b, char p_c, short p_d) noexcept
        : a{p_a}
        , b{p_b}
        , c{p_c}
        , d{p_d} {
    }
   private:
    int a;
    double b;
    const char c;
    short d;

   public:
    friend struct kon::qi::addon_register<foo_ext>;

    using kon_qi_member_variables = kon::qi::value_pack<
        &foo_ext::a,
        &foo_ext::b,
        &foo_ext::c,
        &foo_ext::d
        //
        >;
};
} // namespace

namespace kon::qi {
template <char V>
struct addon_register<foo_ext<V>> {
    using kon_qi_host_type = foo_ext<V>;

    KON_QI_ADDON_CM(a, 100, nullptr);
    KON_QI_ADDON_CM(b, V);
    KON_QI_ADDON_CM(c);

    KON_QI_ADDON_INIT();
};
} // namespace kon::qi

static_assert(!kon::qi::has_internal_addon_c<foo_ext<'X'>>);
static_assert(kon::qi::has_external_addon_c<foo_ext<'X'>>);

static_assert(test_struct_foo_addon<foo_ext<'X'>, 'X'>());
static_assert(test_struct_foo_addon<foo_ext<'Y'>, 'Y'>());