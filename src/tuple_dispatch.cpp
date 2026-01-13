// Demonstrates dispatching tuple elements to a generic function, including
// complex types and index-based dispatch using std::index_sequence.
#include <tuple>
#include <iostream>
#include <string>
#include <utility>

/// @brief Example of a templated class with data and function member
/// @tparam T Type of the data member
template<typename T>
class Wrapper {
public:
    /// @brief Construct a Wrapper with a value
    /// @param value The value to store
    explicit Wrapper(T value) : data(value) {}

    /// @brief Print the stored value
    void print() const {
        std::cout << "Wrapper: " << data << std::endl;
    }

    /// @brief Get the stored value
    /// @return The value
    T get() const { return data; }

private:
    T data;
};

/// @brief Print a single element of any type
/// @tparam T Type of the element
/// @param x The element to print
template<typename T>
void print_one(const T& x) {
    std::cout << x << std::endl;
}

/// @brief Overload for Wrapper types
/// @tparam T Type inside Wrapper
/// @param w The Wrapper to print
template<typename T>
void print_one(const Wrapper<T>& w) {
    w.print();
}

/// @brief Dispatch a tuple element at a given index to a function
/// @tparam Func Function type
/// @tparam Tuple Tuple type
/// @tparam Is Index sequence
/// @param func Function to call
/// @param tup Tuple
/// @param idx Index of element to dispatch

/**
 * @brief Helper to dispatch a tuple element at a given index to a function, passing both index and value
 * @tparam Func Function type
 * @tparam Tuple Tuple type
 * @tparam Is Index sequence
 * @param func Function to call (expects index and value)
 * @param tup Tuple
 * @param idx Index of element to dispatch
 */
template<typename Func, typename Tuple, size_t... Is>
void dispatch_by_index_impl(Func&& func, Tuple&& tup, size_t idx, std::index_sequence<Is...>) {
    bool handled = ((idx == Is ? (func(Is, std::get<Is>(std::forward<Tuple>(tup))), true) : false) || ...);
    if (!handled) std::cerr << "Index out of range!\n";
}

/// @brief Dispatch a tuple element at a given index to a function
/// @tparam Func Function type
/// @tparam Tuple Tuple type
/// @param func Function to call
/// @param tup Tuple
/// @param idx Index of element to dispatch

/**
 * @brief Dispatch a tuple element at a given index to a function, passing both index and value
 * @tparam Func Function type (expects index and value)
 * @tparam Tuple Tuple type
 * @param func Function to call
 * @param tup Tuple
 * @param idx Index of element to dispatch
 */
template<typename Func, typename Tuple>
void dispatch_by_index(Func&& func, Tuple&& tup, size_t idx) {
    constexpr size_t N = std::tuple_size<std::decay_t<Tuple>>::value;
    dispatch_by_index_impl(std::forward<Func>(func), std::forward<Tuple>(tup), idx, std::make_index_sequence<N>{});
}


/**
 * @brief Function to print index and value for any type
 * @tparam T Type of the value
 * @param idx Index of the tuple element
 * @param x Value of the tuple element
 */
template<typename T>
void print_index_and_value(size_t idx, const T& x) {
    std::cout << "Index " << idx << ": " << x << std::endl;
}

/**
 * @brief Overload for Wrapper types
 * @tparam T Type inside Wrapper
 * @param idx Index of the tuple element
 * @param w Wrapper value
 */
template<typename T>
void print_index_and_value(size_t idx, const Wrapper<T>& w) {
    std::cout << "Index " << idx << ": ";
    w.print();
}

int main() {
    std::tuple<int, Wrapper<double>, std::string> tup{1, Wrapper<double>(2.5), "hi"};
    std::cout << "Dispatching each tuple element to print_one():\n";
    std::apply([](auto&&... args) {
        (print_one(args), ...);
    }, tup);

    std::cout << "\nDispatching by index (0, 1, 2):\n";
    for (size_t i = 0; i < 3; ++i) {
        dispatch_by_index(
            [](size_t idx, const auto& val) { print_index_and_value(idx, val); },
            tup, i);
    }
    return 0;
}
