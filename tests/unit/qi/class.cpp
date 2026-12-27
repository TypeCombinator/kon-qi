// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/class.hpp>
#include <catch2/catch_test_macros.hpp>

namespace {

struct foo {
    foo(int p_a, double p_b, char p_c) noexcept
        : a{p_a}
        , b{p_b}
        , c{p_c} {
    }

    int a;
    double b;
   private:
    char c;

   public:
    using kon_qi_member_variables = kon::qi::value_pack<
        &foo::a,
        &foo::b,
        &foo::c
        //
        >;
};

struct bar : public foo {
    int a;
   private:
    double b;
   public:
    bar(int p_a, double p_b) noexcept
        : foo{1, 2.0, 'x'}
        , a{p_a}
        , b{p_b} {
    }

    using kon_qi_member_variables = kon::qi::value_pack<
        &bar::a,
        &bar::b
        //
        >;
    using kon_qi_parent_classes = kon::qi::type_pack<foo>;
};

using foo_minfo = kon::qi::reflect_c<foo>;
using bar_minfo = kon::qi::reflect_c<bar>;

// sm_parents: internal declaration
static_assert(
    std::is_same_v<std::remove_const_t<decltype(bar_minfo::sm_parents)>, kon::qi::type_pack<foo>>);

// sm_parents: no declaration defaults to empty type_pack
static_assert(
    std::is_same_v<std::remove_const_t<decltype(foo_minfo::sm_parents)>, kon::qi::type_pack<>>);

static_assert(foo_minfo::size() == 3);
static_assert(foo_minfo::member_name<0>() == std::string_view{"a"});
static_assert(foo_minfo::member_name<1>() == std::string_view{"b"});
static_assert(foo_minfo::member_name<2>() == std::string_view{"c"});

static_assert(foo_minfo::member_index("a") == 0);
static_assert(foo_minfo::member_index("b") == 1);
static_assert(foo_minfo::member_index("c") == 2);
static_assert(foo_minfo::member_index("d") == std::string_view::npos);
static_assert(foo_minfo::member_index("") == std::string_view::npos);

static_assert(foo_minfo::member_offset<0>() == 0);
static_assert(foo_minfo::member_offset<1>() == 8);
static_assert(foo_minfo::member_offset<2>() == 16);

static_assert(std::is_same_v<foo_minfo::member_type<0>, int>);
static_assert(std::is_same_v<foo_minfo::member_type<1>, double>);
static_assert(std::is_same_v<foo_minfo::member_type<2>, char>);

} // namespace

// sm_parents: external registration via addon_register
namespace {

struct external_child : public foo {
    int d;
    using kon_qi_member_variables = kon::qi::value_pack<&external_child::d>;
};

} // namespace

namespace kon::qi {
template <>
struct addon_register<external_child> {
    using kon_qi_parent_classes = type_pack<foo>;
};
} // namespace kon::qi

namespace {

using external_child_minfo = kon::qi::reflect_c<external_child>;
using external_child_parents = std::remove_const_t<decltype(external_child_minfo::sm_parents)>;
static_assert(std::is_same_v<external_child_parents, kon::qi::type_pack<foo>>);

} // namespace

TEST_CASE("class basic", "[struct]") {
    foo obj{0x123, 0.1, 'x'};
    auto &a = foo_minfo::member_get<0>(obj);
    auto &b = foo_minfo::member_get<1>(obj);
    auto &c = foo_minfo::member_get<2>(obj);
    REQUIRE(a == 0x123);
    REQUIRE(b == 0.1);
    REQUIRE(c == 'x');
    a = 0x321;
    c = 'y';
    REQUIRE(foo_minfo::member_get<"a">(obj) == 0x321);
    REQUIRE(foo_minfo::member_get<"b">(obj) == 0.1);
    REQUIRE(foo_minfo::member_get<"c">(obj) == 'y');

    REQUIRE(foo_minfo::member_get<0>(obj) == 0x321);
    REQUIRE(foo_minfo::member_get<1>(obj) == 0.1);
    REQUIRE(foo_minfo::member_get<2>(obj) == 'y');


    foo_minfo::for_each(obj, []<typename T, std::size_t I>(auto &&m) {
        static_assert(std::is_same_v<T, foo>);
        if constexpr (I == 0) {
            m = 0x456;
        } else if constexpr (I == 1) {
            m = 0.2;
        } else {
            m = 'z';
        }
    });

    foo_minfo::for_each(obj, []<typename T, std::size_t I>(auto &&m) {
        static_assert(std::is_same_v<T, foo>);
        if constexpr (I == 0) {
            REQUIRE(m == 0x456);
        } else if constexpr (I == 1) {
            REQUIRE(m == 0.2);
        } else {
            REQUIRE(m == 'z');
        }
    });
}

