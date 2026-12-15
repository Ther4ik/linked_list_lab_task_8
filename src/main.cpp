#include "myList.h"
#include "iostream"

int main()
{
	std::cout << "\n===== REMOVE DUPLICATES =====\n";

	myList<int> numbers;

	numbers.push_back(1);
	numbers.push_back(3);
	numbers.push_back(3);
	numbers.push_back(2);
	numbers.push_back(3);
	numbers.push_back(1);
	numbers.push_back(4);

	std::cout << "Before: ";
	numbers.print();

	numbers.removeDuplicates();

	std::cout << "After: ";
	numbers.print();
}