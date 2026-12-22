#include "client.hpp"

#include <iostream>
#include <stdexcept>

int main() {
    try {
        return runClient();
    } catch (const std::invalid_argument& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
