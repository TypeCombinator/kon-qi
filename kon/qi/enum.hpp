// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#ifndef ENUM_6D7EAEC9_15FB_46FD_8465_783CB02DD621
#define ENUM_6D7EAEC9_15FB_46FD_8465_783CB02DD621
#include <kon/qi/name.hpp>
#include <kon/qi/addon.hpp>

namespace kon {
//
namespace qi {
#if defined(__clang__)
namespace detail {
// Anonymous namespace enum prefix.
inline constexpr std::string_view ans_enum_prefix{"anonymous "};

consteval bool is_ans_enum(const char* s, std::size_t s_size) noexcept {
    std::size_t prefix_size = ans_enum_prefix.size();
    return s_size > prefix_size && __builtin_memcmp(s, ans_enum_prefix.data(), prefix_size) == 0;
}
} // namespace detail
#endif

template <std::size_t N, typename ET>
struct enum_information {
    using utype = std::underlying_type_t<ET>;

    std::size_t m_size;
    bool m_is_continuous;
    utype m_values[N + 1]; // It might be better to use `m_values[N + (N == 0)]`.
    std::string_view m_names[N + 1];
    std::string_view m_pretty_prefix;

    template <std::size_t SN>
    consteval enum_information<SN, ET> shrink() const noexcept {
        enum_information<SN, ET> r;
        std::size_t s = m_size;
        r.m_size = s;
        r.m_is_continuous = m_is_continuous;
        for (std::size_t i{}; i <= s; i++) {
            r.m_values[i] = m_values[i];
        }
        for (std::size_t i{}; i <= s; i++) {
            r.m_names[i] = m_names[i];
        }
        r.m_pretty_prefix = m_pretty_prefix;
        return r;
    }
};

template <typename T>
inline constexpr T default_enum_value_ranges[1][2] = {
    {static_cast<T>(-1) < 0 ? -128 : 0, 127}
};

template <auto& ValueRanges, std::size_t VRN>
consteval std::size_t enum_total_space() noexcept {
    auto rmin = ValueRanges[0][0];
    auto rmax = ValueRanges[0][1];
    if (rmax < rmin) {
        return 0;
    }
    std::size_t space = rmax - rmin + 1;
    for (std::size_t i{1}; i < VRN; i++) {
        rmin = ValueRanges[i][0];
        if (rmin < rmax) {
            return 0;
        }
        rmax = ValueRanges[i][1];
        if (rmax < rmin) {
            return 0;
        }
        space += (rmax - rmin) + 1;
    }
    return space;
}

template <typename ET, auto MinEv, auto MaxEv>
struct enum_information_maker {
    static constexpr std::size_t space = MaxEv - MinEv + 1;

    template <std::size_t... Ns>
    static constexpr void
        make_impl(auto& enum_info, std::string_view& prefix, index_sequence<Ns...>) noexcept {
#if not defined(__clang__)
        constexpr std::string_view pnames[] = {pretty_value_name<static_cast<ET>(MinEv + Ns)>()...};
#else
        using utype = __underlying_type(ET);
        constexpr std::string_view pnames[] = {
            pretty_value_name<__builtin_bit_cast(ET, static_cast<utype>(MinEv + Ns))>()...};
#endif
        std::size_t size = enum_info.m_size;
        for (std::size_t i{}; i < space; i++) {
            std::string_view name = pnames[i];
            const char* pname = name.data();
            if (*pname != '('
#if defined(__clang__)
                || detail::is_ans_enum(pname + 1, name.size() - 1)
#endif
            ) {
                if (size == 0) {
                    prefix = pretty_name_prefix(name);
                }
                name.remove_prefix(prefix.size());
                enum_info.m_values[size] = MinEv + i;
                enum_info.m_names[size] = name;
                size++;
            }
        }
        enum_info.m_size = size;
    }

