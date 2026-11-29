#include "temperature_set.h"

#include <iostream>
#include <utility>

int main() {
    TemperatureSet a;
    a += Temperature(0.0, 'C');
    a += Temperature(212.0, 'F');
    a += Temperature(293.15, 'K');

    std::cout << std::boolalpha;
    std::cout << "A = " << a << '\n';
    std::cout << "Add 32 F (duplicate): " << a.add(Temperature(32.0, 'F')) << '\n';
    std::cout << "A contains 273.15 K: " << a(Temperature(273.15, 'K')) << '\n';

    TemperatureSet b;
    b += Temperature(100.0, 'C');
    b += Temperature(30.0, 'C');
    std::cout << "B = " << b << '\n';
    std::cout << "A | B = " << (a | b) << '\n';
    std::cout << "A & B = " << (a & b) << '\n';
    std::cout << "A - B = " << (a - b) << '\n';

    TemperatureSet copy(a);
    copy -= Temperature(20.0, 'C');
    std::cout << "Copy after removal = " << copy << '\n';
    std::cout << "Original A = " << a << '\n';
    std::cout << "A == copy: " << (a == copy) << '\n';

    TemperatureSet moved(std::move(copy));
    std::cout << "Moved set = " << moved << '\n';
    std::cout << "Source is empty: " << copy.empty() << '\n';
}
