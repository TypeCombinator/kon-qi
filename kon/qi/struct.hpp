// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#ifndef STRUCT_432BBF93_B816_4A5C_963E_0EDA8E33212F
#define STRUCT_432BBF93_B816_4A5C_963E_0EDA8E33212F
#include <kon/qi/name.hpp>
#include <kon/qi/detail/mcall_each.hpp>
#include <kon/qi/addon.hpp>

// A const object declaration.
template <typename T>
extern const T CODECL{};

// A struct declaration.
struct SDECL {
    char Z;
};

namespace kon {
//
namespace qi {
// Forward declaration of the primary template. The member-pointer
// specialization lives in class.hpp, while this header only provides the
// automatic scanning specialization for aggregates. The two headers stay
// independent.
template <typename T>
struct reflect_c;

template <typename T, typename U>
constexpr auto&& forward_binding(auto&& u) noexcept {
    if constexpr (std::is_lvalue_reference_v<T>) {
        return u;
    } else {
        return static_cast<U&&>(u);
    }
}

template <std::size_t N>
struct cure_all {
    template <class T>
    operator T() const noexcept;
};

template <class T, std::size_t Start = 0, std::size_t End = 128>
consteval std::size_t member_count() noexcept {
    static_assert(Start < End, "Too many members!");

    constexpr std::size_t Middle = (Start + End) >> 1;
    constexpr int r = []<std::size_t... Ns>(index_sequence<Ns...>) {
        constexpr bool le = requires { T{cure_all<Ns>{}...}; };
        if constexpr (!le) {
            return 1;
        } else if constexpr (le and not requires {
                                 T{cure_all<Ns>{}..., cure_all<Middle + 1>{}};
                             }) {
            return 0;
        } else {
            return -1;
        }
    }(make_index_sequence<Middle>());

    if constexpr (r > 0) {
        return member_count<T, Start, Middle>();
    } else if constexpr (r < 0) {
        return member_count<T, Middle + 1, End>();
    } else {
        return Middle;
    }
}

namespace detail {
struct member_guider {
    static constexpr const void* mpointer = &CODECL<SDECL>.Z;
    static constexpr std::string_view fname{signature_of_nttp<mpointer>()};
    static constexpr std::size_t offset = fname.rfind('Z');
    static constexpr std::string_view prefix{fname.data() + offset - 2, 2};
    static constexpr std::size_t rgarbage = fname.size() - (offset + 1);
};

template <typename T>
constexpr decltype(auto) mvisit(size_constant<0>, T&& obj, auto&& fun) noexcept {
    return fun();
}

#define FWD_BINDING_T(_m_) forward_binding<T, decltype(_m_)>(_m_)

#define KON_CALL_VA(_i_, ...)                                                                      \
    template <typename T>                                                                          \
    constexpr decltype(auto) mvisit(size_constant<_i_>, T&& obj, auto&& fun) noexcept {            \
        auto&& [__VA_ARGS__] = KON_QI_FFWD1(obj);                                                  \
        return fun(KON_CALL_EACH##_i_(FWD_BINDING_T, __VA_ARGS__));                                \
    }

#include "kon/qi/detail/mcall_va.inc"
#undef KON_CALL_VA
#undef FWD_BINDING_T
} // namespace detail

template <std::size_t N>
struct struct_member_names {
    std::string_view m_data[N + 1];
};

template <std::size_t N>
struct struct_member_offsets {
    std::size_t m_data[N + 1];
};

struct member_name_info {
    std::string_view m_m0name;
    std::size_t m_offset;
    std::size_t m_garbage;
};

template <std::size_t N, typename T>
consteval struct_member_offsets<N> make_struct_member_offsets() noexcept {
    struct_member_offsets<N> offsets;

    union U {
        unsigned char buffer[sizeof(T)];
        T t;

        constexpr U() noexcept {
        }

        constexpr ~U() noexcept {
        }
    } u{};

    const unsigned char* init = u.buffer;

    // Although there exist algorithms with lower worst-case complexity, considering that this is a
    // compile-time computation, the code should remain simple, and performance in most scenarios
    // should be prioritized.
    detail::mvisit(size_constant<N>{}, u.t, [&offsets, init](auto&&... ms) {
        std::size_t* offset = offsets.m_data;
        const void* targets[N + 1] = {&ms..., nullptr};
        std::size_t msizes[N + 1] = {sizeof(ms)..., 0};
        const unsigned char* cur = init;
        for (std::size_t i{}; i < N; i++) {
            const void* target = targets[i];
            while (cur < target) {
                cur += 4;
            }
            while (cur > target) {
                cur--;
            }
            *offset++ = cur - init;
            cur += msizes[i];
        }
        *offset = -1;
    });
    return offsets;
}

template <std::size_t N>
struct struct_member_addresses {
    const void* m_data[N + 1];
};

template <typename T>
    requires(
        is_aggregate_c<T> and not have_internal_member_variables_c<T>
        and not have_external_member_variables_c<T>)
struct reflect_c<T> {
    using type = T;

#if defined(KON_QI_ENABLE_INLINE_ADDON)
    static consteval auto addon() noexcept {
        if constexpr (requires() { typename T::kq_host_type; }) {
            return std::type_identity<T>{};
        } else if constexpr (requires() { typename addon_register<T>::kq_host_type; }) {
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
        } else if constexpr (requires() { typename addon_register<T>::kq_host_type; }) {
            return addon_register<T>{};
        } else {
            return addon_register<void>{};
        }
    }

