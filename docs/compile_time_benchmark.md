# Compile-time reflection benchmark report

This report summarizes two compile-time benchmarks run with GCC 16.2.0.

1. **Cross-library comparison**: compares `kon::qi`, `qlibs/reflect`, and C++26 reflection across three standard library import modes for enum and struct reflection. The C++26 backends materialize member and enumerator lists once per type with `std::define_static_array` before using them.
2. **C++26 enumerator precomputation**: compares recomputing `std::meta::enumerators_of` on every lookup (`original`) against materializing it once per enum with `std::define_static_array` (`stored`).

## 1. Methodology

### Cross-library benchmark setup

- **Compiler**: `GCC 16.2.0`.
- **Harness**: [`tests/bench/bench.py`](../tests/bench/bench.py) driving `hyperfine` with `--warmup 2` and `-fsyntax-only`. All times below are median wall-clock times in milliseconds.
- **Shape notation**: labels use the form `N×M`, where `N` is the number of enumerators per enum (for enum benchmarks) or members per struct (for struct benchmarks), and `M` is the number of types generated in the translation unit. Both `N` and `M` take values from `{4, 8, 16, 32}`.
- **Generated checks**: struct translation units check the member count, every member name, and member retrieval (`member_get`, `reflect::get`, or spliced member access) with `static_assert`. Enum translation units check every enumerator name with `static_assert`, and the `kon::qi` and C++26 backends also assert the enumerator count.

### Backends and compiler flags

Backends are implemented in [`tests/bench/backends/`](../tests/bench/backends/).

| Backend               | Standard | Standard library access                      | Extra flags                            | Prebuilt artifacts used       |
| --------------------- | -------- | -------------------------------------------- | -------------------------------------- | ----------------------------- |
| `kon::qi`             | `c++20`  | `<kon/qi/enum.hpp>` or `<kon/qi/struct.hpp>` | `-I<project root>`                     | None                          |
| `qlibs/reflect`       | `c++20`  | `<reflect>`                                  | Include path to `<reflect>`, `-DNTEST` | None                          |
| `C++26`               | `c++26`  | `#include <meta>`                            | `-freflection`                         | None                          |
| `C++26 (module)`      | `c++26`  | `import std;`                                | `-fmodules -freflection`               | Prebuilt `std` module BMI     |
| `C++26 (header unit)` | `c++26`  | `import <meta>;`                             | `-fmodules -freflection`               | Prebuilt `<meta>` header unit |

- The `kon::qi` enum tests register `kq_value_ranges` as `{0, N + 3}` (inclusive bounds, covering `N + 4` candidate values) so the library scans a narrow range around `[0, N]` instead of the default `[-128, 127]` window. The `qlibs/reflect` enum tests pass the same bounds (`0` and `N + 3`) to `reflect::enum_name` instead of its default `[0, 128]` window, and `-DNTEST` disables `<reflect>`'s built-in self-tests. The `kon::qi` struct tests use aggregate member scanning via `reflect_c` without extra annotations.
- All three C++26 import modes materialize lists once per type with `std::define_static_array`: enums use `enumerators_of`, and structs use `nonstatic_data_members_of` (with `std::meta::access_context::unchecked()`). Name lookups, member retrieval (`obj.[:members_s[I]:]`), and size assertions index the precomputed array rather than recomputing the reflection list on every call.
- Module BMI and header unit artifacts are compiled once during the harness preparation phase before timing begins. Their build cost is **not** included in the measured times.

## 2. Cross-library results

The tables below cover all 32 measured shapes on `g++ 16.2.0`. Each cell in a comparison column shows the median time in ms followed by a parenthesized ratio, computed as `backend time / kon::qi time`.

- A ratio **greater than 1** means `kon::qi` is faster. For example, `236.67 (1.48)` means `qlibs/reflect` takes 1.48 times as long as `kon::qi`.
- A ratio **below 1** means that backend is faster than `kon::qi`.

### 2.1 Enum reflection

Shapes with `M` = 1, compiler: g++ 16.2.0 (time unit: ms)

| Enums | kon::qi | qlibs/reflect | C++26         | C++26 (module) | C++26 (header unit) |
| ----- | ------- | ------------- | ------------- | -------------- | ------------------- |
| 4×1   | 159.86  | 236.67 (1.48) | 465.80 (2.91) | 720.40 (4.51)  | 113.46 (0.71)       |
| 8×1   | 165.94  | 245.88 (1.48) | 475.58 (2.87) | 727.64 (4.38)  | 116.97 (0.70)       |
| 16×1  | 163.60  | 276.96 (1.69) | 464.57 (2.84) | 740.77 (4.53)  | 113.71 (0.70)       |
| 32×1  | 170.28  | 301.18 (1.77) | 472.30 (2.77) | 736.36 (4.32)  | 120.95 (0.71)       |

