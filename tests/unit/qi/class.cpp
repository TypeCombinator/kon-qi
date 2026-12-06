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
    using member_pointers = kon::qi::value_pack<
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

    using member_pointers = kon::qi::value_pack<
        &bar::a,
        &bar::b
        //
        >;
    using parent_types = kon::qi::type_pack<foo>;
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
    using member_pointers = kon::qi::value_pack<&external_child::d>;
};

} // namespace

namespace kon::qi {
template <>
struct addon_register<external_child> {
    using parent_types = type_pack<foo>;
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