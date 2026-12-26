// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/member.hpp>

namespace qi_member_test {
struct s_foo3 {
    int a;
    char b;
    const double c;
};

static_assert(kon::qi::member_name<&s_foo3::a>() == std::string_view{"a"});
static_assert(kon::qi::member_name<&s_foo3::b>() == std::string_view{"b"});
static_assert(kon::qi::member_name<&s_foo3::c>() == std::string_view{"c"});

static_assert(kon::qi::offset_of(&s_foo3::a) == 0);
static_assert(kon::qi::offset_of(&s_foo3::b) == 4);
static_assert(kon::qi::offset_of(&s_foo3::c) == 8);

static_assert(kon::qi::is_member_pointer_c<&s_foo3::a>);
static_assert(kon::qi::is_member_pointer_c<&s_foo3::c>);
static_assert(!kon::qi::is_member_pointer_c<s_foo3{}>);
static_assert(!kon::qi::is_member_pointer_c<int{}>);
static_assert(!kon::qi::is_member_pointer_c<nullptr>);
} // namespace qi_member_test
