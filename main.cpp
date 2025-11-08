#include <iostream>
#include "math_exceptions.hpp"

int divide(int x, int y) {
    if (y == 0) throw MathException("Division by zero overflow error");
    return x / y;
}

int main() {
    try {
        int result = divide(10, 0);
    } catch (const MathException& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}