// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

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
static_assert(kon::qi::enum_value_name<e_foo::v0>() == std::string_view{"v0"});
static_assert(kon::qi::enum_value_name<e_foo::v1>() == std::string_view{"v1"});
static_assert(kon::qi::enum_value_name<e_foo::v2>() == std::string_view{"v2"});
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

namespace {

enum ue_foo {
    ue_foo_a,
    ue_foo_b,
};

enum ue_bar {
    ue_bar_a = 3,
    ue_bar_b = 7,
};

enum ue_baz {
    ue_baz_a = -3,
    ue_baz_b = 4,
};

using ue_foo_infos = kon::qi::reflect_e<ue_foo>;
static_assert(ue_foo_infos::is_continuous());
static_assert(ue_foo_infos::size() == 2);
static_assert(kon::qi::enum_value_name<ue_foo_a>() == std::string_view{"ue_foo_a"});
static_assert(kon::qi::enum_value_name<ue_foo_b>() == std::string_view{"ue_foo_b"});
static_assert(ue_foo_infos::to_name(ue_foo_a) == std::string_view{"ue_foo_a"});
static_assert(ue_foo_infos::to_name(ue_foo_b) == std::string_view{"ue_foo_b"});
static_assert(ue_foo_infos::to_rank("ue_foo_a") == 0);
static_assert(ue_foo_infos::to_rank("ue_foo_b") == 1);
static_assert(ue_foo_infos::to_rank("ue_foo_c") == std::string_view::npos);
static_assert(ue_foo_infos::to_value_from_rank(0) == ue_foo_a);
static_assert(ue_foo_infos::to_value_from_rank(1) == ue_foo_b);

using ue_bar_infos = kon::qi::reflect_e<ue_bar>;
static_assert(!ue_bar_infos::is_continuous());
static_assert(ue_bar_infos::size() == 2);
static_assert(ue_bar_infos::to_name(ue_bar_a) == std::string_view{"ue_bar_a"});
static_assert(ue_bar_infos::to_name(ue_bar_b) == std::string_view{"ue_bar_b"});
static_assert(ue_bar_infos::to_rank("ue_bar_a") == 0);
static_assert(ue_bar_infos::to_rank("ue_bar_b") == 1);
static_assert(ue_bar_infos::to_value_from_rank(0) == ue_bar_a);
static_assert(ue_bar_infos::to_value_from_rank(1) == ue_bar_b);

using ue_baz_infos = kon::qi::reflect_e<ue_baz>;
static_assert(!ue_baz_infos::is_continuous());
static_assert(ue_baz_infos::size() == 2);
static_assert(ue_baz_infos::to_name(ue_baz_a) == std::string_view{"ue_baz_a"});
static_assert(ue_baz_infos::to_name(ue_baz_b) == std::string_view{"ue_baz_b"});
static_assert(ue_baz_infos::to_rank("ue_baz_a") == 0);
static_assert(ue_baz_infos::to_rank("ue_baz_b") == 1);
static_assert(ue_baz_infos::to_value_from_rank(0) == ue_baz_a);
static_assert(ue_baz_infos::to_value_from_rank(1) == ue_baz_b);

// Unscoped enum declared in a struct.
struct ue_holder {
    enum ue_nested {
        ue_nested_a = -1,
        ue_nested_b,
        ue_nested_c = 4,
    };
};

using ue_nested_infos = kon::qi::reflect_e<ue_holder::ue_nested>;
static_assert(!ue_nested_infos::is_continuous());
static_assert(ue_nested_infos::size() == 3);
static_assert(kon::qi::enum_value_name<ue_holder::ue_nested_a>() == std::string_view{"ue_nested_a"});
static_assert(kon::qi::enum_value_name<ue_holder::ue_nested_b>() == std::string_view{"ue_nested_b"});
static_assert(kon::qi::enum_value_name<ue_holder::ue_nested_c>() == std::string_view{"ue_nested_c"});
static_assert(ue_nested_infos::min() == ue_holder::ue_nested_a);
static_assert(ue_nested_infos::max() == ue_holder::ue_nested_c);
static_assert(ue_nested_infos::to_name(ue_holder::ue_nested_a) == std::string_view{"ue_nested_a"});
static_assert(ue_nested_infos::to_name(ue_holder::ue_nested_b) == std::string_view{"ue_nested_b"});
static_assert(ue_nested_infos::to_name(ue_holder::ue_nested_c) == std::string_view{"ue_nested_c"});
static_assert(ue_nested_infos::to_name(static_cast<ue_holder::ue_nested>(2)) == std::string_view{});
static_assert(ue_nested_infos::to_rank("ue_nested_a") == 0);
static_assert(ue_nested_infos::to_rank("ue_nested_b") == 1);
static_assert(ue_nested_infos::to_rank("ue_nested_c") == 2);
static_assert(ue_nested_infos::to_rank("ue_nested_d") == std::string_view::npos);
static_assert(ue_nested_infos::to_value_from_rank(0) == ue_holder::ue_nested_a);
static_assert(ue_nested_infos::to_value_from_rank(1) == ue_holder::ue_nested_b);
static_assert(ue_nested_infos::to_value_from_rank(2) == ue_holder::ue_nested_c);

// Unscoped enum declared in a function body.
constexpr bool check_unscoped_enum_in_function() noexcept {
    enum ue_local {
        ue_local_a = -2,
        ue_local_b,
        ue_local_c = 5,
    };

    using ue_local_infos = kon::qi::reflect_e<ue_local>;
    static_assert(!ue_local_infos::is_continuous());
    static_assert(ue_local_infos::size() == 3);
    static_assert(ue_local_infos::min() == ue_local_a);
    static_assert(ue_local_infos::max() == ue_local_c);
    static_assert(ue_local_infos::to_name(ue_local_a) == std::string_view{"ue_local_a"});
    static_assert(ue_local_infos::to_name(ue_local_b) == std::string_view{"ue_local_b"});
    static_assert(ue_local_infos::to_name(ue_local_c) == std::string_view{"ue_local_c"});
    static_assert(ue_local_infos::to_name(static_cast<ue_local>(0)) == std::string_view{});
    static_assert(ue_local_infos::to_rank("ue_local_a") == 0);
    static_assert(ue_local_infos::to_rank("ue_local_b") == 1);
    static_assert(ue_local_infos::to_rank("ue_local_c") == 2);
    static_assert(ue_local_infos::to_rank("ue_local_d") == std::string_view::npos);
    static_assert(ue_local_infos::to_value_from_rank(0) == ue_local_a);
    static_assert(ue_local_infos::to_value_from_rank(1) == ue_local_b);
    static_assert(ue_local_infos::to_value_from_rank(2) == ue_local_c);
    return true;
}

static_assert(check_unscoped_enum_in_function());

} // namespace

