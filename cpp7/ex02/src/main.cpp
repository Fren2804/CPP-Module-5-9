#include <iostream>
#include <string>
#include "Array.hpp"

int main()
{
    std::cout << "=== TEST 1: Array empty ===" << std::endl;
    Array<int> empty;
    std::cout << "Size: " << empty.size() << std::endl;
    try {
        empty[0];
    } catch (const std::exception &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    std::cout << "\n=== TEST 2: Array int ===" << std::endl;
    Array<int> numbers(5);
    for (unsigned int i = 0; i < numbers.size(); ++i)
        numbers[i] = i * 10;

    for (unsigned int i = 0; i < numbers.size(); ++i)
        std::cout << "numbers[" << i << "] = " << numbers[i] << std::endl;

    std::cout << "\nOut of bound:" << std::endl;
    try {
        std::cout << numbers[10] << std::endl;
    } catch (const std::exception &e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    std::cout << "\n=== TEST 3: Array strings ===" << std::endl;
    Array<std::string> words(3);
    words[0] = "Hello";
    words[1] = "world";
    words[2] = "42";
    for (unsigned int i = 0; i < words.size(); ++i)
        std::cout << words[i] << " ";
    std::cout << std::endl;

    std::cout << "\n=== TEST 4: Copy ===" << std::endl;
    Array<std::string> copyWords(words);
    copyWords[1] = "universal";

    std::cout << "Original: ";
    for (unsigned int i = 0; i < words.size(); ++i)
        std::cout << words[i] << " ";
    std::cout << "\nCopy:    ";
    for (unsigned int i = 0; i < copyWords.size(); ++i)
        std::cout << copyWords[i] << " ";
    std::cout << std::endl;

    std::cout << "\n=== TEST 5: Operator ===" << std::endl;
    Array<int> other(2);
    other[0] = 111;
    other[1] = 222;

    std::cout << "Before assigment, other: ";
    for (unsigned int i = 0; i < other.size(); ++i)
        std::cout << other[i] << " ";
    std::cout << std::endl;

    other = numbers;
    std::cout << "After assigment, other: ";
    for (unsigned int i = 0; i < other.size(); ++i)
        std::cout << other[i] << " ";
    std::cout << std::endl;

    std::cout << "\n=== TEST 6: Others ===" << std::endl;
    other[0] = 999;
    std::cout << "other[0] mod = " << other[0] << std::endl;
    std::cout << "numbers[0] no mod = " << numbers[0] << std::endl;

    std::cout << "\n=== Destructors ===" << std::endl;
    return 0;
}
