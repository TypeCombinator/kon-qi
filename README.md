[![Language](https://img.shields.io/badge/language-C++-blue.svg)](https://isocpp.org/)
[![C++](https://img.shields.io/badge/C%2B%2B-20%2B-blue.svg)](https://en.cppreference.com/w/cpp/compiler_support)
[![License: MPL-2.0](https://img.shields.io/badge/License-MPL--2.0-lightblue.svg)](https://opensource.org/license/MPL-2.0)

[![format](https://github.com/TypeCombinator/kon-qi/actions/workflows/format.yml/badge.svg)](https://github.com/TypeCombinator/kon-qi/actions/workflows/format.yml)
[![build](https://github.com/TypeCombinator/kon-qi/actions/workflows/build.yml/badge.svg)](https://github.com/TypeCombinator/kon-qi/actions/workflows/build.yml)

# `kon::qi`: A Last Generation Static Reflection Library for C++

`kon::qi` is a **fast** header-only static reflection library for C++20 with **annotation** support. This isn’t next-gen, nor next-next-gen, it’s last-gen.

## Features

- **Annotations**: Attach arbitrary compile-time metadata to enum, struct and class, just like C++26.
- **Enum reflection with multi-range scanning**: Declare any number of disjoint value ranges to scan, so sparse enums cost almost no extra compile time.
- **Hybrid mode**: Supports not only aggregate type reflection, but also non-aggregate types, providing a unified metadata access interface.
- **Optimized aggregate member count scanning**: Use _binary search_ for scanning, and support scanning within a specified range.
- **Compile-time friendly**: Delivers fast compilation with low overhead, see [compile-time benchmarks](docs/compile_time_benchmark.md).
- **Near-zero dependencies**: Only depends on the standard library's `<string_view>`, no `<array>`, no `<tuple>`!
- **Support multiple compilers**: Tested on GCC, Clang, MSVC, and Clang-CL.
- **Function reflection**: Extract the function name, return type, argument pack, and cv/ref/noexcept qualifiers from any function type.
- **Private member access**: Steal non-public members without touching the class. Intended for test scenarios.

## Examples

### Basic

#### Enum

```c++
#include <kon/qi/enum.hpp>

enum class color : unsigned {
    red,
    green,
    blue
};

using minfo = kon::qi::reflect_e<color>;

static_assert(minfo::to_name(color::red) == std::string_view{"red"});
static_assert(minfo::to_name(color::green) == std::string_view{"green"});
static_assert(minfo::to_name(color::blue) == std::string_view{"blue"});

static_assert(minfo::to_name(static_cast<color>(10)) == std::string_view{""});
static_assert(minfo::to_name(static_cast<color>(10), "invalid") == std::string_view{"invalid"});
```

#### Struct

```c++
#include <kon/qi/struct.hpp>

struct point {
    double x;
    double y;
    double z;
};

using minfo = kon::qi::reflect_c<point>;

static_assert(minfo::size() == 3);
static_assert(minfo::member_name(0) == std::string_view{"x"});
static_assert(minfo::member_name(1) == std::string_view{"y"});
static_assert(minfo::member_name(2) == std::string_view{"z"});

static_assert(minfo::member_name<0>() == std::string_view{"x"});
static_assert(minfo::member_name<1>() == std::string_view{"y"});
static_assert(minfo::member_name<2>() == std::string_view{"z"});

static_assert(minfo::member_offset(0) == 0);
static_assert(minfo::member_offset(1) == 8);
static_assert(minfo::member_offset(2) == 16);

static_assert(minfo::member_offset<0>() == 0);
static_assert(minfo::member_offset<1>() == 8);
static_assert(minfo::member_offset<2>() == 16);
```

#### Class

Unlike struct reflection, class reflection is driven by an explicit list of member variables, so it supports non-aggregate types, including classes with private members. The list only covers the class's own members, base classes are declared separately with `kq_parent_classes`.

All built-in tag names carry the `kq_` prefix to avoid colliding with your own aliases (`kq_member_variables`, `kq_parent_classes`, `kq_host_type`, `kq_count_range`, `kq_value_ranges`). The same tag names are used everywhere, whether placed directly on the class body or inside an `addon_register` container.

```c++
#include <kon/qi/class.hpp>

struct animal {
    int legs{4};

   private:
    double weight{12.5};

   public:
    using kq_member_variables = kon::qi::value_pack<&animal::legs, &animal::weight>;
};

struct dog : animal {
    double weight{20.5};

    using kq_member_variables = kon::qi::value_pack<&dog::weight>;
    using kq_parent_classes = kon::qi::type_pack<animal>;
};

using animal_minfo = kon::qi::reflect_c<animal>;
using dog_minfo = kon::qi::reflect_c<dog>;

static_assert(animal_minfo::size() == 2);
static_assert(dog_minfo::size() == 1);
static_assert(animal_minfo::member_name<0>() == std::string_view{"legs"});
static_assert(dog_minfo::member_index("legs") == std::string_view::npos);

static_assert(animal_minfo::member_offset<1>() == 8);
static_assert(dog_minfo::member_offset<0>() == 16);

constexpr dog rex{};
static_assert(animal_minfo::member_get<0>(rex) == 4);
static_assert(dog_minfo::member_get<0>(rex) == 20.5);

static_assert([] {
    dog_minfo::for_each_deeply(rex, []<typename T, std::size_t I>(auto&&) {
        constexpr std::string_view name = kon::qi::reflect_c<T>::template member_name<I>();
        if constexpr (std::is_same_v<T, dog>) {
            static_assert(I == 0);
            static_assert(name == "weight");
        } else {
            static_assert(std::is_same_v<T, animal>);
            if constexpr (I == 0) {
                static_assert(name == "legs");
            } else {
                static_assert(I == 1);
                static_assert(name == "weight");
            }
        }
    });
    return true;
}());
```

### Annotation

The word `annotation` is too long, so this library uses `addon` instead. As you know, naming is a hard problem.

#### Enum with annotations

```c++
#include <kon/qi/enum.hpp>

enum class system_error : int {
    a,
    b,
    c = 1000,
    d,
};

namespace kon::qi {
template <>
struct addon_register<system_error> {
    using kq_host_type = system_error;
    // Specify the scan ranges.
    static constexpr int kq_value_ranges[][2] = {
        {   0,   10},
        {1000, 1010},
    };
    KON_QI_ADDON_E(a, 'A', 0);
    KON_QI_ADDON_E(b, 'B');
    KON_QI_ADDON_E(c); // Empty annotation for the c.
    // No annotation for the d.

    KON_QI_ADDON_INIT();
};
} // namespace kon::qi

using minfo = kon::qi::reflect_e<system_error>;
using addon = minfo::addon_type;

static_assert(minfo::min() == system_error::a);
static_assert(minfo::max() == system_error::d);

static_assert(minfo::to_value_from_rank(minfo::to_rank("a")) == system_error::a);
static_assert(minfo::to_value_from_rank(minfo::to_rank("d")) == system_error::d);

using ea_addon = addon::of<kon::qi::addon_tag<system_error::a>>;
static_assert(ea_addon::size() == 2);
static_assert(ea_addon::get<0>() == 'A');
static_assert(ea_addon::get<1>() == 0);

using eb_addon = addon::of<kon::qi::addon_tag<system_error::b>>;
static_assert(eb_addon::size() == 1);
static_assert(eb_addon::get<0>() == 'B');

using ec_addon = addon::of<kon::qi::addon_tag<system_error::c>>;
static_assert(ec_addon::size() == 0);

using ed_addon = addon::of<kon::qi::addon_tag<system_error::d>>;
static_assert(ed_addon::size() == 0);
```

#### Struct with internal annotations

##### Use the default internal annotation

There are two ways to add internal annotations, they are mutually exclusive, and you can only choose one of them. One is the **default internal annotation**, which requires separation from the member declaration, all annotations are placed in a template class named `addon_register`.

```c++
#include <kon/qi/struct.hpp>

struct point {
    double x;
    double y;
    double z;

    template <typename kq_host_type = point>
    struct addon_register {
        // Specify the range of the number of struct members.
        static constexpr std::size_t kq_count_range[2] = {0, 5};

        KON_QI_ADDON_M(x, 10, 'X');
        KON_QI_ADDON_M(y, 20);
        // No annotation for the z.

        KON_QI_ADDON_INIT();
    };
};

using minfo = kon::qi::reflect_c<point>;
using addon = minfo::addon_type;

using px_addon = addon::of<minfo::addon_tag_t<0>>;
static_assert(px_addon::size() == 2);
static_assert(px_addon::get<0>() == 10);
static_assert(px_addon::get<1>() == 'X');

using py_addon = addon::of<minfo::addon_tag_t<1>>;
static_assert(py_addon::size() == 1);
static_assert(py_addon::get<0>() == 20);

using pz_addon = addon::of<minfo::addon_tag_t<2>>;
static_assert(pz_addon::size() == 0);
```

##### Use the inline annotation

The other is **inline annotation**, which require the CMake option `KON_QI_ENABLE_INLINE_ADDON` to be set to `ON`, in this case, the annotation and the member variable declaration are on the same line.

```c++
#include <kon/qi/struct.hpp>

struct point {
    using kq_host_type = point;
    // Specify the range of the number of struct members.
    static constexpr std::size_t kq_count_range[2] = {0, 5};

    double KON_QI_IADDON_M(x, 10, 'X');
    double KON_QI_IADDON_M(y, 20);
    // No annotation for the z.
    double z;

    KON_QI_IADDON_INIT();
};

using minfo = kon::qi::reflect_c<point>;
using addon = minfo::addon_type;

using px_addon = addon::of<minfo::addon_tag_t<0>>;
static_assert(px_addon::size() == 2);
static_assert(px_addon::get<0>() == 10);
static_assert(px_addon::get<1>() == 'X');

using py_addon = addon::of<minfo::addon_tag_t<1>>;
static_assert(py_addon::size() == 1);
static_assert(py_addon::get<0>() == 20);

using pz_addon = addon::of<minfo::addon_tag_t<2>>;
static_assert(pz_addon::size() == 0);
```

#### Struct with external annotations

```c++
#include <kon/qi/struct.hpp>

struct point {
    double x;
    double y;
    double z;
};

namespace kon::qi {
template <>
struct addon_register<point> {
    using kq_host_type = point;
    // Specify the range of the number of struct members.
    static constexpr std::size_t kq_count_range[2] = {0, 5};

    KON_QI_ADDON_M(x, 10, 'X');
    KON_QI_ADDON_M(y, 20);
    // No annotation for the z.

    KON_QI_ADDON_INIT();
};
} // namespace kon::qi

using minfo = kon::qi::reflect_c<point>;
using addon = minfo::addon_type;

using px_addon = addon::of<minfo::addon_tag_t<0>>;
static_assert(px_addon::size() == 2);
static_assert(px_addon::get<0>() == 10);
static_assert(px_addon::get<1>() == 'X');

using py_addon = addon::of<minfo::addon_tag_t<1>>;
static_assert(py_addon::size() == 1);
static_assert(py_addon::get<0>() == 20);

using pz_addon = addon::of<minfo::addon_tag_t<2>>;
static_assert(pz_addon::size() == 0);
```

#### Built-in annotations

Some annotations are built-in. Currently, the only built-in annotations are `kq_value_ranges` and `kq_count_range`.

##### kq_value_ranges

Enum reflection is implemented by scanning ranges. Most of the time, user-defined enum values fall within a very small range. Sometimes, however, enum values are spread across multiple widely separated ranges. The default scan range is `[-128, 127]`, using the `kq_value_ranges` annotation, you can specify multiple scan ranges, which can save compile time.

```c++
#include <kon/qi/enum.hpp>

enum class system_error : int {
    a,
    b,
    c = 1000,
    d,
};

namespace kon::qi {
template <>
struct addon_register<system_error> {
    using kq_host_type = system_error;
    // Specify the scan ranges.
    static constexpr int kq_value_ranges[][2] = {
        {   0,   10},
        {1000, 1010},
    };
};
} // namespace kon::qi

using minfo = kon::qi::reflect_e<system_error>;

static_assert(minfo::min() == system_error::a);
static_assert(minfo::max() == system_error::d);
```

##### kq_count_range

The number of members in an aggregate type is determined by scanning. The default scan range is `[0, 127]`. As development stabilizes, the number of members in a struct does not change drastically. Although the member scan is optimized using **binary search**, I still recommend using `kq_count_range` to specify the scan range. If you are certain that the member count will not change, for example, 5 members, you can set the scan range to `[5, 5]`. This will save some compilation time.

```c++
struct point {
    double x;
    double y;
    double z;

    template <typename kq_host_type = point>
    struct addon_register {
        // Specify the range of the number of struct members.
        static constexpr std::size_t kq_count_range[2] = {2, 6};
    };
};
using minfo = kon::qi::reflect_c<point>;
static_assert(minfo::size() == 3);
```

#### Notices

- An instantiated `addon_register` must be constructible at compile time.
- Whenever annotations are used, `kq_host_type` must be declared (inside `addon_register`, or directly on the class body in inline addon mode).
- Declared ranges are unified as closed intervals.

### Others

#### Pointer to member

```c++
#include <kon/qi/member.hpp>

struct foo {
    int a;
    char b;
    const double c;
};

static_assert(kon::qi::member_name<&foo::a>() == std::string_view{"a"});
static_assert(kon::qi::member_name<&foo::b>() == std::string_view{"b"});
static_assert(kon::qi::member_name<&foo::c>() == std::string_view{"c"});

static_assert(kon::qi::offset_of(&foo::a) == 0);
static_assert(kon::qi::offset_of(&foo::b) == 4);
static_assert(kon::qi::offset_of(&foo::c) == 8);
```

#### Function

```c++
#include <kon/qi/function.hpp>

struct foo {
    int m(double, char);
};

using minfo = kon::qi::reflect_f<int (foo::*)(double, char) const noexcept>;

static_assert(std::is_same_v<minfo::ret, int>);
static_assert(std::is_same_v<minfo::fun, int(double, char)>);
static_assert(std::is_same_v<minfo::args, kon::qi::type_pack<double, char>>);
static_assert(minfo::argn == 2);
static_assert(minfo::attrs
              == (kon::qi::fun_attr_member | kon::qi::fun_attr_const | kon::qi::fun_attr_noexcept));

static_assert(kon::qi::is_function_c<int (foo::*)(double, char) const noexcept>);
static_assert(kon::qi::is_function_c<decltype([](int, char) { return 0.0; })>);
```

#### Private member access

`private.hpp` injects a hidden friend that hands back pointers to non-public members. Reflection can then consume that pack, so a class can be reflected without adding `kq_member_variables` to the class body or relaxing its access specifiers.

```c++
#include <kon/qi/class.hpp>
#include <kon/qi/private.hpp>

struct config {
   private:
    int debug{1};
    char mode{'a'};
};

namespace kon::qi {
template struct private_access_push<config, &config::debug, &config::mode>;
} // namespace kon::qi

namespace kon::qi {
template <>
struct addon_register<config> {
    using kq_member_variables =
        decltype(kon_qi_private_access_pull(private_access_key<config>{}));
};
} // namespace kon::qi

using config_minfo = kon::qi::reflect_c<config>;

static_assert(config_minfo::size() == 2);
static_assert(config_minfo::member_name<0>() == std::string_view{"debug"});
static_assert(config_minfo::member_get<"debug">(config{}) == 1);
static_assert(config_minfo::member_get<"mode">(config{}) == 'a');
```

> [!WARNING]
> This deliberately defeats access control and can steal both protected and private members. The technique leans on obscure corners of the language, so prefer it in test scenarios only and be cautious in any other scenario.

#### Variable

`variable_name` returns the name of a variable referenced by a non-type template argument. Enclosing scopes and template arguments are stripped.

```c++
#include <kon/qi/variable.hpp>

int global_value{};

namespace ns {

struct config {
    static int count;
};

int config::count{};

template <typename T, int N>
T value{};

} // namespace ns

static_assert(kon::qi::variable_name<&global_value>() == std::string_view{"global_value"});
static_assert(kon::qi::variable_name<&ns::config::count>() == std::string_view{"count"});
static_assert(kon::qi::variable_name<&ns::value<int, 3>>() == std::string_view{"value"});
```

## How to build

### Use the default internal annotation

```shell
cmake -B build/release \
-G Ninja \
-DKON_QI_BUILD_EXAMPLES=ON \
-DKON_QI_BUILD_TESTING=ON \
-DCMAKE_BUILD_TYPE=Release

ninja -C build/release
```

### Use the inline annotation

```shell
cmake -B build/release \
-G Ninja \
-DKON_QI_ENABLE_INLINE_ADDON=ON \
-DKON_QI_BUILD_EXAMPLES=ON \
-DKON_QI_BUILD_TESTING=ON \
-DCMAKE_BUILD_TYPE=Release

ninja -C build/release
```

## How to use

First, use `FetchContent` in your C++ project’s CMake file to fetch this library.

```cmake
set(KON_QI_ENABLE_INLINE_ADDON OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    kon-qi
    GIT_REPOSITORY https://github.com/TypeCombinator/kon-qi.git
    GIT_TAG        3703c08c2b24a3a5ea430cba85e506985470a139
)
FetchContent_MakeAvailable(kon-qi)
```

Then, simply link this library to the target you want to build.

```cmake
target_link_libraries(${YOUR_TARGET}
  PUBLIC
  kon::qi
)
```

## Inspiration

The [qlibs/reflect](https://github.com/qlibs/reflect) library provided some inspiration, but it lacks annotation support. Because `kon::qi` implements annotations, its implementation of enum reflection is no longer limited by scan range. In addition, `kon::qi` includes numerous optimizations at the implementation level, minimizing repeated compile-time computations.

The build and CI code in this project partially references [clice-io/kotatsu](https://github.com/clice-io/kotatsu).
