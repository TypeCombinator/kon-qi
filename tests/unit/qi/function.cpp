// SPDX-FileCopyrightText: 2026 TypeCombinator <typecombinator@foxmail.com>
// SPDX-License-Identifier: MPL-2.0
//
// This project is licensed under the Mozilla Public License 2.0.
// Please see the accompanying LICENSE file in this project root
// or https://spdx.org/licenses/MPL-2.0.html for details.

#include <kon/qi/function.hpp>

namespace qi_function_test {

// Attribute bit values.
static_assert(kon::qi::fun_attr_noexcept == 0b0001);
static_assert(kon::qi::fun_attr_rref == 0b0010);
static_assert(kon::qi::fun_attr_lref == 0b0100);
static_assert(kon::qi::fun_attr_const == 0b1000);
static_assert(kon::qi::fun_attr_member == 0b10000);
static_assert(
    (kon::qi::fun_attr_const | kon::qi::fun_attr_lref | kon::qi::fun_attr_rref
     | kon::qi::fun_attr_noexcept | kon::qi::fun_attr_member)
    == 0b11111);

// Free function types.
using f_void0 = kon::qi::reflect_f<void()>;
static_assert(std::is_same_v<f_void0::ret, void>);
static_assert(std::is_same_v<f_void0::fun, void()>);
static_assert(std::is_same_v<f_void0::args, kon::qi::type_pack<>>);
static_assert(f_void0::argn == 0);
static_assert(f_void0::attrs == 0);

using f_int2 = kon::qi::reflect_f<int(double, char)>;
static_assert(std::is_same_v<f_int2::ret, int>);
static_assert(std::is_same_v<f_int2::fun, int(double, char)>);
static_assert(std::is_same_v<f_int2::args, kon::qi::type_pack<double, char>>);
static_assert(f_int2::argn == 2);
static_assert(f_int2::attrs == 0);

using f_noexcept = kon::qi::reflect_f<int(double, char) noexcept>;
static_assert(std::is_same_v<f_noexcept::ret, int>);
static_assert(std::is_same_v<f_noexcept::fun, int(double, char)>);
static_assert(std::is_same_v<f_noexcept::args, kon::qi::type_pack<double, char>>);
static_assert(f_noexcept::argn == 2);
static_assert(f_noexcept::attrs == kon::qi::fun_attr_noexcept);

// Function pointers.
using fp_int2 = kon::qi::reflect_f<int (*)(double, char)>;
static_assert(std::is_same_v<fp_int2::ret, int>);
static_assert(std::is_same_v<fp_int2::fun, int(double, char)>);
static_assert(std::is_same_v<fp_int2::args, kon::qi::type_pack<double, char>>);
static_assert(fp_int2::argn == 2);
static_assert(fp_int2::attrs == 0);

using fp_noexcept = kon::qi::reflect_f<int (*)(double, char) noexcept>;
static_assert(std::is_same_v<fp_noexcept::ret, int>);
static_assert(std::is_same_v<fp_noexcept::fun, int(double, char)>);
static_assert(std::is_same_v<fp_noexcept::args, kon::qi::type_pack<double, char>>);
static_assert(fp_noexcept::argn == 2);
static_assert(fp_noexcept::attrs == kon::qi::fun_attr_noexcept);

// Function references.
using fr_int2 = kon::qi::reflect_f<int (&)(double, char)>;
static_assert(std::is_same_v<fr_int2::ret, int>);
static_assert(std::is_same_v<fr_int2::fun, int(double, char)>);
static_assert(std::is_same_v<fr_int2::args, kon::qi::type_pack<double, char>>);
static_assert(fr_int2::argn == 2);
static_assert(fr_int2::attrs == 0);

using fr_noexcept = kon::qi::reflect_f<int (&)(double, char) noexcept>;
static_assert(std::is_same_v<fr_noexcept::ret, int>);
static_assert(std::is_same_v<fr_noexcept::fun, int(double, char)>);
static_assert(std::is_same_v<fr_noexcept::args, kon::qi::type_pack<double, char>>);
static_assert(fr_noexcept::argn == 2);
static_assert(fr_noexcept::attrs == kon::qi::fun_attr_noexcept);

using frr_int2 = kon::qi::reflect_f<int (&&)(double, char)>;
static_assert(std::is_same_v<frr_int2::ret, int>);
static_assert(std::is_same_v<frr_int2::fun, int(double, char)>);
static_assert(std::is_same_v<frr_int2::args, kon::qi::type_pack<double, char>>);
static_assert(frr_int2::argn == 2);
static_assert(frr_int2::attrs == 0);

using frr_noexcept = kon::qi::reflect_f<int (&&)(double, char) noexcept>;
static_assert(std::is_same_v<frr_noexcept::ret, int>);
static_assert(std::is_same_v<frr_noexcept::fun, int(double, char)>);
static_assert(std::is_same_v<frr_noexcept::args, kon::qi::type_pack<double, char>>);
static_assert(frr_noexcept::argn == 2);
static_assert(frr_noexcept::attrs == kon::qi::fun_attr_noexcept);

// Free functions via decltype.
int free_fn(double, char);
void free_fn_noexcept() noexcept;

static_assert(std::is_same_v<kon::qi::reflect_f<decltype(free_fn)>::ret, int>);
static_assert(std::is_same_v<kon::qi::reflect_f<decltype(free_fn)>::fun, int(double, char)>);
static_assert(
    std::is_same_v<kon::qi::reflect_f<decltype(free_fn)>::args, kon::qi::type_pack<double, char>>);
static_assert(kon::qi::reflect_f<decltype(free_fn)>::argn == 2);
static_assert(kon::qi::reflect_f<decltype(free_fn)>::attrs == 0);
static_assert(std::is_same_v<kon::qi::reflect_f<decltype(free_fn_noexcept)>::ret, void>);
static_assert(std::is_same_v<kon::qi::reflect_f<decltype(free_fn_noexcept)>::fun, void()>);
static_assert(
    std::is_same_v<kon::qi::reflect_f<decltype(free_fn_noexcept)>::args, kon::qi::type_pack<>>);
static_assert(kon::qi::reflect_f<decltype(free_fn_noexcept)>::argn == 0);
static_assert(kon::qi::reflect_f<decltype(free_fn_noexcept)>::attrs == kon::qi::fun_attr_noexcept);

// Member functions with every cv/ref/noexcept combination.
struct s_foo {
    int m0(double);
    int m1(double) noexcept;
    int m2(double) const;
    int m3(double) const noexcept;
    int m4(double) &;
    int m5(double) & noexcept;
    int m6(double) const &;
    int m7(double) const & noexcept;
    int m8(double) &&;
    int m9(double) && noexcept;
    int m10(double) const &&;
    int m11(double) const && noexcept;
    void m_noarg();
};

#define QI_FUNCTION_TEST_MEM(_m_, _attrs_)                                                         \
    static_assert(std::is_same_v<kon::qi::reflect_f<decltype(&s_foo::_m_)>::type, s_foo>);         \
    static_assert(std::is_same_v<kon::qi::reflect_f<decltype(&s_foo::_m_)>::ret, int>);            \
    static_assert(std::is_same_v<kon::qi::reflect_f<decltype(&s_foo::_m_)>::fun, int(double)>);    \
    static_assert(std::is_same_v<                                                                  \
                  kon::qi::reflect_f<decltype(&s_foo::_m_)>::args,                                 \
                  kon::qi::type_pack<double>>);                                                    \
    static_assert(kon::qi::reflect_f<decltype(&s_foo::_m_)>::argn == 1);                           \
    static_assert(                                                                                 \
        kon::qi::reflect_f<decltype(&s_foo::_m_)>::attrs                                           \
        == ((_attrs_) | kon::qi::fun_attr_member))

QI_FUNCTION_TEST_MEM(m0, 0);
QI_FUNCTION_TEST_MEM(m1, kon::qi::fun_attr_noexcept);
QI_FUNCTION_TEST_MEM(m2, kon::qi::fun_attr_const);
QI_FUNCTION_TEST_MEM(m3, kon::qi::fun_attr_const | kon::qi::fun_attr_noexcept);
QI_FUNCTION_TEST_MEM(m4, kon::qi::fun_attr_lref);
QI_FUNCTION_TEST_MEM(m5, kon::qi::fun_attr_lref | kon::qi::fun_attr_noexcept);
QI_FUNCTION_TEST_MEM(m6, kon::qi::fun_attr_const | kon::qi::fun_attr_lref);
QI_FUNCTION_TEST_MEM(
    m7,
    kon::qi::fun_attr_const | kon::qi::fun_attr_lref | kon::qi::fun_attr_noexcept);
QI_FUNCTION_TEST_MEM(m8, kon::qi::fun_attr_rref);
QI_FUNCTION_TEST_MEM(m9, kon::qi::fun_attr_rref | kon::qi::fun_attr_noexcept);
QI_FUNCTION_TEST_MEM(m10, kon::qi::fun_attr_const | kon::qi::fun_attr_rref);
QI_FUNCTION_TEST_MEM(
    m11,
    kon::qi::fun_attr_const | kon::qi::fun_attr_rref | kon::qi::fun_attr_noexcept);

#undef QI_FUNCTION_TEST_MEM

// Member function with no arguments.
using f_mem_noarg = kon::qi::reflect_f<decltype(&s_foo::m_noarg)>;
static_assert(std::is_same_v<f_mem_noarg::type, s_foo>);
static_assert(std::is_same_v<f_mem_noarg::ret, void>);
static_assert(std::is_same_v<f_mem_noarg::fun, void()>);
static_assert(std::is_same_v<f_mem_noarg::args, kon::qi::type_pack<>>);
static_assert(f_mem_noarg::argn == 0);
static_assert(f_mem_noarg::attrs == kon::qi::fun_attr_member);

// Lambdas: operator() is const unless the lambda is mutable.
using lam = kon::qi::reflect_f<decltype([](int, char) { return 0.0; })>;
static_assert(std::is_same_v<lam::ret, double>);
static_assert(std::is_same_v<lam::fun, double(int, char)>);
static_assert(std::is_same_v<lam::args, kon::qi::type_pack<int, char>>);
static_assert(lam::argn == 2);
static_assert(lam::attrs == (kon::qi::fun_attr_const | kon::qi::fun_attr_member));

using lam_mutable = kon::qi::reflect_f<decltype([](int, char) mutable { return 0.0; })>;
static_assert(std::is_same_v<lam_mutable::ret, double>);
static_assert(std::is_same_v<lam_mutable::fun, double(int, char)>);
static_assert(std::is_same_v<lam_mutable::args, kon::qi::type_pack<int, char>>);
static_assert(lam_mutable::argn == 2);
static_assert(lam_mutable::attrs == kon::qi::fun_attr_member);

using lam_noexcept = kon::qi::reflect_f<decltype([](int, char) noexcept { return 0.0; })>;
static_assert(std::is_same_v<lam_noexcept::ret, double>);
static_assert(std::is_same_v<lam_noexcept::fun, double(int, char)>);
static_assert(std::is_same_v<lam_noexcept::args, kon::qi::type_pack<int, char>>);
static_assert(lam_noexcept::argn == 2);
static_assert(
    lam_noexcept::attrs
    == (kon::qi::fun_attr_const | kon::qi::fun_attr_noexcept | kon::qi::fun_attr_member));

// is_function_c concept: free function types, function pointers, member
// function pointers, lambdas and functors are functions; other types are not.
static_assert(kon::qi::is_function_c<void()>);
static_assert(kon::qi::is_function_c<int(double, char)>);
static_assert(kon::qi::is_function_c<int(double, char) noexcept>);
static_assert(kon::qi::is_function_c<int (*)(double, char)>);
static_assert(kon::qi::is_function_c<int (*)(double, char) noexcept>);
static_assert(kon::qi::is_function_c<int (&)(double, char)>);
static_assert(kon::qi::is_function_c<int (&)(double, char) noexcept>);
static_assert(kon::qi::is_function_c<int (&&)(double, char)>);
static_assert(kon::qi::is_function_c<int (&&)(double, char) noexcept>);
static_assert(kon::qi::is_function_c<decltype(&s_foo::m0)>);
static_assert(kon::qi::is_function_c<decltype(&s_foo::m7)>);
static_assert(kon::qi::is_function_c<decltype(&s_foo::m11)>);
static_assert(kon::qi::is_function_c<decltype([](int, char) { return 0.0; })>);
static_assert(kon::qi::is_function_c<decltype([](int, char) mutable { return 0.0; })>);
static_assert(kon::qi::is_function_c<decltype([](int, char) noexcept { return 0.0; })>);

struct functor {
    double operator()(int, char);
};

static_assert(kon::qi::is_function_c<functor>);

static_assert(!kon::qi::is_function_c<int>);
static_assert(!kon::qi::is_function_c<void>);
static_assert(!kon::qi::is_function_c<double *>);
static_assert(!kon::qi::is_function_c<s_foo>);

} // namespace qi_function_test
