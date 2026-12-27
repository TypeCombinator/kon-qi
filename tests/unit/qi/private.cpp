// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/class.hpp>
#include <kon/qi/private.hpp>
#include <string_view>
#include <type_traits>

namespace {
struct foo {
   protected:
    int a{10};
    char b{'b'};

   private:
    long c{20};
    unsigned char d{200};
};
} // namespace

namespace kon::qi {
template struct private_access_push<foo, &foo::a, &foo::b, &foo::c, &foo::d>;
} // namespace kon::qi

namespace {
inline constexpr auto foo_members = kon_qi_private_access_pull(kon::qi::private_access_key<foo>{});

static_assert(foo{}.*(foo_members.get<0>()) == 10);
static_assert(foo{}.*(foo_members.get<1>()) == 'b');
static_assert(foo{}.*(foo_members.get<2>()) == 20);
static_assert(foo{}.*(foo_members.get<3>()) == 200);
} // namespace

namespace kon::qi {
template <>
struct addon_register<foo> {
    using kon_qi_member_variables =
        decltype(kon_qi_private_access_pull(kon::qi::private_access_key<foo>{}));
};
} // namespace kon::qi

namespace {
using foo_minfo = kon::qi::reflect_c<foo>;

static_assert(foo_minfo::size() == 4);

static_assert(foo_minfo::member_name<0>() == std::string_view{"a"});
static_assert(foo_minfo::member_name<1>() == std::string_view{"b"});
static_assert(foo_minfo::member_name<2>() == std::string_view{"c"});
static_assert(foo_minfo::member_name<3>() == std::string_view{"d"});

static_assert(foo_minfo::member_index("c") == 2);
static_assert(foo_minfo::member_index("e") == std::string_view::npos);

static_assert(foo_minfo::member_offset<0>() == 0);
static_assert(foo_minfo::member_offset<1>() == sizeof(int));
static_assert(foo_minfo::member_offset<2>() == 2 * sizeof(int));

static_assert(std::is_same_v<foo_minfo::member_type<0>, int>);
static_assert(std::is_same_v<foo_minfo::member_type<1>, char>);
static_assert(std::is_same_v<foo_minfo::member_type<2>, long>);
static_assert(std::is_same_v<foo_minfo::member_type<3>, unsigned char>);

constexpr foo foo_obj{};
static_assert(foo_minfo::member_get<0>(foo_obj) == 10);
static_assert(foo_minfo::member_get<1>(foo_obj) == 'b');
static_assert(foo_minfo::member_get<2>(foo_obj) == 20);
static_assert(foo_minfo::member_get<3>(foo_obj) == 200);

constexpr bool foo_for_each_written = [] {
    foo obj{};
    foo_minfo::for_each(obj, []<typename T, std::size_t I>(auto &m) {
        static_assert(std::is_same_v<T, foo>);
        m = static_cast<std::remove_cvref_t<decltype(m)>>(I + 1);
    });
    return foo_minfo::member_get<0>(obj) == 1 && foo_minfo::member_get<1>(obj) == 2
        && foo_minfo::member_get<2>(obj) == 3 && foo_minfo::member_get<3>(obj) == 4;
}();
static_assert(foo_for_each_written);
} // namespace
