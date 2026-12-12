// Copyright (c) 2026 TypeCombinator <typecombinator@foxmail.com>
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying file LICENSE_1_0.txt
// or copy at http://www.boost.org/LICENSE_1_0.txt)

#ifndef ADDON_1A34AF33_3863_4910_984C_743C4E4BD1CD
#define ADDON_1A34AF33_3863_4910_984C_743C4E4BD1CD
#include <kon/qi/pack.hpp>

#if defined(KON_QI_ENABLE_INLINE_ADDON)
    #define KON_QI_UNPAREN(...) __VA_ARGS__

    // Inline addon for the struct member.
    #if defined(_MSC_VER) && not defined(__clang__)
namespace kon {
//
namespace qi {
template <auto V>
struct value_identity {
    static constexpr auto value = V;
};
} // namespace qi
} // namespace kon

        #define KON_QI_IADDON_MI(_m_, _init_, ...)                                                 \
            _m_ KON_QI_UNPAREN _init_;                                                             \
            template <typename AHT>                                                                \
            static kon::qi::value_pack<__VA_ARGS__> of_impl(                                       \
                kon::qi::addon_tag<static_cast<const void *>(                                      \
                    kon::qi::value_identity<&(CODECL<AHT>._m_)>::value)>)
    #else
        #define KON_QI_IADDON_MI(_m_, _init_, ...)                                                 \
            _m_ KON_QI_UNPAREN _init_;                                                             \
            template <typename AHT>                                                                \
            static kon::qi::value_pack<__VA_ARGS__> of_impl(                                       \
                kon::qi::addon_tag<static_cast<const void *>(&(CODECL<AHT>._m_))>)
    #endif

    // Like KON_QI_IADDON_MI, but without a default member initializer.
    #define KON_QI_IADDON_M(_m_, ...) KON_QI_IADDON_MI(_m_, (), __VA_ARGS__)

    // Inline addon for the class member.
    // _init_ is the default member initializer (e.g. ({})) unparenthesized by
    // KON_QI_UNPAREN. Use KON_QI_IADDON_CM to declare a member without one.
    #define KON_QI_IADDON_CMI(_m_, _init_, ...)                                                    \
        _m_ KON_QI_UNPAREN _init_;                                                                 \
        static kon::qi::value_pack<__VA_ARGS__> of_impl(kon::qi::addon_tag<&addon_host_type::_m_>);

    #define KON_QI_IADDON_CM(_m_, ...) KON_QI_IADDON_CMI(_m_, (), __VA_ARGS__)

    #define KON_QI_IADDON_INIT()                                                                   \
        template <typename AHT>                                                                    \
        static kon::qi::value_pack<> of_impl(auto);                                                \
        template <typename AddonTag>                                                               \
        using of = decltype(of_impl<addon_host_type>(AddonTag{}))
#endif

// For struct member.
#if defined(_MSC_VER) && not defined(__clang__)
    #define KON_QI_ADDON_M(_m_, ...)                                                               \
        static constexpr auto __mptr_##_m_ = &CODECL<addon_host_type>._m_;                         \
        static kon::qi::value_pack<__VA_ARGS__> of_impl(                                           \
            kon::qi::addon_tag<static_cast<const void *>(__mptr_##_m_)>)
#else
    #define KON_QI_ADDON_M(_m_, ...)                                                               \
        static kon::qi::value_pack<__VA_ARGS__> of_impl(                                           \
            kon::qi::addon_tag<static_cast<const void *>(&(CODECL<addon_host_type>._m_))>)
#endif

// For class member.
#define KON_QI_ADDON_CM(_m_, ...)                                                                  \
    static kon::qi::value_pack<__VA_ARGS__> of_impl(kon::qi::addon_tag<&addon_host_type::_m_>)

// For enum value.
#define KON_QI_ADDON_E(_e_, ...)                                                                   \
    static kon::qi::value_pack<__VA_ARGS__> of_impl(kon::qi::addon_tag<addon_host_type::_e_>)

#define KON_QI_ADDON_INIT()                                                                        \
    template <auto MAddr>                                                                          \
    static kon::qi::value_pack<> of_impl(kon::qi::addon_tag<MAddr>);                               \
    template <typename AddonTag>                                                                   \
    using of = decltype(of_impl(AddonTag{}))


#define KON_QI_ENUM_POINT(_ev_)       static_cast<__underlying_type(addon_host_type)>(_ev_)

#define KON_QI_ENUM_POINT_RANGE(_ev_) {KON_QI_ENUM_POINT(_ev_), KON_QI_ENUM_POINT(_ev_)}

#define KON_QI_ENUM_UP_RANGE(_ev_, _step_)                                                         \
    {KON_QI_ENUM_POINT(_ev_), KON_QI_ENUM_POINT(_ev_) + _step_}

#define KON_QI_ENUM_DOWN_RANGE(_ev_, _step_)                                                       \
    {KON_QI_ENUM_POINT(_ev_) + _step_, KON_QI_ENUM_POINT(_ev_)}

namespace kon {
//
namespace qi {
template <auto V>
struct addon_tag { };

template <typename T>
struct addon_register {
    // No annotation by default.
    KON_QI_ADDON_INIT();
};

template <typename T>
concept has_inline_addon_c = requires() { typename T::addon_host_type; };

template <typename T>
concept has_internal_addon_c = requires() { typename T::template addon_register<>; };

template <typename T>
concept has_external_addon_c = requires() { typename addon_register<T>::addon_host_type; };

template <typename T>
concept have_internal_member_variables_c = requires() { typename T::member_variables; };

template <typename T>
concept have_external_member_variables_c =
    requires() { typename addon_register<T>::member_variables; };

template <typename Addon>
concept have_enum_value_ranges_c = requires() { Addon::value_ranges; };

template <typename Addon>
concept has_struct_count_range_c = requires() { Addon::count_range; };
} // namespace qi
} // namespace kon


#endif // addon.hpp