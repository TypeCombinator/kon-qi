// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/struct.hpp>
#include <kon/qi/member.hpp>
#include <catch2/catch_test_macros.hpp>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

namespace qi_struct_test {
struct s_foo0 { };

struct s_foo2 {
    int a[2];
};

struct s_foo3 {
    int a;
    char b;
    const double c;
};

static_assert(kon::qi::member_count<s_foo0>() == 0);
static_assert(kon::qi::member_count<s_foo2>() == 2);
static_assert(kon::qi::member_count<s_foo3>() == 3);
static_assert(kon::qi::member_count<s_foo3, 0, 4>() == 3);

// The parameter `End` must be greater than the number of elements
// static constexpr std::size_t r = kon::qi::member_count<s_foo3, 0, 3>();

struct s_foo_cvref {
    int a;
    const int &a_lref;
    int &&a_rref;
    const int &&a_crref;
    int *c;
};

static_assert(kon::qi::member_count<s_foo_cvref>() == 5);

struct s_foo_lref {
    int &a;
};

// Notice: Non-const lvalue reference members are not supported!
// static_assert(kon::qi::member_count<s_foo_lref>() == 1);

using s_foo0_minfo = kon::qi::reflect_c<qi_struct_test::s_foo0>;
static_assert(s_foo0_minfo::size() == 0);

using s_foo3_minfo = kon::qi::reflect_c<qi_struct_test::s_foo3>;
static_assert(s_foo3_minfo::size() == 3);
static_assert(s_foo3_minfo::member_name<0>() == std::string_view{"a"});
static_assert(s_foo3_minfo::member_name<1>() == std::string_view{"b"});
static_assert(s_foo3_minfo::member_name<2>() == std::string_view{"c"});

static_assert(s_foo3_minfo::member_index("a") == 0);
static_assert(s_foo3_minfo::member_index("b") == 1);
static_assert(s_foo3_minfo::member_index("c") == 2);
static_assert(s_foo3_minfo::member_index("d") == std::string_view::npos);
static_assert(s_foo3_minfo::member_index("") == std::string_view::npos);
static_assert(s_foo0_minfo::member_index("a") == std::string_view::npos);

static_assert(s_foo3_minfo::member_offset<0>() == kon::qi::offset_of(&s_foo3::a));
static_assert(s_foo3_minfo::member_offset<1>() == kon::qi::offset_of(&s_foo3::b));
static_assert(s_foo3_minfo::member_offset<2>() == kon::qi::offset_of(&s_foo3::c));

static_assert(std::is_same_v<s_foo3_minfo::member_type<0>, int>);
static_assert(std::is_same_v<s_foo3_minfo::member_type<1>, char>);
static_assert(std::is_same_v<s_foo3_minfo::member_type<2>, double>);

class tp_member {
    int a;
    char b;
};

struct empty_member0 { };

struct empty_member1 { };

static_assert(sizeof(tp_member) == 8);

// Both MSVC's implementations of [[no_unique_address]] and [[msvc::no_unique_address]] have issues.
#if not defined(_MSC_VER)
struct s_foo_overlap {
    [[no_unique_address]]
    tp_member a;
    [[no_unique_address]]
    char b;
    [[no_unique_address]]
    empty_member0 c;
    [[no_unique_address]]
    empty_member1 d;
};

static_assert(sizeof(s_foo_overlap) == 8);

static_assert(kon::qi::reflect_c<s_foo_overlap>::size() == 4);
static_assert(kon::qi::reflect_c<s_foo_overlap>::member_offset<0>() == 0);
static_assert(kon::qi::reflect_c<s_foo_overlap>::member_offset<1>() == 5);
static_assert(kon::qi::reflect_c<s_foo_overlap>::member_offset<2>() == 0);
static_assert(kon::qi::reflect_c<s_foo_overlap>::member_offset<3>() == 0);
#endif

// Nested struct types and nested struct members.
struct s_nested_outer {
    struct s_inner {
        int a;
        char b;
    };

