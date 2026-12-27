// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/class.hpp>

struct animal {
    constexpr animal(int p_legs, double p_weight) noexcept
        : legs{p_legs}
        , weight{p_weight} {
    }

    int legs;

   private:
    double weight;

   public:
    // kon_qi_member_variables lists the members of this class only, and may name
    // private members.
    using kon_qi_member_variables = kon::qi::value_pack<&animal::legs, &animal::weight>;
};

struct dog : animal {
    constexpr dog(int p_legs, double p_animal_weight, double p_dog_weight) noexcept
        : animal{p_legs, p_animal_weight}
        , weight{p_dog_weight} {
    }

    // Shadows animal::weight; the T template parameter of the for_each
    // callback tells the two members apart.
    double weight;

   public:
    using kon_qi_member_variables = kon::qi::value_pack<&dog::weight>;

    // Direct base classes, consumed by for_each_deeply. Every class in an
    // inheritance hierarchy must declare its own kon_qi_parent_classes, even if it is
    // empty; otherwise the alias is inherited from a base class.
    using kon_qi_parent_classes = kon::qi::type_pack<animal>;
};

using animal_minfo = kon::qi::reflect_c<animal>;
using dog_minfo = kon::qi::reflect_c<dog>;

// size() counts the class's own members only; base members are not included.
static_assert(animal_minfo::size() == 2);
static_assert(dog_minfo::size() == 1);

static_assert(animal_minfo::member_name<0>() == std::string_view{"legs"});
static_assert(animal_minfo::member_name<1>() == std::string_view{"weight"});
static_assert(dog_minfo::member_name<0>() == std::string_view{"weight"});

static_assert(animal_minfo::member_index("legs") == 0);
static_assert(dog_minfo::member_index("weight") == 0);
// Base members are not searched.
static_assert(dog_minfo::member_index("legs") == std::string_view::npos);

// Offsets are computed within the complete derived object.
static_assert(animal_minfo::member_offset<0>() == 0);
static_assert(animal_minfo::member_offset<1>() == 8);
static_assert(dog_minfo::member_offset<0>() == 16);

static_assert(std::is_same_v<animal_minfo::member_type<0>, int>);
static_assert(std::is_same_v<animal_minfo::member_type<1>, double>);
static_assert(std::is_same_v<dog_minfo::member_type<0>, double>);

// kon_qi_parent_classes: declared for dog, empty for animal.
static_assert(
    std::is_same_v<std::remove_const_t<decltype(dog_minfo::sm_parents)>, kon::qi::type_pack<animal>>);
static_assert(
    std::is_same_v<std::remove_const_t<decltype(animal_minfo::sm_parents)>, kon::qi::type_pack<>>);

// member_get applies the member pointer, so base reflection accepts a derived
// object through the usual derived-to-base conversion.
constexpr dog rex{4, 12.5, 20.5};
static_assert(dog_minfo::member_get<0>(rex) == 20.5);
static_assert(animal_minfo::member_get<0>(rex) == 4);
static_assert(animal_minfo::member_get<1>(rex) == 12.5);

// for_each visits the class's own members only; the T template parameter of
// the callback identifies the class that declared the member.
consteval int own_member_count() {
    dog d{4, 12.5, 20.5};
    int n = 0;
    dog_minfo::for_each(d, [&]<typename T, std::size_t I>(auto&&) {
        static_assert(std::is_same_v<T, dog>);
        n++;
    });
    return n;
}

static_assert(own_member_count() == 1);

// for_each_deeply also visits the members of every class in kon_qi_parent_classes,
// recursively. T tells the shadowing dog::weight and animal::weight apart.
consteval bool deep_visit() {
    dog d{4, 12.5, 20.5};
    int legs = 0;
    double animal_weight = 0;
    double dog_weight = 0;
    dog_minfo::for_each_deeply(d, [&]<typename T, std::size_t I>(auto&& m) {
        if constexpr (std::is_same_v<T, dog>) {
            dog_weight = m; // I == 0: weight
        } else {
            static_assert(std::is_same_v<T, animal>);
            if constexpr (I == 0) {
                legs = m; // legs
            } else {
                animal_weight = m; // weight
            }
        }
    });
    return legs == 4 && animal_weight == 12.5 && dog_weight == 20.5;
}

static_assert(deep_visit());

int main(int argc, char* argv[]) {
    return 0;
}
