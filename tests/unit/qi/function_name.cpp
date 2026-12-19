#include <kon/qi/function.hpp>
#include <string_view>
#include <tuple>
#include <utility>

namespace {

static auto free_fun() noexcept -> std::string_view {
    return "";
}

static_assert(kon::qi::function_name<&free_fun>() == std::string_view{"free_fun"});

} // namespace

namespace qi_function_name_test {

using payload = std::pair<int, std::string_view>;
using bundle = std::tuple<int, std::string_view>;

} // namespace qi_function_name_test

static auto
    qi_function_name_test_global_fun(const qi_function_name_test::payload &p, int *out) noexcept
    -> const std::string_view & {
    *out = p.first;
    return p.second;
}

namespace qi_function_name_test {

static auto namespaced_fun(payload &&p, void (*visit)(const payload &)) -> payload * {
    visit(p);
    return &p;
}

namespace inner {

static auto nested_namespaced_fun(const char *name, std::string_view (&slot)[2]) -> void * {
    slot[0] = name;
    return slot;
}

} // namespace inner

struct host {
    const std::string_view &plain(const payload &p, int index);
    bundle *noexcept_fun(void *ctx, int count) noexcept;
    std::string_view const_fun(const char *text) const;
    int *const_noexcept_fun(const int *values) const noexcept;
    void lref_fun(payload &&p) &;
    host &&rref_fun() &&;
    const payload &const_lref_fun(const payload &p) const &;
    host *const_rref_fun() const &&;
    int overloaded(int);
    bundle overloaded(const payload &);
    double operator()(char) const;
    static const payload *static_fun(int *out);
};

struct outer {
    struct inner {
        std::string_view member();
    };
};

template <typename T>
struct templated {
    const T &member(const T &) const;

    template <typename U, int N>
    bundle member_template(const U &u) const;

    template <typename U, int N>
    static const U *static_member_template(const U *p);
};

template <typename T>
static void one_param(T) {
}

template <typename T, typename U, int N, auto V>
static bundle multi_params() {
    return {};
}

template <typename... Ts>
static std::tuple<Ts...> variadic_fun(Ts...) {
    return {};
}

} // namespace qi_function_name_test

// Free function in the global namespace with internal linkage.
static_assert(
    kon::qi::function_name<&qi_function_name_test_global_fun>()
    == std::string_view{"qi_function_name_test_global_fun"});

// Namespace and nested namespace scopes are stripped.
static_assert(
    kon::qi::function_name<&qi_function_name_test::namespaced_fun>()
    == std::string_view{"namespaced_fun"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::inner::nested_namespaced_fun>()
    == std::string_view{"nested_namespaced_fun"});

// Member functions, including cv and ref qualifiers.
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::plain>() == std::string_view{"plain"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::noexcept_fun>()
    == std::string_view{"noexcept_fun"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::const_fun>()
    == std::string_view{"const_fun"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::const_noexcept_fun>()
    == std::string_view{"const_noexcept_fun"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::lref_fun>()
    == std::string_view{"lref_fun"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::rref_fun>()
    == std::string_view{"rref_fun"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::const_lref_fun>()
    == std::string_view{"const_lref_fun"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::const_rref_fun>()
    == std::string_view{"const_rref_fun"});

// Static member functions keep the same member-name rule.
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::static_fun>()
    == std::string_view{"static_fun"});

// Overloads resolve to the same member name.
static_assert(
    kon::qi::function_name<static_cast<int (qi_function_name_test::host::*)(int)>(
        &qi_function_name_test::host::overloaded)>()
    == std::string_view{"overloaded"});
static_assert(
    kon::qi::function_name<static_cast<qi_function_name_test::bundle (qi_function_name_test::host::*)(
        const qi_function_name_test::payload &)>(&qi_function_name_test::host::overloaded)>()
    == std::string_view{"overloaded"});

// operator() is reported verbatim.
#if defined(_MSC_VER) && not defined(__clang__)
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::operator()>()
    == std::string_view{"operator ()"});
#else
static_assert(
    kon::qi::function_name<&qi_function_name_test::host::operator()>()
    == std::string_view{"operator()"});
#endif

// Lambda call operators follow the same rule as member operator().
namespace qi_function_name_test {

constexpr auto lam_plain = [](int, char) -> double {
    return 0.0;
};
constexpr auto lam_mut = [value = 1](int, const std::string_view &) mutable noexcept -> int {
    return value;
};
constexpr auto lam_generic = [](auto x) -> decltype(x) {
    return x;
};

} // namespace qi_function_name_test

#if defined(_MSC_VER) && not defined(__clang__)
static_assert(
    kon::qi::function_name<&decltype(qi_function_name_test::lam_plain)::operator()>()
    == std::string_view{"operator ()"});
static_assert(
    kon::qi::function_name<&decltype(qi_function_name_test::lam_mut)::operator()>()
    == std::string_view{"operator ()"});
static_assert(
    kon::qi::function_name<&decltype(qi_function_name_test::lam_generic)::operator()<int>>()
    == std::string_view{"operator ()"});
#else
static_assert(
    kon::qi::function_name<&decltype(qi_function_name_test::lam_plain)::operator()>()
    == std::string_view{"operator()"});
static_assert(
    kon::qi::function_name<&decltype(qi_function_name_test::lam_mut)::operator()>()
    == std::string_view{"operator()"});
static_assert(
    kon::qi::function_name<&decltype(qi_function_name_test::lam_generic)::operator()<int>>()
    == std::string_view{"operator()"});
#endif

// Nested classes and class templates strip their enclosing scopes.
static_assert(
    kon::qi::function_name<&qi_function_name_test::outer::inner::member>()
    == std::string_view{"member"});
static_assert(
    kon::qi::function_name<&qi_function_name_test::templated<int>::member>()
    == std::string_view{"member"});

// Template function names strip their template arguments.
static_assert(
    kon::qi::function_name<&qi_function_name_test::one_param<int>>()
    == std::string_view{"one_param"});

// Multiple template arguments including non-type parameters.
static_assert(
    kon::qi::function_name<&qi_function_name_test::multi_params<int, double, 3, 42>>()
    == std::string_view{"multi_params"});

// Variadic template with nested template arguments.
static_assert(
    kon::qi::function_name<
        &qi_function_name_test::variadic_fun<int, std::pair<double, char>, std::tuple<int, long>>>()
    == std::string_view{"variadic_fun"});

// Member and static member templates of a class template.
static_assert(
    kon::qi::function_name<static_cast<qi_function_name_test::bundle (
        qi_function_name_test::templated<int>::*)(const double &) const>(
        &qi_function_name_test::templated<int>::member_template<double, 3>)>()
    == std::string_view{"member_template"});
static_assert(
    kon::qi::function_name<static_cast<const double *(*) (const double *)>(
        &qi_function_name_test::templated<int>::static_member_template<double, 3>)>()
    == std::string_view{"static_member_template"});
