#include <iostream>

int main() {
    int number; // Переконайтеся, що тут int, а не char
    std::cout << "Введіть ціле число (від 33 до 255): ";
    std::cin >> number;
    
    // Перетворення числа на символ і виведення обох
    std::cout << static_cast<char>(number) << " " << number << std::endl;

    std::cout << "Натисніть Enter, щоб завершити програму... " << std::endl;
    std::cin.ignore();
    std::cin.get();
    
    return 0;
}