TEST_CASE("class for_each_deeply with inheritance", "[struct]") {
    bar obj{10, 20.0};
    static_cast<foo &>(obj).a = 1;

    // T distinguishes bar's own members from inherited foo members.
    int bar_a = 0, foo_a = 0, bar_b = 0, foo_b = 0, foo_c = 0;
    bar_minfo::for_each_deeply(obj, [&]<typename T, std::size_t I>(auto &&m) {
        if constexpr (std::is_same_v<T, bar>) {
            if constexpr (I == 0) {
                bar_a = m;
            } else {
                bar_b = m;
            }
        } else {
            static_assert(std::is_same_v<T, foo>);
            if constexpr (I == 0) {
                foo_a = m;
            } else if constexpr (I == 1) {
                foo_b = m;
            } else {
                foo_c = m;
            }
        }
    });

    REQUIRE(bar_a == 10);
    REQUIRE(foo_a == 1);
    REQUIRE(bar_b == 20.0);
    REQUIRE(foo_b == 2.0);
    REQUIRE(foo_c == 'x');
}

namespace {

struct base {
    int x;
    using kon_qi_member_variables = kon::qi::value_pack<&base::x>;
};

struct left : base {
    using kon_qi_member_variables = kon::qi::value_pack<>;
    using kon_qi_parent_classes = kon::qi::type_pack<base>;
};

struct right : base {
    using kon_qi_member_variables = kon::qi::value_pack<>;
    using kon_qi_parent_classes = kon::qi::type_pack<base>;
};

struct diamond
    : left
    , right {
    using kon_qi_member_variables = kon::qi::value_pack<>;
    using kon_qi_parent_classes = kon::qi::type_pack<left, right>;
};

} // namespace

TEST_CASE("class for_each_deeply with diamond inheritance", "[class]") {
    diamond obj;
    static_cast<left &>(obj).x = 1;
    static_cast<right &>(obj).x = 2;

    // Each path through the diamond reaches its own base sub-object, and the T
    // template parameter of the callback identifies which path is taken.
    int left_x = 0;
    int right_x = 0;
    kon::qi::reflect_c<diamond>::for_each_deeply(obj, [&]<typename T, std::size_t I>(auto &&m) {
        if constexpr (std::is_same_v<T, base>) {
            if (I == 0) {
                if (&m == &static_cast<left &>(obj).x) {
                    left_x = m;
                } else {
                    right_x = m;
                }
            }
        }
    });

    REQUIRE(left_x == 1);
    REQUIRE(right_x == 2);
}

namespace {
// An aggregate still uses the member-pointer path as soon as kon_qi_member_variables
// is declared, so only the listed members are reflected (size() == 1) instead
// of the two members an automatic scan would find.
struct aggregate_with_members {
    int a;
    double b;
    using kon_qi_member_variables = kon::qi::value_pack<&aggregate_with_members::a>;
};

// A non-aggregate without kon_qi_member_variables has no reflect_c specialization.
struct non_aggregate_no_members {
    non_aggregate_no_members() = default;
    int a;
};

template <typename T>
concept reflects = requires { typename kon::qi::reflect_c<T>::type; };
} // namespace

static_assert(kon::qi::reflect_c<aggregate_with_members>::size() == 1);
static_assert(reflects<aggregate_with_members>);
static_assert(!reflects<non_aggregate_no_members>);

namespace {

// Base classes with data so the offsets are observable.
struct first_base {
    int a;
};

struct second_base {
    int b;
};

struct double_derived
    : first_base
    , second_base {
    int c;
};

struct deep_left : left { };

struct deep_diamond
    : deep_left
    , right { };
} // namespace

static_assert(kon::qi::base_offset<diamond>() == 0);

static_assert(kon::qi::base_offset<double_derived, first_base>() == 0);
static_assert(kon::qi::base_offset<double_derived, second_base>() == sizeof(first_base));
static_assert(kon::qi::base_offset<double_derived, double_derived>() == 0);
static_assert(kon::qi::base_offset<double_derived>() == 0);

// An intermediate empty class does not move its base sub-object.
static_assert(kon::qi::base_offset<left, base>() == 0);
static_assert(kon::qi::base_offset<right, base>() == 0);
static_assert(kon::qi::base_offset<diamond, left>() == 0);
static_assert(kon::qi::base_offset<diamond, right>() == sizeof(left));

// A non-virtual diamond has two base sub-objects. Path names which one.
static_assert(kon::qi::base_offset<diamond, left, base>() == 0);
static_assert(kon::qi::base_offset<diamond, right, base>() == sizeof(left));

// Longer paths walk every intermediate class in order.
static_assert(kon::qi::base_offset<deep_diamond, deep_left, left, base>() == 0);
static_assert(kon::qi::base_offset<deep_diamond, right, base>() == sizeof(deep_left));