namespace qi_enum_test {
// Unscoped enum declared in a struct, outside an anonymous namespace.
struct ue_named_holder {
    enum ue_named_nested {
        ue_named_nested_a = -3,
        ue_named_nested_b,
        ue_named_nested_c = 2,
    };
};

using ue_named_nested_infos = kon::qi::reflect_e<ue_named_holder::ue_named_nested>;
static_assert(!ue_named_nested_infos::is_continuous());
static_assert(ue_named_nested_infos::size() == 3);
static_assert(ue_named_nested_infos::min() == ue_named_holder::ue_named_nested_a);
static_assert(ue_named_nested_infos::max() == ue_named_holder::ue_named_nested_c);
static_assert(
    ue_named_nested_infos::to_name(ue_named_holder::ue_named_nested_a)
    == std::string_view{"ue_named_nested_a"});
static_assert(
    ue_named_nested_infos::to_name(ue_named_holder::ue_named_nested_b)
    == std::string_view{"ue_named_nested_b"});
static_assert(
    ue_named_nested_infos::to_name(ue_named_holder::ue_named_nested_c)
    == std::string_view{"ue_named_nested_c"});
static_assert(
    ue_named_nested_infos::to_name(static_cast<ue_named_holder::ue_named_nested>(0))
    == std::string_view{});
static_assert(ue_named_nested_infos::to_rank("ue_named_nested_a") == 0);
static_assert(ue_named_nested_infos::to_rank("ue_named_nested_b") == 1);
static_assert(ue_named_nested_infos::to_rank("ue_named_nested_c") == 2);
static_assert(ue_named_nested_infos::to_rank("ue_named_nested_d") == std::string_view::npos);
static_assert(ue_named_nested_infos::to_value_from_rank(0) == ue_named_holder::ue_named_nested_a);
static_assert(ue_named_nested_infos::to_value_from_rank(1) == ue_named_holder::ue_named_nested_b);
static_assert(ue_named_nested_infos::to_value_from_rank(2) == ue_named_holder::ue_named_nested_c);

// Unscoped enum declared in a function body, outside an anonymous namespace.
constexpr bool check_unscoped_enum_in_named_function() noexcept {
    enum ue_named_local {
        ue_named_local_a = 1,
        ue_named_local_b = 6,
        ue_named_local_c,
    };

    using ue_named_local_infos = kon::qi::reflect_e<ue_named_local>;
    static_assert(!ue_named_local_infos::is_continuous());
    static_assert(ue_named_local_infos::size() == 3);
    static_assert(ue_named_local_infos::min() == ue_named_local_a);
    static_assert(ue_named_local_infos::max() == ue_named_local_c);
    static_assert(
        ue_named_local_infos::to_name(ue_named_local_a) == std::string_view{"ue_named_local_a"});
    static_assert(
        ue_named_local_infos::to_name(ue_named_local_b) == std::string_view{"ue_named_local_b"});
    static_assert(
        ue_named_local_infos::to_name(ue_named_local_c) == std::string_view{"ue_named_local_c"});
    static_assert(
        ue_named_local_infos::to_name(static_cast<ue_named_local>(0)) == std::string_view{});
    static_assert(ue_named_local_infos::to_rank("ue_named_local_a") == 0);
    static_assert(ue_named_local_infos::to_rank("ue_named_local_b") == 1);
    static_assert(ue_named_local_infos::to_rank("ue_named_local_c") == 2);
    static_assert(ue_named_local_infos::to_rank("ue_named_local_d") == std::string_view::npos);
    static_assert(ue_named_local_infos::to_value_from_rank(0) == ue_named_local_a);
    static_assert(ue_named_local_infos::to_value_from_rank(1) == ue_named_local_b);
    static_assert(ue_named_local_infos::to_value_from_rank(2) == ue_named_local_c);
    return true;
}

static_assert(check_unscoped_enum_in_named_function());
} // namespace qi_enum_test

