// Demonstrates common use cases for std::tuple
#include <tuple>
#include <string>
#include <iostream>
#include <utility>

std::tuple<int, double, std::string> get_person() {
    return {25, 72.5, "Alice"};
}

int main() {
    // Returning multiple values
    auto [age, weight, name] = get_person();
    std::cout << "Name: " << name << ", Age: " << age << ", Weight: " << weight << '\n';

    // Grouping different types
    std::tuple<int, std::string, bool> record{1, "record", true};
    std::cout << "Record: (" << std::get<0>(record) << ", '"
              << std::get<1>(record) << "', " << std::get<2>(record) << ")\n";
    return 0;
}