    s_inner in;
    int c;
};

using s_inner_minfo = kon::qi::reflect_c<s_nested_outer::s_inner>;
using s_nested_outer_minfo = kon::qi::reflect_c<s_nested_outer>;

static_assert(s_nested_outer_minfo::size() == 2);
static_assert(s_nested_outer_minfo::member_name<0>() == std::string_view{"in"});
static_assert(s_nested_outer_minfo::member_name<1>() == std::string_view{"c"});
static_assert(s_nested_outer_minfo::member_index("in") == 0);
static_assert(s_nested_outer_minfo::member_index("c") == 1);
static_assert(s_nested_outer_minfo::member_index("s_inner") == std::string_view::npos);
static_assert(s_nested_outer_minfo::member_index("a") == std::string_view::npos);
static_assert(std::is_same_v<s_nested_outer_minfo::member_type<0>, s_nested_outer::s_inner>);
static_assert(std::is_same_v<s_nested_outer_minfo::member_type<1>, int>);
static_assert(s_nested_outer_minfo::member_offset<0>() == kon::qi::offset_of(&s_nested_outer::in));
static_assert(s_nested_outer_minfo::member_offset<1>() == kon::qi::offset_of(&s_nested_outer::c));

static_assert(s_inner_minfo::size() == 2);
static_assert(s_inner_minfo::member_name<0>() == std::string_view{"a"});
static_assert(s_inner_minfo::member_name<1>() == std::string_view{"b"});
static_assert(s_inner_minfo::member_index("a") == 0);
static_assert(s_inner_minfo::member_index("b") == 1);
static_assert(std::is_same_v<s_inner_minfo::member_type<0>, int>);
static_assert(std::is_same_v<s_inner_minfo::member_type<1>, char>);
static_assert(s_inner_minfo::member_offset<0>() == kon::qi::offset_of(&s_nested_outer::s_inner::a));
static_assert(s_inner_minfo::member_offset<1>() == kon::qi::offset_of(&s_nested_outer::s_inner::b));

static_assert([] {
    s_nested_outer obj{
        {1, 'x'},
        2
    };
    s_nested_outer_minfo::member_get<"in">(obj).a = 42;
    s_nested_outer_minfo::member_get<1>(obj) = 7;
    s_inner_minfo::member_get<"b">(s_nested_outer_minfo::member_get<0>(obj)) = 'y';
    return s_nested_outer_minfo::member_get<"in">(obj).a == 42
        && s_inner_minfo::member_get<1>(obj.in) == 'y'
        && s_nested_outer_minfo::member_get<"c">(obj) == 7;
}());

static_assert([] {
    s_nested_outer obj{
        {1, 'x'},
        2
    };
    std::size_t own_count = 0, deep_count = 0, no_obj_count = 0, no_obj_deep_count = 0;

    s_nested_outer_minfo::for_each(obj, [&]<typename T, std::size_t I>(auto &&m) {
        static_assert(std::is_same_v<T, s_nested_outer>);
        static_assert(I == 0 || I == 1);
        using mtype = std::remove_cvref_t<decltype(m)>;
        if constexpr (I == 0) {
            static_assert(std::is_same_v<mtype, s_nested_outer::s_inner>);
            m.a = 10;
        } else {
            static_assert(std::is_same_v<mtype, int>);
            m = 20;
        }
        ++own_count;
    });
    s_nested_outer_minfo::for_each_deeply(obj, [&]<typename T, std::size_t I>(auto &&) {
        static_assert(std::is_same_v<T, s_nested_outer>);
        static_assert(s_nested_outer_minfo::member_name<I>() == (I == 0 ? "in" : "c"));
        ++deep_count;
    });

    auto check_index = [&]<typename T, std::size_t I>(std::size_t &counter) {
        static_assert(std::is_same_v<T, s_nested_outer>);
        static_assert(s_nested_outer_minfo::member_name<I>() == (I == 0 ? "in" : "c"));
        ++counter;
    };
    s_nested_outer_minfo::for_each([&]<typename T, std::size_t I>() {
        check_index.template operator()<T, I>(no_obj_count);
    });
    s_nested_outer_minfo::for_each_deeply([&]<typename T, std::size_t I>() {
        check_index.template operator()<T, I>(no_obj_deep_count);
    });

    // Nested struct members are not decomposed by for_each_deeply.
    return own_count == 2 && deep_count == 2 && no_obj_count == 2 && no_obj_deep_count == 2
        && obj.in.a == 10 && obj.c == 20;
}());

// std template member types and anonymous struct members.
struct s_std_members {
    std::pair<int, char> p;
    std::string_view sv;
    std::tuple<int, long, double> t;
};

struct s_anon_member_holder {
    struct {
        int x;
        char y;
    } anon;