// Unscoped enum declared in the global namespace, so its pretty name carries no
// enclosing scope prefix to strip.
enum qi_enum_global_unscoped {
    qi_enum_global_unscoped_a = 1,
    qi_enum_global_unscoped_b = 4,
};

using qi_enum_global_unscoped_infos = kon::qi::reflect_e<qi_enum_global_unscoped>;
static_assert(!qi_enum_global_unscoped_infos::is_continuous());
static_assert(qi_enum_global_unscoped_infos::size() == 2);
static_assert(
    kon::qi::enum_value_name<qi_enum_global_unscoped_a>()
    == std::string_view{"qi_enum_global_unscoped_a"});
static_assert(
    kon::qi::enum_value_name<qi_enum_global_unscoped_b>()
    == std::string_view{"qi_enum_global_unscoped_b"});
static_assert(qi_enum_global_unscoped_infos::min() == qi_enum_global_unscoped_a);
static_assert(qi_enum_global_unscoped_infos::max() == qi_enum_global_unscoped_b);
static_assert(
    qi_enum_global_unscoped_infos::to_name(qi_enum_global_unscoped_a)
    == std::string_view{"qi_enum_global_unscoped_a"});
static_assert(
    qi_enum_global_unscoped_infos::to_name(qi_enum_global_unscoped_b)
    == std::string_view{"qi_enum_global_unscoped_b"});
static_assert(
    qi_enum_global_unscoped_infos::to_name(static_cast<qi_enum_global_unscoped>(2))
    == std::string_view{});
static_assert(qi_enum_global_unscoped_infos::to_rank("qi_enum_global_unscoped_a") == 0);
static_assert(qi_enum_global_unscoped_infos::to_rank("qi_enum_global_unscoped_b") == 1);
static_assert(
    qi_enum_global_unscoped_infos::to_rank("qi_enum_global_unscoped_c") == std::string_view::npos);
static_assert(qi_enum_global_unscoped_infos::to_value_from_rank(0) == qi_enum_global_unscoped_a);
static_assert(qi_enum_global_unscoped_infos::to_value_from_rank(1) == qi_enum_global_unscoped_b);

#if not defined(__clang__)
// Clang renders enumerators of an enum nested in a class template as
// `(type)value` in __PRETTY_FUNCTION__, so their names cannot be recovered.
// GCC and MSVC print the enumerator name and are unaffected.
template <typename T>
struct qi_enum_template_holder {
    enum class qi_enum_template_nested {
        qi_enum_template_nested_a = 1,
        qi_enum_template_nested_b = 4,
    };
};

using qi_enum_template_nested_infos =
    kon::qi::reflect_e<qi_enum_template_holder<int>::qi_enum_template_nested>;
static_assert(!qi_enum_template_nested_infos::is_continuous());
static_assert(qi_enum_template_nested_infos::size() == 2);
static_assert(
    kon::qi::enum_value_name<
        qi_enum_template_holder<int>::qi_enum_template_nested::qi_enum_template_nested_a>()
    == std::string_view{"qi_enum_template_nested_a"});
static_assert(
    kon::qi::enum_value_name<
        qi_enum_template_holder<int>::qi_enum_template_nested::qi_enum_template_nested_b>()
    == std::string_view{"qi_enum_template_nested_b"});
static_assert(
    qi_enum_template_nested_infos::min()
    == qi_enum_template_holder<int>::qi_enum_template_nested::qi_enum_template_nested_a);
static_assert(
    qi_enum_template_nested_infos::max()
    == qi_enum_template_holder<int>::qi_enum_template_nested::qi_enum_template_nested_b);
static_assert(
    qi_enum_template_nested_infos::to_name(
        qi_enum_template_holder<int>::qi_enum_template_nested::qi_enum_template_nested_a)
    == std::string_view{"qi_enum_template_nested_a"});
static_assert(
    qi_enum_template_nested_infos::to_name(
        qi_enum_template_holder<int>::qi_enum_template_nested::qi_enum_template_nested_b)
    == std::string_view{"qi_enum_template_nested_b"});
static_assert(qi_enum_template_nested_infos::to_rank("qi_enum_template_nested_a") == 0);
static_assert(qi_enum_template_nested_infos::to_rank("qi_enum_template_nested_b") == 1);
static_assert(
    qi_enum_template_nested_infos::to_value_from_rank(0)
    == qi_enum_template_holder<int>::qi_enum_template_nested::qi_enum_template_nested_a);
static_assert(
    qi_enum_template_nested_infos::to_value_from_rank(1)
    == qi_enum_template_holder<int>::qi_enum_template_nested::qi_enum_template_nested_b);
#endif
