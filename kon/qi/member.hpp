// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#ifndef MEMBER_692AFE14_9E46_46F0_B589_38EC5223AFD9
#define MEMBER_692AFE14_9E46_46F0_B589_38EC5223AFD9
#include <memory>
#include <kon/qi/name.hpp>

namespace kon {
//
namespace qi {
namespace detail {
template <typename T, typename M>
constexpr void touch_member_pointer(M T::*field) noexcept;
} // namespace detail

template <auto M>
concept is_member_pointer_c = requires() { detail::touch_member_pointer(M); };

template <typename T, typename M>
constexpr std::size_t offset_of(M T::*field) noexcept {
    union U {
        unsigned char buffer[sizeof(T)];
        T t;

        constexpr U() noexcept {
        }

        constexpr ~U() noexcept {
        }
    } u{};

    std::size_t start = 0;
    std::size_t end = sizeof(T);
    const void *target = static_cast<const void *>(std::addressof(u.t.*field));
    while (start < end) {
        std::size_t m = (start + end) >> 1;
        if (u.buffer + m == target) {
            return m;
        }
        if (u.buffer + m < target) {
            start = m + 1;
        } else {
            end = m;
        }
    }
    return 0;
}

template <auto M>
consteval std::string_view member_name() noexcept {
    std::string_view name = kon::qi::pretty_value_name<M>();
    std::size_t offset = name.rfind("::") + 2;
    return {name.data() + offset, name.size() - offset};
}


template <auto M>
struct member_pointer_access;

template <typename T, typename MT, MT T::*M>
struct member_pointer_access<M> {
    using container_type = T;
    using member_type = MT;
};

} // namespace qi
} // namespace kon
#endif // member.hpp