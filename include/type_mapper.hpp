#pragma once

#include <cstddef>
#include <iostream>
#include <memory>
#include <string_view>
#include <type_traits>

namespace MP {

class TypeIdGetter {
    static size_t m_type_ids;

    public:
    template <typename U>
    static constexpr size_t get_id();

    TypeIdGetter() = default;
    ~TypeIdGetter() { std::cout << "Bous"; }
};

template <typename U>
constexpr size_t TypeIdGetter::get_id() {
    static size_t l_type_id = ++m_type_ids;
    return l_type_id;
}

template <typename... Args>
// requires(std::is_same_v<T, Args> && ...) - if we want at least one argument
// and all args to be the same type we can do this here
constexpr auto sum(Args&&... args) {
    return (args + ...);
}

template <typename... Args>
constexpr void logMessage(Args&&... args) {
    constexpr auto l_argsCount = sizeof...(args);
    if constexpr (l_argsCount > 0) {
        size_t i = 0;
        // Could also forward args
        ((std::cout << args << (++i < l_argsCount ? ", " : "")), ...);
        std::cout << std::endl;
    }
}

template <typename T>
constexpr auto processValue(T v)
    requires(std::is_integral_v<T> || std::is_floating_point_v<T> ||
             //  std::is_same_v<T, std::string> ||
             //  std::is_same_v<T, std::string_view> ||
             std::is_convertible_v<T, std::string_view>)
{
    if constexpr (std::is_integral_v<T>) {
        return v + 2;
    } else if constexpr (std::is_floating_point_v<T>) {
        return v * v;
    } else {
        return std::string{v} + "_processed";
    }
}

template <typename T>
constexpr bool is_pointer_v = false;

template <typename T>
constexpr bool is_pointer_v<T*> = true;

template <typename T>
constexpr bool is_pointer_v<std::shared_ptr<T>> = true;

template <typename T>
constexpr bool is_pointer_v<std::unique_ptr<T>> = true;

template <typename T>
constexpr bool is_pointer_v<std::weak_ptr<T>> = true;

template <auto N>
constexpr bool is_even_v = N % 2 == 0;

template <typename T>
    requires(is_pointer_v<T> &&
             std::is_default_constructible_v<
                 std::remove_pointer_t<std::remove_cvref_t<T>>>)
auto createInstance() {
    return new std::remove_cvref_t<std::remove_pointer<T>>{};
}

template <typename T>
    requires(std::is_default_constructible_v<std::remove_cvref_t<T>> &&
             !is_pointer_v<T>)
auto createInstance() {
    return std::decay_t<T>{};
}

template <typename... Ts>
struct TypeList {};

template <typename T, typename... Ts>
constexpr bool contains_v = false;

template <typename T, typename... Ts>
constexpr bool contains_v<TypeList<Ts...>, T> = (std::is_same_v<T, Ts> || ...);

template <typename T, typename... Ts>
constexpr size_t index_of_v = sizeof...(Ts);

template <typename T, typename... Ts>
constexpr size_t index_of_v<TypeList<Ts...>, T> = []() {
    size_t l_pos = 0;
    auto l_found = ((++l_pos, std::is_same_v<T, Ts>) || ...);
    return l_found ? l_pos - 1 : l_pos;
}();

using MyTypes = TypeList<int, double, std::string>;
static_assert(contains_v<MyTypes, double> == true);
static_assert(contains_v<MyTypes, float> == false);
static_assert(index_of_v<MyTypes, float> == 3uz);  // No match size of elements
static_assert(index_of_v<MyTypes, double> == 1uz); // double at index 1
static_assert(index_of_v<MyTypes, int> == 0uz);    // int at index 1

}
