// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/struct.hpp>

#if defined(KON_QI_ENABLE_INLINE_ADDON)
struct point {
    using kon_qi_host_type = point;
    // Specify the range of the number of struct members.
    static constexpr std::size_t kon_qi_count_range[2] = {0, 5};

    double KON_QI_IADDON_M(x, 10, 'X');
    double KON_QI_IADDON_M(y, 20);
    // No annotation for the z.
    double z;

    KON_QI_IADDON_INIT();
};

static_assert(kon::qi::has_struct_count_range_c<point>);
#else
struct point {
    double x;
    double y;
    double z;

    template <typename kon_qi_host_type = point>
    struct addon_register {
        // Specify the range of the number of struct members.
        static constexpr std::size_t kon_qi_count_range[2] = {0, 5};

        KON_QI_ADDON_M(x, 10, 'X');
        KON_QI_ADDON_M(y, 20);
        // No annotation for the z.

        KON_QI_ADDON_INIT();
    };
};

static_assert(kon::qi::has_struct_count_range_c<point::addon_register<>>);
#endif

using minfo = kon::qi::reflect_c<point>;
using addon = minfo::addon_type;

static_assert(kon::qi::has_struct_count_range_c<addon>);

using px_addon = addon::of<minfo::addon_tag_t<0>>;
static_assert(px_addon::size() == 2);
static_assert(px_addon::get<0>() == 10);
static_assert(px_addon::get<1>() == 'X');

using py_addon = addon::of<minfo::addon_tag_t<1>>;
static_assert(py_addon::size() == 1);
static_assert(py_addon::get<0>() == 20);

using pz_addon = addon::of<minfo::addon_tag_t<2>>;
static_assert(pz_addon::size() == 0);

int main(int argc, char *argv[]) {
    return 0;
}