    using addon_type = decltype(addon());
#endif

    static consteval std::size_t member_count_select() noexcept {
        if constexpr (has_struct_count_range_c<addon_type>) {
            using cr_type = std::remove_reference_t<decltype(addon_type::kq_count_range)>;
            static_assert(std::rank_v<cr_type> == 1);
            static_assert(std::extent_v<cr_type, 0> == 2);
            constexpr std::size_t cr_min = addon_type::kq_count_range[0];
            constexpr std::size_t cr_max = addon_type::kq_count_range[1];
            static_assert(cr_min <= cr_max);
            return member_count<T, cr_min, cr_max + 1>();
        } else {
            return member_count<T>();
        }
    }

    static constexpr std::size_t sm_size = member_count_select();

    // Always empty, present for interface parity with class.hpp.
    static constexpr auto sm_parents = type_pack<>{};

    // Member addresses.
    static constexpr struct_member_addresses<sm_size> sm_maddrs = detail::mvisit(
        size_constant<sm_size>{},
        CODECL<T>,
        [](auto&&... args) -> struct_member_addresses<sm_size> { return {&args..., nullptr}; });

    static constexpr member_name_info sm_mname_info = []() -> member_name_info {
        if constexpr (sm_size > 0) {
            std::string_view name = signature_of_nttp<sm_maddrs.m_data[0]>();
            std::size_t offset =
                name.rfind(detail::member_guider::prefix) + detail::member_guider::prefix.size();
            std::size_t garbage = offset + detail::member_guider::rgarbage;
            return {
                {name.data() + offset, name.size() - garbage},
                offset, garbage
            };
        } else {
            return {};
        }
    }();

    template <std::size_t I>
    static consteval std::string_view mname1() noexcept {
        std::string_view n = signature_of_nttp<sm_maddrs.m_data[I]>();
        return {n.data() + sm_mname_info.m_offset, n.size() - sm_mname_info.m_garbage};
    }

    // Member names.
    static constexpr struct_member_names<sm_size> sm_mnames =
        []<std::size_t... Is>(index_sequence<Is...>) {
            return struct_member_names<sm_size>{sm_mname_info.m_m0name, mname1<Is + 1>()...};
        }(make_index_sequence<sm_size - (sm_size != 0)>{});

    // Member offsets.
    static constexpr struct_member_offsets<sm_size> sm_moffsets =
        make_struct_member_offsets<sm_size, T>();

    static consteval std::size_t size() noexcept {
        return sm_size;
    }

    template <std::size_t I>
    static consteval std::string_view member_name() noexcept {
        return sm_mnames.m_data[I];
    }

    static constexpr std::string_view member_name(std::size_t I) noexcept {
        return sm_mnames.m_data[I];
    }

    static constexpr std::size_t member_index(std::string_view name) noexcept {
        const std::string_view* names = sm_mnames.m_data;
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
    static constexpr auto&& member_get(auto&& obj) noexcept {
        return detail::mvisit(size_constant<sm_size>{}, KON_QI_FFWD1(obj), value_pack_element<I>);
    }

    template <fixed_string Name>
    static constexpr auto&& member_get(auto&& obj) noexcept {
        constexpr std::size_t index = member_index({Name.m_data, Name.size()});
        if constexpr (index != std::string_view::npos) {
            return member_get<index>(KON_QI_FFWD1(obj));
        } else {
            static_assert(index != std::string_view::npos, "Invalid member name!");
            return KON_QI_FFWD1(obj);
        }
    }

    template <std::size_t I>
    using member_type = std::remove_cvref_t<decltype(member_get<I>(std::declval<T>()))>;

    static constexpr void for_each(auto&& fun) {
        []<std::size_t... Is>(index_sequence<Is...>, auto&& fun1) {
            (KON_QI_FFWD1(fun1).template operator()<T, Is>(), ...);
        }(make_index_sequence<sm_size>{}, KON_QI_FFWD1(fun));
    }

    static constexpr void for_each(auto&& obj, auto&& fun) {
        []<std::size_t... Is>(index_sequence<Is...>, auto&& o, auto&& fun1) {
            detail::mvisit(size_constant<sm_size>{}, KON_QI_FFWD1(o), [&fun1](auto&&... args) {
                (KON_QI_FFWD1(fun1).template operator()<T, Is>(KON_QI_FFWD1(args)), ...);
            });
        }(make_index_sequence<sm_size>{}, KON_QI_FFWD1(obj), KON_QI_FFWD1(fun));
    }

    static constexpr void for_each_deeply(auto&& obj, auto&& fun) {
        for_each(KON_QI_FFWD1(obj), KON_QI_FFWD1(fun));
    }

    static constexpr void for_each_deeply(auto&& fun) {
        for_each(KON_QI_FFWD1(fun));
    }

    template <std::size_t I>
    using addon_tag_t = kon::qi::addon_tag<sm_maddrs.m_data[I]>;
};

} // namespace qi
} // namespace kon

#endif // struct.hpp