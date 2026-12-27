// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#ifndef CLASS_46BB8A86_793F_4E61_ADCB_09B664C49DDB
#define CLASS_46BB8A86_793F_4E61_ADCB_09B664C49DDB
#include <kon/qi/member.hpp>
#include <kon/qi/addon.hpp>

namespace kon {
//
namespace qi {

template <typename T>
concept have_internal_parent_classes_c = requires() { typename T::kon_qi_parent_classes; };

template <typename T>
concept have_external_parent_classes_c =
    requires() { typename addon_register<T>::kon_qi_parent_classes; };

namespace detail {

template <typename From>
struct base_cursor {
    const From *m_ptr;

    template <typename To>
        requires std::is_base_of_v<To, From>
    consteval base_cursor<To> operator+(std::type_identity<To>) const noexcept {
        return {static_cast<const To *>(m_ptr)};
    }
};
} // namespace detail

// Byte offset of the Base sub-object inside Derived. Path... lists every class
// from Derived's side down to Base, with Base as the last element.
template <typename Derived, typename... Path>
// requires requires(const Derived *p) {
//     (detail::base_cursor<Derived>{p} + ... + std::type_identity<Path>{});
// }
consteval std::size_t base_offset() noexcept {
    union U {
        unsigned char buffer[sizeof(Derived)];
        Derived d;

        constexpr U() noexcept {
        }

        constexpr ~U() noexcept {
        }
    } u{};

    // Sub-object addresses of one complete object are totally ordered, so the
    // offset can be found by binary search instead of a byte-wise scan.
    const unsigned char *init = u.buffer;
    const void *target =
        (detail::base_cursor<Derived>{&u.d} + ... + std::type_identity<Path>{}).m_ptr;

    std::size_t start = 0;
    std::size_t end = sizeof(Derived);
    while (end - start > 1) {
        std::size_t mid = start + ((end - start) >> 1);
        if (init + mid <= target) {
            start = mid;
        } else {
            end = mid;
        }
    }
    return start;
}

template <std::size_t N>
struct class_member_names {
    std::string_view m_data[N + 1];
};

template <std::size_t N>
struct class_member_offsets {
    std::size_t m_data[N + 1];
};

// reflect_c reflects a class from a list of member pointers, supplied either as
// a nested kon_qi_member_variables alias or through addon_register. Aggregate
// types without kon_qi_member_variables are handled by a specialization
// declared in struct.hpp, which scans their members automatically.
template <typename T>
struct reflect_c;

template <typename T>
    requires(have_internal_member_variables_c<T> or have_external_member_variables_c<T>)
struct reflect_c<T> {
    using type = T;

#if defined(KON_QI_ENABLE_INLINE_ADDON)
    static consteval auto addon() noexcept {
        if constexpr (requires() { typename T::kon_qi_host_type; }) {
            return std::type_identity<T>{};
        } else if constexpr (requires() { typename addon_register<T>::kon_qi_host_type; }) {
            return std::type_identity<addon_register<T>>{};
        } else {
            return std::type_identity<addon_register<void>>{};
        }
    }

    using addon_type = decltype(addon())::type;
#else
    static consteval auto addon() noexcept {
        if constexpr (requires() { typename T::template addon_register<>; }) {
            return typename T::template addon_register<>{};
        } else if constexpr (requires() { typename addon_register<T>::kon_qi_host_type; }) {
            return addon_register<T>{};
        } else {
            return addon_register<void>{};
        }
    }

    using addon_type = decltype(addon());
#endif

    static constexpr auto sm_mptrs = []() {
        if constexpr (have_internal_member_variables_c<T>) {
            return typename T::kon_qi_member_variables{};
        } else {
            return typename addon_register<T>::kon_qi_member_variables{};
        }
    }();

    static constexpr std::size_t sm_size = sm_mptrs.size();

    static consteval std::size_t size() noexcept {
        return sm_size;
    }

    // Direct base classes of T, consumed by for_each_deeply.
    //
    // Limitation: the internal kon_qi_parent_classes alias is found by ordinary
    // name lookup, so it may be inherited from a base class. A class that
    // forgets to declare its own alias then silently reports its grandparent
    // list as parents, and for_each_deeply skips the intermediate class
    // entirely. Every class in an inheritance hierarchy must declare its own
    // kon_qi_parent_classes, even if it is empty. External registration
    // through addon_register<T> is unaffected because addon_register<T> never
    // inherits from another addon_register.
    static constexpr auto sm_parents = []() {
        if constexpr (have_internal_parent_classes_c<T>) {
            return typename T::kon_qi_parent_classes{};
        } else if constexpr (have_external_parent_classes_c<T>) {
            return typename addon_register<T>::kon_qi_parent_classes{};
        } else {
            return type_pack<>{};
        }
    }();