    static constexpr void make(auto& enum_infos, std::string_view& prefix) noexcept {
        make_impl(enum_infos, prefix, make_index_sequence<space>{});
    }
};

template <typename ET, std::size_t TotalSpace, auto& ValueRanges, std::size_t VRN>
consteval enum_information<TotalSpace, ET> make_enum_information_impl() noexcept {
    enum_information<TotalSpace, ET> enum_info{};
    [&enum_info]<std::size_t... Is>(index_sequence<Is...>) {
        (enum_information_maker<ET, ValueRanges[Is][0], ValueRanges[Is][1]>::make(
             enum_info, enum_info.m_pretty_prefix),
         ...);
        std::size_t size = enum_info.m_size;
        if constexpr (VRN == 1) {
            bool is_continuous = true;
            auto prev = enum_info.m_values[0];
            auto cur = prev;
            for (std::size_t i{1}; i < size; i++) {
                cur = enum_info.m_values[i];
                if (prev + 1 != cur) {
                    is_continuous = false;
                    break;
                }
                prev = cur;
            }
            enum_info.m_is_continuous = is_continuous;
        }
    }(make_index_sequence<VRN>{});
    return enum_info;
}

template <typename ET, auto& ValueRanges>
consteval auto make_enum_information() noexcept {
    using vr_type = std::remove_reference_t<decltype(ValueRanges)>;
    static_assert(std::rank_v<vr_type> == 2);
    static_assert(std::extent_v<vr_type, 1> == 2);
    constexpr std::size_t vrn = std::extent_v<vr_type, 0>;
    static_assert(vrn > 0);

    constexpr std::size_t space = enum_total_space<ValueRanges, vrn>();
    static_assert(space > 0, "The value ranges must be in ascending order and non-overlapping.");

    constexpr enum_information<space, ET> enum_infos =
        make_enum_information_impl<ET, space, ValueRanges, vrn>();
    return enum_infos.template shrink<enum_infos.m_size>();
}

template <typename ET>
struct reflect_e {
    static consteval auto addon() noexcept {
        if constexpr (requires() { typename addon_register<ET>::kon_qi_host_type; }) {
            return addon_register<ET>{};
        } else {
            return addon_register<void>{};
        }
    }

    using addon_type = decltype(addon());

    using utype = std::underlying_type_t<ET>;
    using type = ET;

    static consteval auto enum_information_select() noexcept {
        if constexpr (requires() { addon_type::kon_qi_value_ranges; }) {
            return make_enum_information<ET, addon_type::kon_qi_value_ranges>();
        } else {
            return make_enum_information<ET, default_enum_value_ranges<utype>>();
        }
    }

    static constexpr auto sm_info = enum_information_select();

    static consteval bool is_continuous() noexcept {
        return sm_info.m_is_continuous;
    }

    static consteval std::size_t size() noexcept {
        return sm_info.m_size;
    }

    static consteval ET min() noexcept {
        return static_cast<ET>(sm_info.m_values[0]);
    }

    static consteval ET max() noexcept {
        return static_cast<ET>(sm_info.m_values[size() - 1]);
    }

    static consteval std::string_view pretty_name_prefix() noexcept {
        return sm_info.m_pretty_prefix;
    }

    static constexpr std::string_view to_name(ET value, std::string_view invalid = {}) noexcept {
        utype uv = static_cast<utype>(value);
        if constexpr (is_continuous()) {
            constexpr utype min_uv = sm_info.m_values[0];
            if ((min_uv <= uv) && (uv <= sm_info.m_values[size() - 1])) [[likely]] {
                return sm_info.m_names[uv - min_uv];
            }
        } else {
            std::size_t start = 0;
            std::size_t end = size();
            while (start < end) {
                std::size_t m = (start + end) >> 1;
                utype muv = sm_info.m_values[m];
                if (muv == uv) {
                    return sm_info.m_names[m];
                }
                if (muv < uv) {
                    start = m + 1;
                } else {
                    end = m;
                }
            }
        }
        return invalid;
    }

    static constexpr std::size_t to_rank(std::string_view name) noexcept {
        const std::string_view* names = sm_info.m_names;
        constexpr std::size_t size = sm_info.m_size;
        for (std::size_t i{}; i < size; i++) {
            if (names[i] == name) {
                return i;
            }
        }
        return std::string_view::npos;
    }

    static constexpr ET to_value_from_rank(std::size_t rank) noexcept {
        return static_cast<ET>(sm_info.m_values[rank]);
    }
};

// Extracts the name of the enumerator V, stripping enclosing scopes, so
// `ns::color::red` becomes `red`.
//
// Notice:
// - V must be a valid enumerator of its enum, since a cast value has no
//   name and yields an implementation-specific string.
template <auto V>
    requires is_enum_c<decltype(V)>
consteval std::string_view enum_value_name() noexcept {
    std::string_view vn = pretty_value_name<V>();
    std::size_t offset = vn.rfind(':');
    if (offset != std::string_view::npos) {
        offset += 1;
        return std::string_view{vn.data() + offset, vn.size() - offset};
    }
    return vn;
}
} // namespace qi
} // namespace kon
#endif // enum.hpp