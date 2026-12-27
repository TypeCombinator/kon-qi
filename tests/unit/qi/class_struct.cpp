// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/class.hpp>
#include <kon/qi/struct.hpp>
#include <catch2/catch_test_macros.hpp>

namespace qi_class_struct_test {

// Aggregate base class, reflected by automatic member scanning.
struct base_point {
    int x;
    int y;
};

// Derived class with manually registered members. kon_qi_parent_classes points at the
// aggregate base, so for_each_deeply switches from the member-pointer path to
// the automatic scanning path when it reaches base_point.
class derived_thing : public base_point {
    int z;

   public:
    constexpr derived_thing(int p_x, int p_y, int p_z) noexcept
        : base_point{p_x, p_y}
        , z{p_z} {
    }

    using kon_qi_member_variables = kon::qi::value_pack<&derived_thing::z>;
    using kon_qi_parent_classes = kon::qi::type_pack<base_point>;
};

// Third level: manual -> manual -> automatic.
class more_derived : public derived_thing {
    int w;

   public:
    constexpr more_derived(int p_x, int p_y, int p_z, int p_w) noexcept
        : derived_thing{p_x, p_y, p_z}
        , w{p_w} {
    }

    using kon_qi_member_variables = kon::qi::value_pack<&more_derived::w>;
    using kon_qi_parent_classes = kon::qi::type_pack<derived_thing>;
};

using base_minfo = kon::qi::reflect_c<base_point>;
using derived_minfo = kon::qi::reflect_c<derived_thing>;
using more_minfo = kon::qi::reflect_c<more_derived>;

// base_point has no kon_qi_member_variables, so the aggregate specialization scans it.
static_assert(base_minfo::size() == 2);
static_assert(base_minfo::member_name<0>() == std::string_view{"x"});
static_assert(base_minfo::member_name<1>() == std::string_view{"y"});
static_assert(std::is_same_v<base_minfo::member_type<0>, int>);

// derived_thing declares kon_qi_member_variables, so the member-pointer path is used.
static_assert(derived_minfo::size() == 1);
static_assert(derived_minfo::member_name<0>() == std::string_view{"z"});
static_assert(std::is_same_v<derived_minfo::member_type<0>, int>);

// Inherited members are not part of the derived reflection.
static_assert(derived_minfo::member_index("x") == std::string_view::npos);

static_assert(more_minfo::size() == 1);
static_assert(more_minfo::member_name<0>() == std::string_view{"w"});

// The member-pointer path accepts a derived object directly. The automatic
// scanning path works on the reflected type itself, so the base sub-object is
// passed explicitly.
consteval bool mixed_member_get() noexcept {
    derived_thing obj{7, 8, 9};
    base_point& base = obj;
    return base_minfo::member_get<0>(base) == 7 && base_minfo::member_get<1>(base) == 8
        && derived_minfo::member_get<0>(obj) == 9;
}

static_assert(mixed_member_get());

// for_each_deeply crosses both specializations: manual, manual, then automatic.
consteval bool mixed_deep_visit() noexcept {
    more_derived obj{1, 2, 3, 4};
    int x = 0;
    int y = 0;
    int z = 0;
    int w = 0;
    more_minfo::for_each_deeply(obj, [&]<typename T, std::size_t I>(auto&& m) {
        if constexpr (std::is_same_v<T, more_derived>) {
            w = m;
        } else if constexpr (std::is_same_v<T, derived_thing>) {
            z = m;
        } else {
            static_assert(std::is_same_v<T, base_point>);
            if constexpr (I == 0) {
                x = m;
            } else {
                y = m;
            }
        }
    });
    return x == 1 && y == 2 && z == 3 && w == 4;
}

static_assert(mixed_deep_visit());

} // namespace qi_class_struct_test

using namespace qi_class_struct_test;

TEST_CASE("class_struct mixed registration", "[class_struct]") {
    more_derived obj{1, 2, 3, 4};

    int visited = 0;
    more_minfo::for_each_deeply(obj, [&]<typename T, std::size_t I>(auto&& m) {
        visited++;
        m += 10;
    });
    REQUIRE(visited == 4);

    REQUIRE(static_cast<base_point&>(obj).x == 11);
    REQUIRE(static_cast<base_point&>(obj).y == 12);
    REQUIRE(derived_minfo::member_get<0>(obj) == 13);
    REQUIRE(more_minfo::member_get<0>(obj) == 14);
}