    // Member names.
    static constexpr class_member_names<sm_size> sm_mnames = sm_mptrs.visit([]<auto... Ms>() {
        return class_member_names<sm_size>{member_name<Ms>()..., ""};
    });

    // Member offsets.
    static constexpr class_member_offsets<sm_size> sm_moffsets = sm_mptrs.visit([]<auto... Ms>() {
        return class_member_offsets<sm_size>{offset_of(Ms)..., 0};
    });

    template <std::size_t I>
    static consteval std::string_view member_name() noexcept {
        return sm_mnames.m_data[I];
    }

    static constexpr std::string_view member_name(std::size_t I) noexcept {
        return sm_mnames.m_data[I];
    }

    static constexpr std::size_t member_index(std::string_view name) noexcept {
        const std::string_view *names = sm_mnames.m_data;
        constexpr std::size_t size = sm_size;
        for (std::size_t i{}; i < size; i++) {
            if (names[i] == name) {
                return i;
            }
        }
        return std::string_view::npos;
    }

    template <std::size_t I>
    static consteval std::size_t member_offset() noexcept {
        return sm_moffsets.m_data[I];
    }

    static constexpr std::size_t member_offset(std::size_t I) noexcept {
        return sm_moffsets.m_data[I];
    }

    template <std::size_t I>
    static constexpr auto &&member_get(auto &&obj) noexcept {
        return KON_QI_FFWD1(obj).*(sm_mptrs.template get<I>());
    }

    template <fixed_string Name>
    static constexpr auto &&member_get(auto &&obj) noexcept {
        constexpr std::size_t index = member_index({Name.m_data, Name.size()});
        if constexpr (index != std::string_view::npos) {
            return KON_QI_FFWD1(obj).*(sm_mptrs.template get<index>());
        } else {
            static_assert(index != std::string_view::npos, "Invalid member name!");
            return KON_QI_FFWD1(obj);
        }
    }

    template <std::size_t I>
    using member_type = member_pointer_access<sm_mptrs.template get<I>()>::member_type;

    static constexpr void for_each(auto &&obj, auto &&fun) {
        []<std::size_t... Is>(index_sequence<Is...>, auto &&obj1, auto &&fun1) -> void {
            sm_mptrs.visit(
                []<auto... Ms>(auto &&obj2, auto &&fun2) {
                    (KON_QI_FFWD1(fun2).template operator()<T, Is>(KON_QI_FFWD1(obj2).*Ms), ...);
                },
                KON_QI_FFWD1(obj1),
                KON_QI_FFWD1(fun1));
        }(make_index_sequence<sm_size>{}, KON_QI_FFWD1(obj), KON_QI_FFWD1(fun));
    }

    static constexpr void for_each(auto &&fun) {
        []<std::size_t... Is>(index_sequence<Is...>, auto &&fun1) -> void {
            (KON_QI_FFWD1(fun1).template operator()<T, Is>(), ...);
        }(make_index_sequence<sm_size>{}, KON_QI_FFWD1(fun));
    }

    // Visits T's own members, then recurses into every direct base class in
    // kon_qi_parent_classes. A non-virtual diamond works, each path reaches its
    // own base sub-object. A virtual diamond does not, the shared virtual base
    // would be visited once per path even though it has a single sub-object.
    static constexpr void for_each_deeply(auto &&obj, auto &&fun) {
        for_each(KON_QI_FFWD1(obj), KON_QI_FFWD1(fun));
        sm_parents.visit(
            []<typename... Ts>(auto &&obj1, auto &&fun1) {
                (reflect_c<Ts>::for_each_deeply(
                     forward_inheritance<Ts, T>::invoke(KON_QI_FFWD1(obj1)), KON_QI_FFWD1(fun1)),
                 ...);
            },
            KON_QI_FFWD1(obj),
            KON_QI_FFWD1(fun));
    }

    static constexpr void for_each_deeply(auto &&fun) {
        for_each(KON_QI_FFWD1(fun));
        sm_parents.visit(
            []<typename... Ts>(auto &&fun1) {
                (reflect_c<Ts>::for_each_deeply(KON_QI_FFWD1(fun1)), ...);
            },
            KON_QI_FFWD1(fun));
    }

    template <std::size_t I>
    using addon_tag_t = kon::qi::addon_tag<sm_mptrs.template get<I>()>;
};

} // namespace qi
} // namespace kon
#endif /* class.hpp */