Shapes with `M` = 8, compiler: g++ 16.2.0 (time unit: ms)

| Enums | kon::qi | qlibs/reflect | C++26         | C++26 (module) | C++26 (header unit) |
| ----- | ------- | ------------- | ------------- | -------------- | ------------------- |
| 4×8   | 188.45  | 306.57 (1.63) | 471.17 (2.50) | 738.53 (3.92)  | 122.05 (0.65)       |
| 8×8   | 197.65  | 368.95 (1.87) | 481.34 (2.44) | 755.31 (3.82)  | 128.85 (0.65)       |
| 16×8  | 213.64  | 492.85 (2.31) | 490.03 (2.29) | 773.26 (3.62)  | 140.23 (0.66)       |
| 32×8  | 248.59  | 743.58 (2.99) | 520.13 (2.09) | 806.69 (3.25)  | 163.27 (0.66)       |

Shapes with `M` = 16, compiler: g++ 16.2.0 (time unit: ms)

| Enums | kon::qi | qlibs/reflect  | C++26         | C++26 (module) | C++26 (header unit) |
| ----- | ------- | -------------- | ------------- | -------------- | ------------------- |
| 4×16  | 220.87  | 411.59 (1.86)  | 483.56 (2.19) | 755.58 (3.42)  | 135.23 (0.61)       |
| 8×16  | 241.59  | 509.18 (2.11)  | 508.05 (2.10) | 773.11 (3.20)  | 145.64 (0.60)       |
| 16×16 | 271.46  | 757.94 (2.79)  | 517.14 (1.91) | 842.73 (3.10)  | 174.42 (0.64)       |
| 32×16 | 340.15  | 1252.57 (3.68) | 586.72 (1.72) | 889.81 (2.62)  | 213.27 (0.63)       |

Shapes with `M` = 32, compiler: g++ 16.2.0 (time unit: ms)

| Enums | kon::qi | qlibs/reflect  | C++26         | C++26 (module) | C++26 (header unit) |
| ----- | ------- | -------------- | ------------- | -------------- | ------------------- |
| 4×32  | 286.22  | 556.81 (1.95)  | 512.58 (1.79) | 789.03 (2.76)  | 157.93 (0.55)       |
| 8×32  | 319.54  | 792.11 (2.48)  | 538.49 (1.69) | 824.52 (2.58)  | 180.36 (0.56)       |
| 16×32 | 395.44  | 1280.82 (3.24) | 567.21 (1.43) | 908.04 (2.30)  | 222.72 (0.56)       |
| 32×32 | 530.79  | 2305.28 (4.34) | 696.16 (1.31) | 1047.17 (1.97) | 312.99 (0.59)       |

### 2.2 Struct reflection

Shapes with `M` = 1, compiler: g++ 16.2.0 (time unit: ms)

| Members | kon::qi | qlibs/reflect | C++26         | C++26 (module) | C++26 (header unit) |
| ------- | ------- | ------------- | ------------- | -------------- | ------------------- |
| 4×1     | 268.92  | 245.01 (0.91) | 463.59 (1.72) | 723.68 (2.69)  | 112.06 (0.42)       |
| 8×1     | 269.05  | 267.03 (0.99) | 473.51 (1.76) | 736.33 (2.74)  | 116.34 (0.43)       |
| 16×1    | 280.34  | 320.60 (1.14) | 471.57 (1.68) | 728.47 (2.60)  | 116.08 (0.41)       |
| 32×1    | 321.70  | 450.54 (1.40) | 475.26 (1.48) | 746.58 (2.32)  | 122.32 (0.38)       |

Shapes with `M` = 8, compiler: g++ 16.2.0 (time unit: ms)

| Members | kon::qi | qlibs/reflect  | C++26         | C++26 (module) | C++26 (header unit) |
| ------- | ------- | -------------- | ------------- | -------------- | ------------------- |
| 4×8     | 313.59  | 363.74 (1.16)  | 474.49 (1.51) | 738.18 (2.35)  | 125.86 (0.40)       |
| 8×8     | 366.97  | 527.01 (1.44)  | 481.26 (1.31) | 753.09 (2.05)  | 134.08 (0.37)       |
| 16×8    | 448.98  | 870.53 (1.94)  | 502.89 (1.12) | 776.25 (1.73)  | 150.79 (0.34)       |
| 32×8    | 722.36  | 1726.53 (2.39) | 530.10 (0.73) | 823.92 (1.14)  | 186.41 (0.26)       |

Shapes with `M` = 16, compiler: g++ 16.2.0 (time unit: ms)

