// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/utility.hpp>
#include <utility>

namespace {

struct base {
    int x;
};

struct derived : base {
    int y;
};

struct unrelated {
    int z;
};

// Single non-virtual inheritance.
struct vbase {
    int x;
};

struct vderived : virtual vbase {
    int y;
};

// Virtual diamond: the shared base is unique, so the upcast is valid while
// the downcast is ill-formed.
struct dbase { };

struct dleft : virtual dbase { };

struct dright : virtual dbase { };

struct dderived
    : dleft
    , dright { };

// Non-virtual diamond: the common base is ambiguous and cannot be named.
struct nbase { };

struct nleft : nbase { };

struct nright : nbase { };

struct nderived
    : nleft
    , nright { };

enum class scoped_enum {
    a
};

enum unscoped_enum {
    b
};

enum unscoped_enum_fixed : unsigned long long {
    c
};

} // namespace

// is_virtual_base_of_c
static_assert(!kon::qi::is_virtual_base_of_c<base, derived>);
static_assert(kon::qi::is_virtual_base_of_c<vbase, vderived>);
static_assert(!kon::qi::is_virtual_base_of_c<base, unrelated>);
static_assert(!kon::qi::is_virtual_base_of_c<base, base>);
static_assert(kon::qi::is_virtual_base_of_c<dbase, dderived>);
static_assert(!kon::qi::is_virtual_base_of_c<dleft, dderived>);
static_assert(!kon::qi::is_virtual_base_of_c<nbase, nderived>);

// Non-class types must not trigger a hard error.
static_assert(!kon::qi::is_virtual_base_of_c<int, double>);
static_assert(!kon::qi::is_virtual_base_of_c<int &, double>);
static_assert(!kon::qi::is_virtual_base_of_c<void, base>);
static_assert(!kon::qi::is_virtual_base_of_c<base, int>);

using kon::qi::forward_inheritance;

#define FORWARD_INHERITANCE_TEST(_from_, _to_, _attr_)                                             \
    static_assert(std::is_same_v<                                                                  \
                  decltype(kon::qi::forward_inheritance<_to_, _from_>::invoke(                     \
                      std::declval<_from_ _attr_>())),                                             \
                  _to_ _attr_>)

FORWARD_INHERITANCE_TEST(derived, base, &);
FORWARD_INHERITANCE_TEST(derived, base, const &);
FORWARD_INHERITANCE_TEST(derived, base, &&);
FORWARD_INHERITANCE_TEST(derived, base, const &&);

// From defaults to To: identity forward
static_assert(std::is_same_v<
              decltype(forward_inheritance<derived>::invoke(std::declval<derived &>())),
              derived &>);
static_assert(std::is_same_v<
              decltype(forward_inheritance<derived>::invoke(std::declval<derived const &&>())),
              derived const &&>);

// is_object_c
static_assert(kon::qi::is_object_c<int>);
static_assert(kon::qi::is_object_c<const int>);
static_assert(kon::qi::is_object_c<volatile int>);
static_assert(kon::qi::is_object_c<int[3]>);
static_assert(kon::qi::is_object_c<const int[3]>);
static_assert(kon::qi::is_object_c<int[]>);
static_assert(kon::qi::is_object_c<int *>);
static_assert(kon::qi::is_object_c<base>);
static_assert(!kon::qi::is_object_c<void>);
static_assert(!kon::qi::is_object_c<const void>);
static_assert(!kon::qi::is_object_c<int &>);
static_assert(!kon::qi::is_object_c<int &&>);
static_assert(!kon::qi::is_object_c<void()>);
static_assert(!kon::qi::is_object_c<int(double) noexcept>);
static_assert(!kon::qi::is_object_c<int() const>);
static_assert(!kon::qi::is_object_c<int() &>);

// is_unscoped_enum_c
static_assert(kon::qi::is_unscoped_enum_c<unscoped_enum>);
static_assert(kon::qi::is_unscoped_enum_c<unscoped_enum_fixed>);
static_assert(kon::qi::is_unscoped_enum_c<const unscoped_enum>);
static_assert(kon::qi::is_unscoped_enum_c<volatile unscoped_enum>);
static_assert(kon::qi::is_unscoped_enum_c<const volatile unscoped_enum>);
static_assert(!kon::qi::is_unscoped_enum_c<scoped_enum>);
static_assert(!kon::qi::is_unscoped_enum_c<const scoped_enum>);

// Non-enum types must not trigger a hard error.
static_assert(!kon::qi::is_unscoped_enum_c<int>);
static_assert(!kon::qi::is_unscoped_enum_c<base>);
static_assert(!kon::qi::is_unscoped_enum_c<unscoped_enum &>);
static_assert(!kon::qi::is_unscoped_enum_c<unscoped_enum *>);
static_assert(!kon::qi::is_unscoped_enum_c<void>);
