#include <iostream>
#include <string>
#include <string_view>
#include "string_calculator.h"

// project started on october 28 2025
// i barely knew classes at that point, so don't judge my code too harshly :3
// project (probably) ended on october 31 2025 and took about 3.5 days to complete

// does the thing
int main()
{
	using namespace StringCalculator;

	std::cout << "This is a calculator. Wow.\n"
				 "Supported operations: +, -, *, / (or :), ^.\n"
				 "You can also enter 'pi' into expression.\n"
				 "If you typed something wrong, we will not forget it.\n"
				 "Note the floating point error: the result is not guaranteed to be correct.\n"
				 "Type 'exit' to exit the program.\n"
				 "\n";

	while(true)
	{
		std::cout << "Enter an expression: ";
		std::string expr{};
		std::getline(std::cin >> std::ws, expr);

		reformString(expr);

		if (checkUserExit(expr))
			break;

		insertPi(expr);
		if (!isStringGood(expr))
		{
			std::cout << "You typed something wrong!\n"
												   "\n";
			continue;
		}
		solveExpressionWithParentheses(expr);
		std::cout << "Result: " << std::stod(expr) << '\n'  // convert to double so it will print with rounding
												   << '\n';
	}

	
	

	return 0;
}