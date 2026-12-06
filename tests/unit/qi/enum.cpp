// Copyright (c) 2026 TypeCombinator <typecombinator@foxmail.com>
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying file LICENSE_1_0.txt
// or copy at http://www.boost.org/LICENSE_1_0.txt)

#include <kon/qi/enum.hpp>

namespace qi_enum_test {
// An empty enum type.
enum class e_foo0 {
};
using e_foo0_infos = kon::qi::reflect_e<e_foo0>;
static_assert(e_foo0_infos::is_continuous());
static_assert(e_foo0_infos::size() == 0);

enum class e_foo {
    v0 = 1,
    v1 = -5,
    v2,
};
using e_foo_infos = kon::qi::reflect_e<e_foo>;
static_assert(!e_foo_infos::is_continuous());
static_assert(e_foo_infos::size() == 3);
static_assert(e_foo_infos::to_name(e_foo::v2) == std::string_view{"v2"});
static_assert(e_foo_infos::to_name(e_foo::v1) == std::string_view{"v1"});
static_assert(e_foo_infos::to_name(e_foo::v2) == std::string_view{"v2"});
static_assert(e_foo_infos::to_rank("v8") == std::string_view::npos);
static_assert(e_foo_infos::to_rank("v0") != std::string_view::npos);
static_assert(e_foo_infos::to_rank("v1") != std::string_view::npos);
static_assert(e_foo_infos::to_rank("v2") != std::string_view::npos);
static_assert(e_foo_infos::to_value_from_rank(e_foo_infos::to_rank("v0")) == e_foo::v0);
static_assert(e_foo_infos::to_value_from_rank(e_foo_infos::to_rank("v1")) == e_foo::v1);
static_assert(e_foo_infos::to_value_from_rank(e_foo_infos::to_rank("v2")) == e_foo::v2);


enum class e_foo_c {
    v0 = -1,
    v1,
    v2,
    v3,
};
using e_foo_c_infos = kon::qi::reflect_e<e_foo_c>;
static_assert(e_foo_c_infos::is_continuous());
static_assert(e_foo_c_infos::size() == 4);
static_assert(e_foo_c_infos::to_rank("v8") == std::string_view::npos);
static_assert(e_foo_c_infos::to_rank("v0") != std::string_view::npos);
static_assert(e_foo_c_infos::to_rank("v1") != std::string_view::npos);
static_assert(e_foo_c_infos::to_rank("v3") != std::string_view::npos);
static_assert(e_foo_c_infos::to_name(e_foo_c::v0) == std::string_view{"v0"});
static_assert(e_foo_c_infos::to_name(e_foo_c::v1) == std::string_view{"v1"});
static_assert(e_foo_c_infos::to_name(e_foo_c::v2) == std::string_view{"v2"});
static_assert(e_foo_c_infos::to_name(e_foo_c::v3) == std::string_view{"v3"});
static_assert(e_foo_c_infos::to_value_from_rank(e_foo_c_infos::to_rank("v0")) == e_foo_c::v0);
static_assert(e_foo_c_infos::to_value_from_rank(e_foo_c_infos::to_rank("v1")) == e_foo_c::v1);
static_assert(e_foo_c_infos::to_value_from_rank(e_foo_c_infos::to_rank("v2")) == e_foo_c::v2);
static_assert(e_foo_c_infos::to_value_from_rank(e_foo_c_infos::to_rank("v3")) == e_foo_c::v3);
} // namespace qi_enum_test

namespace {
enum class e_bar {
    v0 = -1,
    v1,
    v2 = 6,
    v3,
};
} // namespace

using e_bar_infos = kon::qi::reflect_e<e_bar>;
static_assert(!e_bar_infos::is_continuous());
static_assert(e_bar_infos::size() == 4);
static_assert(e_bar_infos::to_rank("v8") == std::string_view::npos);
static_assert(e_bar_infos::to_rank("v0") != std::string_view::npos);
static_assert(e_bar_infos::to_rank("v1") != std::string_view::npos);
static_assert(e_bar_infos::to_rank("v3") != std::string_view::npos);
static_assert(e_bar_infos::to_name(e_bar::v0) == std::string_view{"v0"});
static_assert(e_bar_infos::to_name(e_bar::v1) == std::string_view{"v1"});
static_assert(e_bar_infos::to_name(e_bar::v2) == std::string_view{"v2"});
static_assert(e_bar_infos::to_name(e_bar::v3) == std::string_view{"v3"});
static_assert(e_bar_infos::to_value_from_rank(e_bar_infos::to_rank("v0")) == e_bar::v0);
static_assert(e_bar_infos::to_value_from_rank(e_bar_infos::to_rank("v1")) == e_bar::v1);
static_assert(e_bar_infos::to_value_from_rank(e_bar_infos::to_rank("v2")) == e_bar::v2);
static_assert(e_bar_infos::to_value_from_rank(e_bar_infos::to_rank("v3")) == e_bar::v3);