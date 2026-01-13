// Demonstrates homogeneous vs heterogeneous containers
#include <vector>
#include <array>
#include <tuple>
#include <string>
#include <iostream>

int main() {
    // Homogeneous containers
    std::vector<int> v = {1, 2, 3};
    std::array<double, 3> a = {1.1, 2.2, 3.3};
    std::cout << "std::vector<int>: ";
    for (auto i : v) std::cout << i << ' ';
    std::cout << "\nstd::array<double, 3>: ";
    for (auto d : a) std::cout << d << ' ';
    std::cout << '\n';

    // Heterogeneous container
    std::tuple<int, double, std::string> t{42, 3.14, "tuple"};
    std::cout << "std::tuple<int, double, std::string>: ("
              << std::get<0>(t) << ", " << std::get<1>(t) << ", '"
              << std::get<2>(t) << "')\n";
    return 0;
}
