#include "myList.h"
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    const int numberOfTests = 3;

    for (int test = 1; test <= numberOfTests;)
    {
        myList<int> numbers;

        std::string line;

        std::cout << "\n========== TEST " << test << " / " << numberOfTests << " ==========\n";

        std::cout << "Enter integers separated by spaces: ";

        std::getline(std::cin, line);
         
        std::istringstream input(line);                  // преобразуем строку в поток для чтения

        std::string token;
        bool validInput = true;
         
        while (input >> token)                                 // считываем числа по одному
        {
            std::istringstream tokenInput(token);

            int value;
            char extra;

            if (!(tokenInput >> value) || (tokenInput >> extra))                                 // проверяем, что токен содержит ровно одно целое число
            {
                validInput = false;
                break;
            }

            numbers.push_back(value);
        }

        if (!validInput)
        {
            std::cout << "Invalid input! Please enter integers only.\n";
            continue;
        }

        std::cout << "\nBefore: ";
        numbers.print();

        numbers.removeDuplicates();

        std::cout << "After:  ";
        numbers.print();

        test++;
    }

    std::cout << "\nAll tests finished!\n";

    return 0;
}