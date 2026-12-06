// Copyright (c) 2026 TypeCombinator <typecombinator@foxmail.com>
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying file LICENSE_1_0.txt
// or copy at http://www.boost.org/LICENSE_1_0.txt)

#ifndef CLASS_46BB8A86_793F_4E61_ADCB_09B664C49DDB
#define CLASS_46BB8A86_793F_4E61_ADCB_09B664C49DDB
#include <kon/qi/member.hpp>
#include <kon/qi/addon.hpp>

namespace kon {
//
namespace qi {


template <typename T>
concept have_internal_member_pointers = requires() { T::member_pointers; };

template <typename T>
concept has_external_member_pointers = requires() { addon_register<T>::member_pointers; };

template <std::size_t N>
struct class_member_names {
    std::string_view m_data[N + 1];
};

template <std::size_t N>
struct class_member_offsets {
    std::size_t m_data[N + 1];
};

template <std::size_t N>
struct class_member_addresses {
    const void* m_data[N + 1];
};

template <typename T>
struct reflect_c {
    using type = T;

#if defined(KON_QI_ENABLE_INLINE_ADDON)
    static consteval auto addon() noexcept {
        if constexpr (requires() { typename T::addon_host_type; }) {
            return std::type_identity<T>{};
        } else if constexpr (requires() { typename addon_register<T>::addon_host_type; }) {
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
        } else if constexpr (requires() { typename addon_register<T>::addon_host_type; }) {
            return addon_register<T>{};
        } else {
            return addon_register<void>{};
        }
    }

    using addon_type = decltype(addon());
#endif

    static constexpr auto sm_mptrs = []() {
        if constexpr (have_internal_member_pointers<T>) {
            return T::member_pointers;
        } else {
            return addon_register<T>::member_pointers;
        }
    }();

    static constexpr std::size_t sm_size = sm_mptrs.size();

    static consteval std::size_t size() noexcept {
        return sm_size;
    }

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

    template <std::size_t I>
    static consteval std::size_t member_offset() noexcept {
        return sm_moffsets.m_data[I];
    }

    static constexpr std::size_t member_offset(std::size_t I) noexcept {
        return sm_moffsets.m_data[I];
    }

    template <std::size_t I>
    static constexpr auto&& member_get(auto&& obj) noexcept {
        return KON_QI_FFWD1(obj).*(sm_mptrs.template get<I>());
    }

    template <std::size_t I>
    using member_type = member_pointer_access<sm_mptrs.template get<I>()>::member_type;

    static constexpr void foreach(auto&& obj, auto&& fun) {
        [&fun]<std::size_t... Is>(index_sequence<Is...>, auto&& obj1) -> void {
            sm_mptrs.visit(
                [&fun]<auto... Ms>(auto&&... args) {
                    auto&& obj2 = [](auto&& first, auto&&... rest) -> decltype(auto) {
                        return KON_QI_FFWD1(first);
                    }(KON_QI_FFWD1(args)...);

                    (KON_QI_FFWD1(fun).template operator()<Is>(KON_QI_FFWD1(obj2).*Ms), ...);
                },
                KON_QI_FFWD1(obj1));
        }(make_index_sequence<sm_size>{}, KON_QI_FFWD1(obj));
    }

    template <std::size_t I>
    using addon_tag_t = kon::qi::addon_tag<sm_mptrs.template get<I>()>;
};

} // namespace qi
} // namespace kon
#endif /* class.hpp */