| Members | kon::qi | qlibs/reflect  | C++26         | C++26 (module) | C++26 (header unit) |
| ------- | ------- | -------------- | ------------- | -------------- | ------------------- |
| 4×16    | 370.89  | 510.97 (1.38)  | 502.32 (1.35) | 768.52 (2.07)  | 140.57 (0.38)       |
| 8×16    | 447.54  | 803.13 (1.79)  | 507.54 (1.13) | 788.28 (1.76)  | 155.67 (0.35)       |
| 16×16   | 647.20  | 1514.52 (2.34) | 537.02 (0.83) | 826.94 (1.28)  | 184.80 (0.29)       |
| 32×16   | 1167.16 | 3391.32 (2.91) | 599.98 (0.51) | 923.34 (0.79)  | 250.32 (0.21)       |

Shapes with `M` = 32, compiler: g++ 16.2.0 (time unit: ms)

| Members | kon::qi | qlibs/reflect  | C++26         | C++26 (module) | C++26 (header unit) |
| ------- | ------- | -------------- | ------------- | -------------- | ------------------- |
| 4×32    | 499.04  | 779.31 (1.56)  | 524.94 (1.05) | 798.58 (1.60)  | 174.50 (0.35)       |
| 8×32    | 655.86  | 1403.96 (2.14) | 554.22 (0.85) | 860.06 (1.31)  | 217.91 (0.33)       |
| 16×32   | 1033.16 | 2947.79 (2.85) | 614.38 (0.59) | 971.24 (0.94)  | 277.35 (0.27)       |
| 32×32   | 2126.13 | 6547.63 (3.08) | 730.70 (0.34) | 1120.42 (0.53) | 389.57 (0.18)       |

### 2.3 Analysis

- **Against `qlibs/reflect`**: `kon::qi` scales better on both types. On enums it leads in all 16 shapes, with ratios rising from **1.48** to **4.34**. On structs `qlibs/reflect` is slightly faster at `4×1` (ratio **0.91**) and even at `8×1` (**0.99**), while `kon::qi` leads on all remaining 14 struct shapes up to **3.08** at `32×32`.
- **Against `C++26` and `C++26 (module)`**: `kon::qi` leads every enum shape against textually included `C++26` (ratios **1.31** to **2.91**) and all enum shapes against `C++26 (module)` (**1.97** to **4.53**). On structs, `kon::qi` wins 10 of 16 shapes against `C++26` (`4×1` to `32×1`, `4×8`, `8×8`, `16×8`, `4×16`, `8×16`, and `4×32`, with ratios **1.05** to **1.76**). `C++26` leads on the remaining 6 larger multi-struct shapes (`32×8`, `16×16`, `32×16`, `8×32`, `16×32`, and `32×32`, ratios down to **0.34** at `32×32`). Against `C++26 (module)`, `kon::qi` wins 13 of 16 struct shapes and trails only on `32×16` (**0.79**), `16×32` (**0.94**), and `32×32` (**0.53**).
- **Against `C++26 (header unit)`**: `C++26 (header unit)` leads across all 32 shapes thanks to its very low baseline cost (~113 ms at `4×1`). Ratios range from **0.55** to **0.71** on enums and **0.18** to **0.43** on structs. Even with precomputed lists, textually including `<meta>` carries a ~465 ms baseline, whereas importing `<meta>` as a header unit avoids that parsing cost.

## 3. C++26 `enumerators_of` precomputation analysis

The second experiment isolates one specific source of C++26 compile-time cost on enum reflection.

- **`original`**: calls `std::meta::enumerators_of(info)` on every lookup inside `name_<I>()` and in the `size()` assertion.

```cpp
#include <meta>

enum class bench_enum_0 : int {
    vvvvv0, vvvvv1, vvvvv2, vvvvv3
};

constexpr std::meta::info info_0 = ^^bench_enum_0;

template <std::size_t I>
consteval std::string_view name_0() noexcept {
    return std::meta::identifier_of(std::meta::enumerators_of(info_0)[I]);
}

static_assert(std::meta::enumerators_of(info_0).size() == 4);
static_assert(name_0<0>() == std::string_view{"vvvvv0"});
```

- **`stored`**: computes the enumerator list once per enum with `std::define_static_array` and reuses it for every lookup and size assertion. This is also the form used by the C++26 backends in Section 2.

```cpp
#include <meta>

enum class bench_enum_0 : int {
    vvvvv0, vvvvv1, vvvvv2, vvvvv3
};

constexpr std::meta::info info_0 = ^^bench_enum_0;
constexpr auto enumerators_0 = std::define_static_array(std::meta::enumerators_of(info_0));

template <std::size_t I>
consteval std::string_view name_0() noexcept {
    return std::meta::identifier_of(enumerators_0[I]);
}

static_assert(enumerators_0.size() == 4);
static_assert(name_0<0>() == std::string_view{"vvvvv0"});
```

