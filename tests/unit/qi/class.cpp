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
    static constexpr auto member_pointers = kon::qi::value_pack<
        &foo::a,
        &foo::b,
        &foo::c
        //
        >{};
};

using foo_minfo = kon::qi::reflect_c<foo>;

static_assert(foo_minfo::size() == 3);
static_assert(foo_minfo::member_name<0>() == std::string_view{"a"});
static_assert(foo_minfo::member_name<1>() == std::string_view{"b"});
static_assert(foo_minfo::member_name<2>() == std::string_view{"c"});

static_assert(foo_minfo::member_offset<0>() == 0);
static_assert(foo_minfo::member_offset<1>() == 8);
static_assert(foo_minfo::member_offset<2>() == 16);

static_assert(std::is_same_v<foo_minfo::member_type<0>, int>);
static_assert(std::is_same_v<foo_minfo::member_type<1>, double>);
static_assert(std::is_same_v<foo_minfo::member_type<2>, char>);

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


    foo_minfo::foreach(obj, []<std::size_t I>(auto &&m) {
        if constexpr (I == 0) {
            m = 0x456;
        } else if constexpr (I == 1) {
            m = 0.2;
        } else {
            m = 'z';
        }
    });

    foo_minfo::foreach(obj, []<std::size_t I>(auto &&m) {
        if constexpr (I == 0) {
            REQUIRE(m == 0x456);
        } else if constexpr (I == 1) {
            REQUIRE(m == 0.2);
        } else {
            REQUIRE(m == 'z');
        }
    });
}