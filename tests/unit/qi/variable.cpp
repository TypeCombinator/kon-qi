// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/variable.hpp>
#include <string_view>
#include <tuple>
#include <utility>

namespace {
struct payload {
    int value;
};

static payload free_variable{};

static_assert(kon::qi::variable_name<&free_variable>() == std::string_view{"free_variable"});


// Nested subobject names such as `free_variable.value` are not reliably
// supported because each compiler prints them differently, so only the
// compiler-specific raw output is asserted here.
#if defined(__clang__)
static_assert(
    kon::qi::variable_name<&free_variable.value>() == std::string_view{"free_variable.value"});
#elif defined(__GNUC__)
static_assert(kon::qi::variable_name<&free_variable.value>() == std::string_view{"value"});
#else // defined(_MSC_VER)
static_assert(kon::qi::variable_name<&free_variable.value>() == std::string_view{"free_variable."});
#endif
} // namespace

int qi_variable_name_test_global_var = 0;
static int qi_variable_name_test_internal_var = 0;
constexpr int qi_variable_name_test_constexpr_var = 0;

namespace qi_variable_name_test {

int namespaced_var = 0;

namespace inner {

int nested_var = 0;

} // namespace inner

struct host {
    static int static_var;
    static constexpr int constexpr_static_var = 0;
    inline static int inline_static_var = 0;
};

int host::static_var = 0;

template <typename T>
T variable_template = T{};

template <typename T, int N>
T multi_param_variable_template = T{};

template <typename T>
struct box {
    static T non_static_value;
};

template <typename T>
T box<T>::non_static_value = T{};

struct pointer_var_host {
    static int *pointer_var;
};

int payload_value = 0;
int *pointer_var_host::pointer_var = &payload_value;
int array_var[4] = {};

int free_fun(int) {
    return 0;
}

struct method_host {
    int member;
    int method(int) const;
};

} // namespace qi_variable_name_test

// Global namespace variables with different linkage and storage.
static_assert(
    kon::qi::variable_name<&qi_variable_name_test_global_var>()
    == std::string_view{"qi_variable_name_test_global_var"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test_internal_var>()
    == std::string_view{"qi_variable_name_test_internal_var"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test_constexpr_var>()
    == std::string_view{"qi_variable_name_test_constexpr_var"});

// Namespace and nested namespace scopes are stripped.
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::namespaced_var>()
    == std::string_view{"namespaced_var"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::inner::nested_var>()
    == std::string_view{"nested_var"});

// Static data members of a class.
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::host::static_var>()
    == std::string_view{"static_var"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::host::constexpr_static_var>()
    == std::string_view{"constexpr_static_var"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::host::inline_static_var>()
    == std::string_view{"inline_static_var"});

// Variable templates keep the template name only.
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::variable_template<int>>()
    == std::string_view{"variable_template"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::multi_param_variable_template<double, 7>>()
    == std::string_view{"multi_param_variable_template"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::variable_template<std::pair<int, char>>>()
    == std::string_view{"variable_template"});

// Static data members of class templates with complex template arguments.
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::box<std::pair<int, char>>::non_static_value>()
    == std::string_view{"non_static_value"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::box<std::tuple<int, long>>::non_static_value>()
    == std::string_view{"non_static_value"});

// Different value types do not affect the extracted name.
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::payload_value>()
    == std::string_view{"payload_value"});
static_assert(
    kon::qi::variable_name<&qi_variable_name_test::pointer_var_host::pointer_var>()
    == std::string_view{"pointer_var"});

// is_variable_c accepts addresses of variables, including static data members,
// variable templates, arrays and pointers.
static_assert(kon::qi::is_variable_c<&free_variable>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test_global_var>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test_internal_var>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test_constexpr_var>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test::namespaced_var>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test::inner::nested_var>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test::host::static_var>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test::variable_template<int>>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test::payload_value>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test::pointer_var_host::pointer_var>);
static_assert(kon::qi::is_variable_c<&qi_variable_name_test::array_var>);

// Non-variable template arguments are rejected.
static_assert(!kon::qi::is_variable_c<0>);
static_assert(!kon::qi::is_variable_c<42>);
static_assert(!kon::qi::is_variable_c<'a'>);
static_assert(!kon::qi::is_variable_c<true>);
static_assert(!kon::qi::is_variable_c<nullptr>);
static_assert(!kon::qi::is_variable_c<&qi_variable_name_test::free_fun>);
static_assert(!kon::qi::is_variable_c<&qi_variable_name_test::method_host::method>);
static_assert(!kon::qi::is_variable_c<&qi_variable_name_test::method_host::member>);

// A null object pointer has the right type, so the type-only concept accepts it.
static_assert(kon::qi::is_variable_c<static_cast<int *>(nullptr)>);
