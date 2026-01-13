// Demonstrates iterating over std::tuple using std::apply
#include <tuple>
#include <iostream>
#include <string>

int main() {
    std::tuple<int, double, std::string> tup{1, 3.14, "hello"};
    std::cout << "Tuple elements: ";
    std::apply([](auto&&... args) {
        ((std::cout << args << " "), ...);
    }, tup);
    std::cout << '\n';
    return 0;
}