Note: the list must be materialized with `std::define_static_array`. A plain `constexpr auto enumerators = std::meta::enumerators_of(info);` does not compile because a `constexpr` object must itself be a constant expression, which cannot refer to heap memory allocated with `operator new` during constant evaluation. Calling `enumerators_of` inside a `consteval` function works because the `std::vector` lives only for the duration of that constant evaluation.

Both tests use GCC 16.2.0 with `-std=c++26 -freflection -fsyntax-only` and pixi's `hyperfine --warmup 2 --runs 10` (separate from the `g++` tool used in Section 2). Times are medians in milliseconds and memory is peak resident size in MiB. `Δ` is the relative change from `original` to `stored`.

### 3.1 Results for 1 enum type

| Enumerators | original (ms) | stored (ms)  | Δ      | Speedup | original mem (MiB) | stored mem (MiB) |
| ----------- | ------------- | ------------ | ------ | ------- | ------------------ | ---------------- |
| 4           | 445.0 ± 4.9   | 474.1 ± 2.2  | +6.6%  | —       | 87.2               | 90.2             |
| 8           | 448.7 ± 14.1  | 514.9 ± 26.7 | +14.8% | —       | 87.4               | 90.2             |
| 16          | 457.7 ± 28.4  | 479.9 ± 7.1  | +4.8%  | —       | 88.1               | 90.5             |
| 32          | 479.0 ± 4.6   | 520.1 ± 19.1 | +8.6%  | —       | 90.6               | 91.0             |
| 64          | 555.3 ± 20.6  | 494.6 ± 22.1 | -10.9% | 1.12×   | 99.3               | 91.8             |
| 128         | 765.2 ± 6.8   | 515.9 ± 3.4  | -32.6% | 1.48×   | 131.9              | 93.6             |

### 3.2 Results for 4 enum types

| Enumerators | original (ms) | stored (ms)  | Δ      | Speedup | original mem (MiB) | stored mem (MiB) |
| ----------- | ------------- | ------------ | ------ | ------- | ------------------ | ---------------- |
| 4           | 450.8 ± 5.7   | 478.7 ± 5.4  | +6.2%  | —       | 87.6               | 90.4             |
| 8           | 461.4 ± 9.1   | 518.3 ± 36.6 | +12.3% | —       | 88.4               | 90.7             |
| 16          | 483.6 ± 1.6   | 490.8 ± 5.7  | +1.5%  | —       | 91.0               | 91.2             |
| 32          | 566.2 ± 5.0   | 505.5 ± 2.4  | -10.7% | 1.12×   | 100.2              | 92.3             |
| 64          | 809.6 ± 4.8   | 526.5 ± 2.6  | -35.0% | 1.54×   | 133.5              | 94.4             |
| 128         | 1671.1 ± 9.7  | 579.6 ± 1.8  | -65.3% | 2.88×   | 261.2              | 98.8             |

### 3.3 Analysis

- **Small enums**: `stored` pays a fixed `define_static_array` cost and is slower in all 4 to 16 enumerator cases here (+1.5% to +14.8%), and also at 32 enumerators with one type (+8.6%).
- **Large enums**: precomputing the list wins from 32 to 64 enumerators upward, reaching **1.48×** speedup at 128 enumerators for one type and **2.88×** for four types. Peak memory at 4 types × 128 enumerators drops from **261.2 MiB to 98.8 MiB** (about **62%**).
- **Effect on Section 2**: the C++26 backends in Section 2 use the `stored` (`std::define_static_array`) form, so their times grow gently with `N`. For example, with one enum type (`M = 1`), `C++26` only increases from 465.80 ms at `4×1` to 472.30 ms at `32×1`.
- **In practice**: the small-enum penalty is only about 7–66 ms of fixed overhead, while large enums gain up to **2.88×** in time and about **62%** in peak memory. So just precompute the lists with `std::define_static_array` (`stored`) everywhere.

## 4. Summary

- Without C++26 flags or precompiled modules, `kon::qi` beats `qlibs/reflect` on all enum shapes (up to 4.34× faster) and on structs from medium sizes upward (up to 3.08× faster).
- Compared with C++26, `kon::qi` beats textually included `<meta>` and `import std;` on all enum shapes and most struct shapes. Precomputed lists let `C++26` and `C++26 (module)` lead on the remaining struct shapes, while prebuilt `<meta>` header units (`import <meta>;`) are fastest across all measured shapes.
- The C++26 results in Section 2 use precomputed `enumerators_of` and `nonstatic_data_members_of` lists via `std::define_static_array`, which (as Section 3 shows) speeds up large-enum reflection by up to 2.88× while sharply cutting peak memory.
