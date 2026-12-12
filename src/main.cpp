#include <exception>
#include <iostream>

#include "../include/circular_buffer.h"

int main()
{
    try {
        CircularBuffer<int> buffer(3);
        buffer.push_back(10);
        buffer.push_back(20);
        buffer.push_back(30);

        std::cout << "Removed: " << buffer.pop_front() << '\n';
        buffer.push_back(40);

        std::cout << "Buffer: ";
        for (std::size_t i = 0; i < buffer.size(); ++i) {
            std::cout << buffer.at(i) << ' ';
        }
        std::cout << '\n';

        buffer.save("buffer.txt");
        auto restored = CircularBuffer<int>::load("buffer.txt");

        std::cout << "Loaded from buffer.txt: ";
        while (!restored.empty()) {
            std::cout << restored.pop_front() << ' ';
        }
        std::cout << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