    double z;
};

using s_std_minfo = kon::qi::reflect_c<s_std_members>;
static_assert(s_std_minfo::size() == 3);
static_assert(s_std_minfo::member_name<0>() == std::string_view{"p"});
static_assert(s_std_minfo::member_name<1>() == std::string_view{"sv"});
static_assert(s_std_minfo::member_name<2>() == std::string_view{"t"});
static_assert(s_std_minfo::member_index("p") == 0);
static_assert(s_std_minfo::member_index("sv") == 1);
static_assert(s_std_minfo::member_index("t") == 2);
static_assert(std::is_same_v<s_std_minfo::member_type<0>, std::pair<int, char>>);
static_assert(std::is_same_v<s_std_minfo::member_type<1>, std::string_view>);
static_assert(std::is_same_v<s_std_minfo::member_type<2>, std::tuple<int, long, double>>);
static_assert(s_std_minfo::member_offset<0>() == kon::qi::offset_of(&s_std_members::p));
static_assert(s_std_minfo::member_offset<1>() == kon::qi::offset_of(&s_std_members::sv));
static_assert(s_std_minfo::member_offset<2>() == kon::qi::offset_of(&s_std_members::t));

using s_anon_member_minfo = kon::qi::reflect_c<s_anon_member_holder>;
static_assert(s_anon_member_minfo::size() == 2);
static_assert(s_anon_member_minfo::member_name<0>() == std::string_view{"anon"});
static_assert(s_anon_member_minfo::member_name<1>() == std::string_view{"z"});
static_assert(s_anon_member_minfo::member_index("anon") == 0);
static_assert(s_anon_member_minfo::member_index("z") == 1);
static_assert(s_anon_member_minfo::member_index("x") == std::string_view::npos);
static_assert(std::is_same_v<s_anon_member_minfo::member_type<1>, double>);
static_assert(
    s_anon_member_minfo::member_offset<1>() == kon::qi::offset_of(&s_anon_member_holder::z));

// Local struct declared inside a function is reflected independently.
static_assert([] {
    struct local_struct {
        int local_a;
        char local_b;
    };

    using local_minfo = kon::qi::reflect_c<local_struct>;
    local_struct obj{3, 'c'};
    // MSVC misparses a member template call on a lambda-local type without `template`.
    local_minfo::template member_get<"local_a">(obj) = 9;
    return local_minfo::size() == 2
        && local_minfo::template member_name<0>() == std::string_view{"local_a"}
        && local_minfo::template member_name<1>() == std::string_view{"local_b"}
        && local_minfo::template member_get<1>(obj) == 'c'
        && local_minfo::template member_get<"local_a">(obj) == 9;
}());

// Long enclosing namespace prefixes are stripped from member names.
namespace qi_struct_test_long_ns { namespace inner_scope_with_long_name {

struct s_long_scoped {
    int alpha;
    double beta;
};

}} // namespace qi_struct_test_long_ns::inner_scope_with_long_name

using s_long_scoped_minfo =
    kon::qi::reflect_c<qi_struct_test_long_ns::inner_scope_with_long_name::s_long_scoped>;
static_assert(s_long_scoped_minfo::size() == 2);
static_assert(s_long_scoped_minfo::member_name<0>() == std::string_view{"alpha"});
static_assert(s_long_scoped_minfo::member_name<1>() == std::string_view{"beta"});
static_assert(s_long_scoped_minfo::member_index("alpha") == 0);
static_assert(s_long_scoped_minfo::member_index("beta") == 1);
} // namespace qi_struct_test

TEST_CASE("struct basic", "[struct]") {
    using qi_struct_test::s_foo3;
    using qi_struct_test::s_foo3_minfo;

    s_foo3 obj{0x123, 'x', 0.1};
    auto &a = s_foo3_minfo::member_get<0>(obj);
    auto &b = s_foo3_minfo::member_get<1>(obj);
    auto &c = s_foo3_minfo::member_get<2>(obj);
    REQUIRE(a == 0x123);
    REQUIRE(b == 'x');
    REQUIRE(c == 0.1);
    a = 0x321;
    b = 'y';
    REQUIRE(s_foo3_minfo::member_get<"a">(obj) == 0x321);
    REQUIRE(s_foo3_minfo::member_get<"b">(obj) == 'y');
    REQUIRE(s_foo3_minfo::member_get<"c">(obj) == 0.1);

    REQUIRE(s_foo3_minfo::member_get<0>(obj) == 0x321);
    REQUIRE(s_foo3_minfo::member_get<1>(obj) == 'y');
    REQUIRE(s_foo3_minfo::member_get<2>(obj) == 0.1);

    s_foo3_minfo::for_each([&]<typename T, std::size_t I>() {
        static_assert(std::is_same_v<T, s_foo3>);
        if constexpr (I == 0) {
            REQUIRE(s_foo3_minfo::member_get<I>(obj) == 0x321);
        } else if constexpr (I == 1) {
            REQUIRE(s_foo3_minfo::member_get<I>(obj) == 'y');
        } else {
            REQUIRE(s_foo3_minfo::member_get<I>(obj) == 0.1);
        }
    });

    s_foo3_minfo::for_each(obj, []<typename T, std::size_t I>(auto &&m) {
        static_assert(std::is_same_v<T, s_foo3>);
        if constexpr (I == 0) {
            REQUIRE(m == 0x321);
        } else if constexpr (I == 1) {
            REQUIRE(m == 'y');
        } else {
            REQUIRE(m == 0.1);
        }
    });
}