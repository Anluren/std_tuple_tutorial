---
marp: true
theme: default
title: "C++ std::tuple Tutorial"
author: "Your Name"
date: "2026-01-12"
---

# C++ std::tuple Tutorial (C++17)

---

## Homogeneous vs Heterogeneous Containers

- **Homogeneous**: All elements are of the same type
  - Examples: `std::vector<int>`, `std::array<double, N>`
- **Heterogeneous**: Elements can be of different types
  - Example: `std::tuple<int, double, std::string>`

`std::tuple` is a standard heterogeneous container in C++17, allowing you to store values of different types together.

---

## Common Use Cases for std::tuple

- Returning multiple values from a function
- Grouping related but different types of data
- Working with structured bindings (C++17)
- Storing records with fields of different types
- Passing around parameter packs

---

## Iterating Over std::tuple with std::apply (C++17)

- `std::apply` can unpack tuple elements into a callable
- Fold expressions (C++17) allow concise iteration

```cpp
#include <tuple>
#include <iostream>

std::tuple<int, double, std::string> tup{1, 3.14, "hello"};
std::apply([](auto&&... args) {
  ((std::cout << args << " "), ...); // C++17 fold expression
}, tup);
```

---

## Dispatching Tuple Elements to a Generic Function

- Use `std::apply` or template recursion to process each element
- Can dispatch to a function that takes both index and value (C++17)
- Supports complex types (e.g., templated classes)

```cpp
#include <tuple>
#include <iostream>
#include <utility>

template<typename T>
class Wrapper {
public:
  explicit Wrapper(T value) : data(value) {}
  void print() const { std::cout << "Wrapper: " << data << std::endl; }
private:
  T data;
};

template<typename T>
void print_index_and_value(size_t idx, const T& x) {
  std::cout << "Index " << idx << ": " << x << std::endl;
}

template<typename T>
void print_index_and_value(size_t idx, const Wrapper<T>& w) {
  std::cout << "Index " << idx << ": ";
  w.print();
}

template<typename Func, typename Tuple, size_t... Is>
void dispatch_by_index_impl(Func&& func, Tuple&& tup, size_t idx, std::index_sequence<Is...>) {
  bool handled = ((idx == Is ? (func(Is, std::get<Is>(tup))), true : false) || ...);
  if (!handled) std::cerr << "Index out of range!\n";
}

template<typename Func, typename Tuple>
void dispatch_by_index(Func&& func, Tuple&& tup, size_t idx) {
  constexpr size_t N = std::tuple_size<std::decay_t<Tuple>>::value;
  dispatch_by_index_impl(std::forward<Func>(func), std::forward<Tuple>(tup), idx, std::make_index_sequence<N>{});
}

int main() {
  std::tuple<int, Wrapper<double>, std::string> tup{1, Wrapper<double>(2.5), "hi"};
  for (size_t i = 0; i < 3; ++i) {
    dispatch_by_index([](size_t idx, const auto& val) { print_index_and_value(idx, val); }, tup, i);
  }
}
```

---

## Source Code Examples

- See the `src/` directory for full code samples
- Build all examples with CMake
- All examples use C++17 features (fold expressions, structured bindings, generic lambdas)

---

## Build Instructions

```sh
cmake -S . -B build
cmake --build build
```

---

## Summary

- `std::tuple` enables heterogeneous data grouping
- C++17 features (`std::apply`, fold expressions, structured bindings, generic lambdas) make tuple processing easy and powerful
- Dispatching by index and type supports advanced generic programming
- Useful for multi-value returns, parameter packs, and working with complex types
